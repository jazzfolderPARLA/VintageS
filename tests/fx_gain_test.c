/* SPDX-License-Identifier: GPL-3.0-only */
/* Reverb gain staging: hot shared sends, tank bounds, linearity at working levels and dry leakage.
 * Needs no UI: it drives fx_process (inserts) and fx_bus_start / fx_bus_join (shared send) directly. */
#define main hostsim_main
#include "hostsim.c"
#undef main
#include <assert.h>

#define SECS 3u
#define NS (SECS * FS / CTL * CTL)
static int32_t base_l[NS], base_r[NS];            /* unit chord, +-32767 */
static double ya[NS], yb[NS];                     /* returns at the two levels of a linearity pair */

static void make_chord(void)
{
    static const uint32_t hz[4] = {110, 165, 247, 392};
    uint32_t ph[4] = {0, 0, 0, 0};
    for (uint32_t i = 0; i < NS; i++) {
        int32_t s = 0;
        for (uint32_t k = 0; k < 4; k++) { ph[k] += (uint32_t)((uint64_t)hz[k] * 0x100000000ull / FS); s += sine_i(ph[k]) / 4; }
        base_l[i] = s; base_r[i] = s + sine_i((uint32_t)i * 0x0123456u) / 16;   /* a little stereo difference */
    }
}
static void reset(void)
{
    for (uint32_t id = 0; id < RES_COUNT; id++) resource_release(id);
    memset(trk, 0, sizeof trk); memset(&song, 0, sizeof song); memset(fx_state, 0, sizeof fx_state);
    host_tracks_init(); spread_on = 0; fx_bus_mix = 0; fx_bus_select(); fx_clear_all();
}
/* how many words of a 16-bit tank sit on a rail, and the largest one */
static uint32_t rails(uint32_t si, int32_t *peak)
{
    if (!resource[RES_FX0 + si].size) return 0;
    const int16_t *m = resource[RES_FX0 + si].ptr; uint32_t n = resource[RES_FX0 + si].size / 2u, c = 0;
    for (uint32_t i = 0; i < n; i++) { int32_t a = m[i] < 0 ? -(int32_t)m[i] : m[i]; if (a > *peak) *peak = a; if (a >= 32767) c++; }
    return c;
}
typedef struct { uint32_t pegged; int32_t tank_peak, out_peak; double energy; } result_t;

/* shared send: the chord goes into the send buses at 'amp' (the sum of the tracks' post-fader sends) */
static result_t run_bus(int32_t amp, int type, int rate, int character, int mixv, int mode, double *y, uint32_t on_blocks)
{
    reset();
    song.g[G_MFXTYPE] = (int16_t)type; song.g[G_MFXMIX] = (int16_t)mixv; song.g[G_MFXRATE] = (int16_t)rate; song.g[G_MFXCHAR] = (int16_t)character;
    song.g[G_FXRETURN] = 127; song.g[G_FXMODE] = (int16_t)mode; fx_bus_mix = 0; fx_bus_select();
    result_t r = {0, 0, 0, 0};
    for (uint32_t f = 0; f < NS / CTL; f++) {
        memset(fx_send_l, 0, sizeof fx_send_l); memset(fx_send_r, 0, sizeof fx_send_r);
        if (f < on_blocks) for (uint32_t i = 0; i < CTL; i++) {
            fx_send_l[i] = (int32_t)(((int64_t)base_l[f * CTL + i] * amp) >> 15); fx_send_r[i] = (int32_t)(((int64_t)base_r[f * CTL + i] * amp) >> 15);
            if (mode) { fx_send_extra_l[0][i] = fx_send_l[i]; fx_send_extra_r[0][i] = fx_send_r[i]; }
        }
        fx_bus_start(CTL); fx_bus_join();
        for (uint32_t i = 0; i < CTL; i++) {
            int32_t l = fx_bus_result ? fx_left[i] : 0, a = l < 0 ? -l : l;
            if (y) y[f * CTL + i] = l;
            r.energy += (double)l * l; if (a > r.out_peak) r.out_peak = a;
        }
        r.pegged += rails(NPART * FX_SLOTS, &r.tank_peak);
    }
    return r;
}
/* track insert */
static result_t run_insert(int32_t amp, int rate, int character, double *y)
{
    reset(); track_t *t = &trk[0];
    t->p[P_FXTYPE] = FX_REVERB; t->p[P_FXMIX] = 127; t->p[P_FXRATE] = (int16_t)rate; t->p[P_FXCHAR] = (int16_t)character;
    int32_t b[CTL] = {0}; fx_process(t, b, CTL); fx_state[0].mix = 127 * 256;
    result_t r = {0, 0, 0, 0};
    for (uint32_t f = 0; f < NS / CTL; f++) {
        for (uint32_t i = 0; i < CTL; i++) b[i] = f < (SECS * FS / CTL * 2u / 5u) ? (int32_t)(((int64_t)base_l[f * CTL + i] * amp) >> 15) : 0;
        fx_process(t, b, CTL);
        for (uint32_t i = 0; i < CTL; i++) { int32_t l = fx_left[i], a = l < 0 ? -l : l; if (y) y[f * CTL + i] = l; r.energy += (double)l * l; if (a > r.out_peak) r.out_peak = a; }
        r.pegged += rails(0, &r.tank_peak);
    }
    return r;
}
/* distance of y(2A)/2 from y(A), relative to y(A): 0 for a linear effect */
static double nle(const double *y1, const double *y2)
{
    double d = 0, e = 0;
    for (uint32_t i = 0; i < NS; i++) { double q = y2[i] / 2.0 - y1[i]; d += q * q; e += y1[i] * y1[i]; }
    return e > 0 ? d / e : 1e9;
}
/* gain change at double level over the loud first 1.5 s (0 dB: linear; negative: compression). Unlike nle it ignores the 16-bit
 * rounding noise of a long, quiet tail, so it isolates saturation. */
static double squash(const double *y1, const double *y2)
{
    double e1 = 0, e2 = 0;
    for (uint32_t i = 0; i < 3u * FS / 2u; i++) { e1 += y1[i] * y1[i]; e2 += y2[i] * y2[i]; }
    return e1 > 0 ? 10.0 * log10(e2 / (4.0 * e1)) : 0;
}
static double db(double x) { return 10.0 * log10(x > 1e-30 ? x : 1e-30); }
static uint32_t failures;
static void check(const char *what, int ok) { printf("  %-78s %s\n", what, ok ? "ok" : "FAIL"); if (!ok) failures++; }

int main(void)
{
    make_chord();
    static const int depths[3] = {0, 64, 127};
    printf("track insert, chord 12000 -> 24000 (dry path peaks), MIX 127\n");
    for (int d = 0; d < 3; d++) {
        result_t a = run_insert(12000, 85, depths[d], ya), b = run_insert(24000, 85, depths[d], yb);
        double e = nle(ya, yb);
        printf("  DEPTH %3d: rms(12000) %7.1f  rms(24000) %7.1f  gain change %5.2f dB  rails %u/%u  out peak %d\n", depths[d],
               sqrt(a.energy / NS), sqrt(b.energy / NS), squash(ya, yb), a.pegged, b.pegged, b.out_peak);
        (void)e;
        if (depths[d] == 127) { result_t c = run_insert(6000, 85, 127, ya), f = run_insert(12000, 85, 127, yb);
            check("insert, DEPTH 127, chord 6000 -> 12000: gain changes by less than 0.5 dB", fabs(squash(ya, yb)) < 0.5);
            check("insert, DEPTH 127: tank never sits on a rail", !a.pegged && !b.pegged && !c.pegged && !f.pegged); }
    }
    printf("shared send (CHAIN), summed send level 20000 -> 40000\n");
    for (int d = 0; d < 3; d++) {
        result_t a = run_bus(20000, FX_REVERB, 85, depths[d], 127, 0, ya, 3u * FS / CTL), b = run_bus(40000, FX_REVERB, 85, depths[d], 127, 0, yb, 3u * FS / CTL);
        double e = nle(ya, yb);
        printf("  DEPTH %3d: rms(20000) %7.1f  rms(40000) %7.1f  gain change %5.2f dB  rails %u/%u  tank peak %d/%d\n", depths[d],
               sqrt(a.energy / NS), sqrt(b.energy / NS), squash(ya, yb), a.pegged, b.pegged, a.tank_peak, b.tank_peak);
        (void)e;
        if (depths[d] == 127) { run_bus(10000, FX_REVERB, 85, 127, 127, 0, ya, 3u * FS / CTL); run_bus(20000, FX_REVERB, 85, 127, 127, 0, yb, 3u * FS / CTL);
            check("send, DEPTH 127, send 10000 -> 20000: gain changes by less than 0.5 dB", fabs(squash(ya, yb)) < 0.5);
            check("send, DEPTH 127, send 20000 and 40000: tank never sits on a rail", !a.pegged && !b.pegged); }
    }
    printf("shared send, hot: eight tracks at full send (summed send level 160000)\n");
    for (int d = 0; d < 3; d++) {
        result_t h = run_bus(160000, FX_REVERB, 100, depths[d], 127, 0, 0, 3u * FS / CTL);
        printf("  DEPTH %3d: rails %u  tank peak %d  return peak %d\n", depths[d], h.pegged, h.tank_peak, h.out_peak);
        if (depths[d] == 127) { check("hot send, DEPTH 127: return stays inside +-65535", h.out_peak <= 65535); }
    }
    printf("dry leakage of a shared reverb at MIX 64 (the wet tail cannot reach the return in the first 256 samples)\n");
    for (int mode = 0; mode < 2; mode++) {
        result_t r = run_bus(20000, FX_REVERB, 100, 64, 64, mode, ya, 8u);
        double early = 0, send = 0;
        for (uint32_t i = 0; i < 256; i++) { early += ya[i] * ya[i]; double s = (double)base_l[i] * 20000 / 32768; send += s * s; }
        printf("  %s: return/send energy in the first 256 samples %7.1f dB\n", mode ? "SPLIT" : "CHAIN", db(early / send));
        check(mode ? "SPLIT: no dry copy in the return" : "CHAIN, reverb first: no dry copy in the return", db(early / send) < -60.0);
        (void)r;
    }
    {   /* a reverb that follows another effect keeps the dry of that effect */
        reset();
        song.g[G_MFXTYPE] = FX_ECHO; song.g[G_MFXMIX] = 64; song.g[G_MFX2TYPE] = FX_REVERB; song.g[G_MFX2MIX] = 64; song.g[G_MFX2RATE] = 100; song.g[G_MFX2CHAR] = 64;
        song.g[G_FXRETURN] = 127; song.g[G_FXMODE] = 0; fx_bus_mix = 0; fx_bus_select();
        double early = 0, send = 0;
        for (uint32_t f = 0; f < 8u; f++) {
            memset(fx_send_l, 0, sizeof fx_send_l); memset(fx_send_r, 0, sizeof fx_send_r);
            for (uint32_t i = 0; i < CTL; i++) { fx_send_l[i] = (int32_t)(((int64_t)base_l[f * CTL + i] * 20000) >> 15); fx_send_r[i] = fx_send_l[i]; }
            fx_bus_start(CTL); fx_bus_join();
            if (f < 4) for (uint32_t i = 0; i < CTL; i++) { double s = fx_send_l[i]; send += s * s; double o = fx_bus_result ? fx_left[i] : 0; early += o * o; }
        }
        printf("  CHAIN, reverb second: return/send energy early %7.1f dB\n", db(early / send));
        check("CHAIN, reverb after another active effect: keeps the dry of that effect", db(early / send) > -20.0);
    }
    printf("wet loudness at a working level (chord 8000, one second, MIX 127, shared send)\n");
    for (int d = 0; d < 3; d++) { result_t r = run_bus(8000, FX_REVERB, 85, depths[d], 127, 0, 0, 3u * FS / CTL); printf("  DEPTH %3d: return rms %7.1f  peak %d\n", depths[d], sqrt(r.energy / NS), r.out_peak); }
    printf("%s (%u failed)\n", failures ? "FX gain staging: FAILED" : "FX gain staging: OK", failures);
    return failures ? 1 : 0;
}
