<img width="1024" height="1024" alt="Vintage Module Logo" src="https://github.com/user-attachments/assets/8c91bd0a-c776-4f9f-8023-bc58fa83f480" />

# 🎛️ VINTAGES (VintageM)
### Custom Synthesizer Firmware for the M-VAVE FM-1

[![License: GPL-3.0](https://shields.io)](LICENSE)
[![Hardware: M-VAVE FM-1](https://shields.io)](#)
[![Architecture: No Sequencer](https://shields.io)](#)

*A sound-focused synthesizer module with **no sequencer and no arpeggiator**, multiple classic sound banks, a simplified two-track mixer, and a streamlined panel built for live performance.*

<br>
<img width="1152" height="864" alt="FM1 Vintage Module" src="https://github.com/user-attachments/assets/ca3e830a-d07f-4042-b1b5-b562134373c6" />


</div>

---

> [!NOTE]
> Based on [**Melodee**](https://github.com/keremimo/melodee) by Kerem Kilic, which is itself based on [**Felucca**](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments). See *Credits* and *License* at the bottom of your file.

## ✨ Features at a Glance

- 🎹 **Multiple Synth Engines:** Classic analog & digital sound banks selectable directly from the panel.
- 🎚️ **Two-Track Live Mixer:** Dedicated volume and pan per track on the <kbd>GLO</kbd> page.
- 🌊 **Dual FX Architecture:** 3 serial insert effects per track + 3 shared global effects (`CHAIN` or `SPLIT` routing).
- 🔍 **Smart Preset Browser:** Filter by categories, favorites, or recently played sounds.
- 💾 **Direct Preset Saving:** Saves tones together with their complete effect chains.
- 🎛️ **Per-Track Pitch Bend:** Configurable range (`−12` to `+12` semitones) per track.
- 🔌 **Full Connectivity:** Stereo USB audio, class-compliant USB MIDI, TRS MIDI, and native SysEx import/export (`DX7`, `CZ-1`, `Prophet`).
- 🔄 **Safe Rollback:** Return to the official M-VAVE firmware at any time.

---

## 🎹 Sound Engines & Banks

> **Quick Bank Switch:** Long-press <kbd>SCL</kbd> to enter the sound banks, then turn <kbd>SELECT</kbd> to switch between banks (`A`, `B`, `C`, `D`, `E`…). *(The DRUM engine was removed to free DSP and flash space for extra synth engines).*

| Bank / Engine | Architecture & Capabilities | Polyphony & Slots |
| :--- | :--- | :--- |
| **PROPHET** | **Sequential Prophet-5 Rev 4:** Dual oscillators with hard sync, Poly-Mod, LFO & noise-wheel modulation, SSI (Rev 1/2) or Curtis (Rev 3) 4-pole filter, dual envelopes, Vintage knob, glide, and unison. | **8 voices** (Dual-Core) / **5** (Single)<br>`200 Factory` · `128 User (P001–P128)` |
| **FM6** | **6-Operator FM (Dexed-based):** 32 algorithms, operator/envelope/LFO/pitch pages, DX7 SysEx import, and selectable `MODERN` / `MARK I` / `OPL` modes. | **Up to 16 voices**<br>`64 Native User (F001–F064)` |
| **CZ-1** | **Casio Phase Distortion:** Dual lines with independent 8-point pitch, timbre, and volume envelopes, ring & noise mod, detune, and vibrato. | **Native CZ Engine**<br>`64 Factory` · `128 User (Z001–Z128)` |
| **SID** | **Commodore MOS 6581 / 8580 (reSID):** Register-level emulation with 3 oscillators, pulse, triangle, saw, noise, ring mod, hard sync, and switchable chip models. | **6581 / 8580 Models**<br>`32 Factory Presets` |
| **JUNO** *(Bank E)* | **Juno-Style Synth:** ⚠️ *Add a one-line description (voices, DCO, chorus, etc.) and note if single-mode only.* | ⚠️ *Add voices / slots* |
| **Other Banks** ⚠️ | ⚠️ *List any additional engines/banks (e.g., Jupiter-8) with their assigned bank letter.* | ⚠️ *Add details* |

<br>

<!-- 🖼️ ARRASTRA AQUÍ TU SEGUNDA IMAGEN (ej. diagrama de controles o pantallas de motores) -->
<p align="center">
  <img src="URL_DE_TU_IMAGEN_2" alt="VintageS Panel & Controls" width="85%">
</p>

---

## 🔍 Preset Browser & Favorites

Turn <kbd>PRESETS</kbd> to open the sound browser:

- **Navigation:** <kbd>KNOB 1</kbd> selects the list · <kbd>KNOB 2</kbd> scrolls through sounds.
- **Categories:** `FAV` · `RECENT` · `BASS` · `LEAD` · `PAD` · `KEYS` · `ORGAN` · `STRING` · `BRASS` · `WIND` · `PLUCK` · `BELL` · `DRUM` · `FX` · `OTHER`.
- **Init Sound:** Turn <kbd>KNOB 4</kbd> to pick an engine and start from a clean **INIT** patch (or hold <kbd>OCT+</kbd> in a sound's sheet and select *Init sound*).
- **Knob Acceleration:** Slow turns step 1-by-1; fast spins jump by `3`, `5`, or `8` steps. Disable via `MENU > KNOB ACCEL > OFF`.
- **Quick Revert:** Hold <kbd>SAVE</kbd> while browsing to restore your previous sound.
- ⚠️ *Add the exact button/knob gesture used to toggle preset favorites.*

<details>
<summary><b>🎼 Scale Favorites & Tuning (Click to expand)</b></summary>
<br>

- Press <kbd>SCL</kbd> twice to open the scale settings page (`ROOT`, `FAV`, `QNT`, `TRN`).
- Turn <kbd>KNOB 2 (FAV)</kbd> to add or remove the active scale from your favorites without altering the tuning.
- Favorites persist across power cycles and appear under the `FAV` family via <kbd>KNOB 1</kbd>.

</details>

---

## 💾 Saving & SysEx Management

> [!IMPORTANT]
> **Preset-Only Workflow:** This firmware does not use projects. Pressing <kbd>SAVE</kbd> stores the active tone together with all its track and shared effect settings (playback must be stopped).

1. Press <kbd>SAVE</kbd> and choose whether to overwrite the current slot or pick a new one.
2. Scroll to the destination slot using <kbd>PRESETS</kbd> (`U01–U64` for general engines, or native slots for Prophet/FM6/CZ-1).
3. Press the assigned confirmation key.

- **SysEx Import:** Sending a valid `DX7`, `CZ-1`, `Prophet`, or `Melodee` `.syx` dump over USB automatically opens the matching `USER` list. Pick a slot with <kbd>KNOB 1</kbd>, press <kbd>OCT+</kbd>, and select **Import here**.
- **Bulk Operations:** Hold <kbd>OCT+</kbd> and turn <kbd>SELECT</kbd>, <kbd>KNOB 1</kbd>, or <kbd>KNOB 2</kbd> to highlight a range of slots. Release and tap <kbd>OCT+</kbd> to **Send selected**, **Erase selected**, or **Clear selection**.

---

## 🎚️ Two-Track Mixer & Pitch Bend

Press <kbd>GLO</kbd> to access the live mixer:

| Control | Parameter |
| :--- | :--- |
| <kbd>KNOB 1</kbd> | **Track 1 Volume** (Main track) |
| <kbd>KNOB 2</kbd> | **Track 2 Volume** |
| <kbd>KNOB 3</kbd> | **Track 1 Pan** (`L / R`) |
| <kbd>KNOB 4</kbd> | **Track 2 Pan** (`L / R`) |
| <kbd>MASTER</kbd> | **Overall Output Volume** |
| <kbd>ALGORITHM</kbd> | **Select Active Track** (`Track 1` / `Track 2`) |

- **Pitch Bend Range:** Navigate to `GLO > MIDI > BEND 1 / BEND 2` and use <kbd>KNOB 3</kbd> and <kbd>KNOB 4</kbd> to set the range from **`−12` to `+12` semitones**.

---

## 🌊 Effects Engine

### 1. Track Inserts (`FX 1` → `FX 2` → `FX 3`)
Each track features **three serial insert slots** (repeated effect types allowed). Press <kbd>FX</kbd> and turn <kbd>SELECT</kbd> to switch slots:

- <kbd>KNOB 1</kbd> **Type:** `OFF`, `PHASER`, `WIDTH`, `FORMANT`, `TAPE`, `SPIT`, `ECHO`, `ROOM`, `REVERB`, `CHORUS`
- <kbd>KNOB 2</kbd> **MIX** (Dry / Wet balance)
- <kbd>KNOB 3</kbd> **Rate / Size** (Echo time, Room/Reverb size)
- <kbd>KNOB 4</kbd> **Character** (Depth, focus, jitter, bite, repeats, or decay)

<details>
<summary><b>📖 View All 9 Insert Effects Specifications</b></summary>
<br>

| Effect | DSP & Sonic Behavior |
| :--- | :--- |
| **Phaser** | Four all-pass filter sections per stereo channel (`11.025 kHz`). |
| **Width** | Processes the left channel while keeping the right dry (`11.025 kHz`). |
| **Formant** | Steps through five distinct vocal vowel filter shapes (`11.025 kHz`). |
| **Tape** | Drifting crossover filters with high-frequency roll-off; `JITTER` adds analog wow/flutter (`11.025 kHz`). |
| **Spit** | Abruptly retuned resonant band-pass filter with saturation (`11.025 kHz`). |
| **Echo** | Short character delay (`10–370 ms` at `11.025 kHz`). |
| **Room** | Compact damped four-comb acoustic space (`11.025 kHz`). |
| **Reverb** | Diffused stereo 8-delay feedback tank (`5.5125 kHz`); `DEPTH` scales from tight room to deep wash. |
| **Chorus** | Dual modulated stereo delay taps at full **`44.1 kHz`** (no feedback). |

*Note: Synths and dry signal paths always run at full `44.1 kHz`. If DSP RAM fills up, the active slot safely bypasses and displays `MEMORY FULL`.*

</details>

### 2. Shared Send Bus (`CHAIN` vs `SPLIT`)
Turn <kbd>SELECT</kbd> past the track inserts to configure **FX SEND** and **SEND FX 1–3**:

- **`CHAIN` (Default):** All three global slots run in series as a single master rack, fed by one send knob per track.
- **`SPLIT`:** Unlinks the three slots into independent parallel buses (`FX SENDS > SEND 1–3`), giving each track individual send levels into each global effect.
