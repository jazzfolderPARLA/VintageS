# VintageS (VintageM): custom firmware for the M-VAVE FM-1

Turns the FM-1 into a classic-synth module for playing live: several engines, two layers, Bluetooth MIDI and 12 Combis.

![VintageS](docs/VintageModule.png)
<img width="1700" height="2330" alt="VintageS-panel-EN" src="https://github.com/user-attachments/assets/1c27323b-165f-4fb1-a08d-ae7f9970411f" />


> **Unofficial firmware. Use at your own risk.** Back up your sounds before installing.

**[Download the latest release](https://github.com/jazzfolderPARLA/VintageS/releases/latest)** (firmware and PDF manuals) · **[Backup page](https://jazzfolderparla.github.io/VintageS/backup.html)** (in Spanish)

## Features

- Single, Dual and Split layers
- 12 Combis to recall a complete setup
- Bluetooth MIDI: connect to a BLE-MIDI controller, or let a phone or computer connect to the FM-1
- Arpeggiator and three effects per layer
- Favorites, categories and user sounds
- USB MIDI, TRS MIDI input and USB audio

There is **no sequencer, pattern recording or Sound Designer**.

## Sound banks

| Bank | Engine | User sounds |
|---|---|---|
| A | DX7 (6-operator FM) | F001–F064 |
| B | Prophet-5 | P001–P128 |
| C | Juno-106 | U01–U64 (general slots) |
| D | Casio CZ-1 and SID | Z001–Z128 (CZ), U01–U64 (SID) |
| E | Jupiter-8 (Single only) | Cannot be saved yet |
| F | OberVave (Single only) | Cannot be saved yet |

## Quick guide

| Button | Tap | Hold |
|---|---|---|
| HOME | Main screen | System menu |
| SCL | Next bank | Sound list of the bank |
| SEQ | Single / Dual / Split | Hold and release: Combis |
| ARP | Arpeggiator on/off | Arpeggiator settings |
| SAVE | Save screen | Save to the original slot |
| REC | Show favorites | Add or remove a favorite |
| PLAY | Sounds / monitor view | PANIC (all notes off) |
| EDIT | Engine editing | Undo the last sound load |
| GLO | Mixer and global pages | Shortcuts |

- **Layer B:** hold SEQ and turn PRESETS (sound) or tap SCL (bank).
- **Split point:** hold SEQ and press a key.
- **Pages:** turn SELECT, or press the section button again.

### Combis

Hold SEQ for a second and release. Pick a slot with PRESETS, choose LOAD or SAVE with knob 3, confirm with OCT+. Leave with OCT-.

A Combi remembers *which* sounds are used, not unsaved edits to them. Save your edited sound as a user sound first.

### Bluetooth

Press GLO until the BLUETOOTH page, then OCT+.

- **CONNECT OUT:** pick a BLE-MIDI device from the list.
- **VISIBLE:** connect from an app and look for **VintageM**.

Bluetooth carries MIDI only, not audio.

## Install (macOS)

Download `VintageM-x.y.fwsc` from the release, and this repository as a ZIP (Code > Download ZIP). Put the firmware file in the unzipped folder, open Terminal there and run:

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install mido python-rtmidi
python3 tools/fm1_install.py --port VintageM --info
python3 tools/fm1_install.py --port VintageM VintageM-x.y.fwsc
```

Replace `x.y` with the version you downloaded. Coming from the official firmware, leave out `--port VintageM`. Do not unplug or switch off while installing.

- **Interrupted update:** run the last command again. Holding OCT- at power-on enters update mode.
- **Back to the official firmware:** use M-VAVE’s own updater.

## Backup

Open the [backup page](https://jazzfolderparla.github.io/VintageS/backup.html) in Chrome or Edge with the FM-1 connected by USB. **Guardar copia** saves a backup and **Restaurar copia** restores it.

Combis and Bluetooth pairings are **not** included yet.

## Building

Builds run on GitHub Actions. A tag named `vm-x.y` builds a release and attaches the firmware to it.

## Credits

- [Melodee](https://github.com/keremimo/melodee) by Kerem Kilic (@keremimo), including Bluetooth MIDI
- [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (@kurogedelic), Hügelton Instruments
- OberVave engine: [zvenson/obervave](https://github.com/zvenson/obervave)
- Juno-106 from fm-106; Jupiter-8 from Mini-Ju08
- FM6: msfa from Dexed (Apache-2.0)
- CZ-1: uPD933 model by Devin Acker, MAME (BSD-3-Clause)
- SID: after reSID by Dag Lem (GPL-2.0-or-later)
- Font: Rubik (SIL OFL 1.1)

## License

Code: GPL-3.0-only. See [`LICENSE`](LICENSE), [`LICENSING.md`](LICENSING.md) and [`LICENSES/`](LICENSES).

The Bluetooth radio tables derive from M-VAVE’s FM-1 V15 image, see [`LICENSES/BLE-RF-TABLES.md`](LICENSES/BLE-RF-TABLES.md).

Factory presets modelled on or taken from commercial instruments remain the property of their rights holders and are not covered by the GPL.

This project is not affiliated with or endorsed by M-VAVE, Sequential, Yamaha, Casio, Roland, Oberheim, Commodore or Hügelton Instruments. All trademarks belong to their owners.
