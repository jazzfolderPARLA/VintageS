/* SPDX-License-Identifier: GPL-3.0-only */
/* SETLIST (GLO held): 4 lists of 24 sounds from any bank, in the player's order. PRESETS steps through the list
 * and loads; OCT+ adds the playing sound at the end (or removes the marked one); KNOB 2 moves the marked one.
 * Stored beside the Combis (ble_save.c). */
#define SET_N 4u
#define SET_LEN 24u
typedef struct { uint8_t kind, eng; uint16_t idx; char name[12]; } set_item_t;      /* name[0] == 0: free */
static set_item_t setlist[SET_N][SET_LEN] __attribute__((section(".pool")));      /* zeroed by ble_save_load */
static uint8_t set_no, set_row, set_remove;
static uint32_t set_sig, set_rev;

static uint32_t set_count(void)                  /* a list is packed: its entries come first */
{
    uint32_t n = 0;
    while (n < SET_LEN && setlist[set_no][n].name[0]) n++;
    return n;
}

static void set_changed(void) { combi_dirty = 1; set_rev++; ui.force = 1; }   /* written with the Combis */

static void set_load(void)
{
    const set_item_t *it = &setlist[set_no][set_row];
    uint32_t k = song.sel % NTRK, e = it->eng % NENGINES, i = it->idx;
    track_t *t = &trk[k];
    int bad = 0;
    if (!it->name[0]) return;
    panic_req |= (uint8_t)(1u << k);
    if (it->kind == CK_NATIVE) bad = native_load(e, i, k);
    else if (it->kind == CK_USER) bad = up_load(i);
    else engine_load_of(t, e, i < ENGINES[e]->npresets ? i : 0u);
    uint32_t b = atmos_bank_of(t->eng_req);
    if (b < ATMOS_NBANK) {
        atmos.bank = (uint8_t)b;
        atmos.preset = (uint8_t)(!t->user && t->preset < ATMOS_NPRE ? t->preset : 0u);
    }
    sync_reload = 1;
    settings_save();
    if (bad) ui_message("SOUND IS MISSING");
}

static void set_add(void)
{
    uint32_t n = set_count(), k = song.sel % NTRK;
    const track_t *t = &trk[k];
    char nm[16];
    if (n >= SET_LEN) { ui_message("SETLIST FULL"); return; }
    set_item_t *it = &setlist[set_no][n];
    it->eng = t->eng_req;
    it->kind = t->user ? (t->user_native ? CK_NATIVE : CK_USER) : CK_FACTORY;
    it->idx = (uint16_t)(t->user ? t->user - 1u : t->preset);
    trk_short_name(k, nm);
    str_cpy(it->name, nm[0] ? nm : "SOUND", sizeof it->name);
    set_row = (uint8_t)n;
    set_changed();
}

static void set_delete(void)
{
    uint32_t n = set_count();
    if (set_row >= n) return;
    for (uint32_t i = set_row; i + 1u < n; i++) setlist[set_no][i] = setlist[set_no][i + 1u];
    memset(&setlist[set_no][n - 1u], 0, sizeof(set_item_t));
    if (set_row && set_row >= n - 1u) set_row--;
    set_changed();
}

static void set_page_open(void) { ui.menu = 5; set_remove = 0; ui.force = 1; }

static void set_page_input(uint32_t oct)
{
    int32_t play = panel_enc(EN_PRESET), list = panel_enc(EN_K1), move = panel_enc(EN_K2), act = panel_enc(EN_K3);
    enc_drop();
    if (oct & 1u) { ui.menu = 0; ui.force = 1; return; }
    if (list) {
        set_no = (uint8_t)clamp((int32_t)set_no + (list > 0 ? 1 : -1), 0, (int32_t)SET_N - 1);
        set_row = 0;
        ui.force = 1;
    }
    if (act) { set_remove = act > 0; ui.force = 1; }
    uint32_t n = set_count();
    if (move && n > 1u) {
        uint32_t to = (uint32_t)clamp((int32_t)set_row + (move > 0 ? 1 : -1), 0, (int32_t)n - 1);
        set_item_t it = setlist[set_no][set_row];
        setlist[set_no][set_row] = setlist[set_no][to];
        setlist[set_no][to] = it;
        if (to != set_row) { set_row = (uint8_t)to; set_changed(); }
    }
    if (play && n) {
        uint32_t to = (uint32_t)clamp((int32_t)set_row + (play > 0 ? 1 : -1), 0, (int32_t)n - 1);
        set_row = (uint8_t)to;
        set_load();                              /* (at an end: the entry again, so the first one loads too) */
        ui.force = 1;
    }
    if (oct & 2u) {
        if (set_remove) set_delete();
        else set_add();
        ui.force = 1;
    }
}

#define SET_ROWS 6u
static void draw_set_page(void)
{
    uint32_t sig = 1u + set_row + set_no * 32u + set_remove * 128u + set_rev * 256u;
    if (!ui.force && sig == set_sig) return;
    set_sig = sig;
    char title[10] = "Setlist 1";
    title[8] = (char)('1' + set_no);
    cv_begin(240, 24, T_BG);
    cv_text(8, 2, &AF_M, title, T_TEXT);
    cv_blit(0, Y_HEAD);
    uint32_t first = set_row >= SET_ROWS ? set_row - (SET_ROWS - 1u) : 0;
    for (uint32_t pass = 0; pass < 2u; pass++) {
        int32_t top = pass ? 132 : 24;
        cv_begin(240, 108, T_BG);
        cv_oy = -top;
        for (uint32_t r = first; r < first + SET_ROWS; r++) {
            const set_item_t *it = &setlist[set_no][r];
            int32_t y = 28 + (int32_t)(r - first) * 26;
            int sel = r == set_row;
            uint16_t bg = sel ? T_LIFT : T_BG;
            char num[3] = {(char)('0' + (r + 1u) / 10u), (char)('0' + (r + 1u) % 10u), 0};
            if (sel) { cv_rect(0, y, 240, 22, T_LIFT); cv_rect(0, y, 3, 22, T_THEME); }
            cv_text_on(8, y + 4, &AF_S, num, T_MID, bg);
            cv_text_on(34, y + 4, &AF_S, it->name[0] ? it->name : "---", sel ? T_TEXT : T_SEC, bg);
        }
        cv_text(8, 190, &AF_S, "K1 LIST  K2 MOVE  K3 ACT", T_MID);
        cv_text(8, 214, &AF_S, set_remove ? "OCT+ REMOVE  OCT- BACK" : "OCT+ ADD  OCT- BACK", T_TEXT);
        cv_oy = 0;
        cv_blit(0, (uint32_t)top);
    }
}
