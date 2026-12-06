<div align="center">

# 🎵 OLED Lyrics Sync

**A mini offline karaoke display for Arduino.**
It shows timed lyric lines on a 0.96" OLED, in sync with a song playing on your phone or laptop.

[![Compile](https://github.com/ForhadHossain71/oled-lyrics-sync/actions/workflows/compile.yml/badge.svg)](https://github.com/ForhadHossain71/oled-lyrics-sync/actions/workflows/compile.yml)
[![Release](https://img.shields.io/github/v/release/ForhadHossain71/oled-lyrics-sync)](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest)
![Platform](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino&logoColor=white)
![Display](https://img.shields.io/badge/display-SSD1306%20128x64-informational)
[![License](https://img.shields.io/badge/license-MIT-green)](LICENSE)

<img src="docs/images/demo.gif" alt="OLED preview: Ready, countdown, then lyric lines" width="420">

### [⬇️ Download oled-lyrics-sync.zip](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest/download/oled-lyrics-sync.zip)

Source code + ready-to-flash firmware · [All releases](https://github.com/ForhadHossain71/oled-lyrics-sync/releases)

</div>

---

## 📑 Contents

- [Download](#-download)
- [Features](#-features)
- [Hardware](#-hardware)
- [Circuit](#-circuit)
- [Quick start](#-quick-start)
- [Using it](#-using-it)
- [Adding your own song](#-adding-your-own-song)
- [Configuration](#️-configuration)
- [How it works](#-how-it-works)
- [Project structure](#-project-structure)
- [Troubleshooting](#️-troubleshooting)

## ⬇️ Download

**[oled-lyrics-sync.zip](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest/download/oled-lyrics-sync.zip)**, from the [latest release](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest).

| Folder in the zip | What it is |
|---|---|
| `OledLyricsSync/` | Main Arduino sketch + `lyrics.h` |
| `firmware/` | Precompiled `.hex` files for Arduino Uno |
| `tools/TapTimer/` | Tool for recording lyric timestamps |
| `wokwi/`, `docs/` | Simulation files, circuit diagram and previews |

## ✨ Features

- **"Ready" screen and 3-2-1 countdown** so you know exactly when to press play
- **Non-blocking timing** with `millis()`: no `delay()` while lyrics run
- **Automatic word wrap**: write lines normally, with no manual space padding
- **Centred text** horizontally and vertically (or top-left, one setting)
- **Per-line text size** (1, 2 or 3) for short punchy words or long lines
- **Lyrics stored in flash (`PROGMEM`)**, so they don't use the Uno's 2 KB of RAM
- **One-number sync offset** (`SYNC_OFFSET_MS`) to shift the whole song earlier or later
- **TapTimer tool** that records timestamps for a new song in a few minutes
- **Wokwi files** so you can try it in a browser without hardware

<p align="center"><img src="docs/images/screens.png" alt="Ready screen, countdown and a word-wrapped line" width="820"></p>

## 🧰 Hardware

| Part | Qty |
|---|---|
| Arduino Uno (or Nano / any ATmega328P board) | 1 |
| 0.96" OLED, SSD1306, 128x64, I2C | 1 |
| Jumper wires (+ breadboard, optional) | 4 |

## 🔌 Circuit

<p align="center"><img src="docs/images/circuit.png" alt="Wiring diagram: OLED GND to GND, VCC to 5V, SCL to A5, SDA to A4" width="820"></p>

| OLED pin | Arduino Uno | Wire |
|---|---|---|
| GND | GND | ⚫ black |
| VCC / VDD | 5V | 🔴 red |
| SCL | A5 | 🟡 yellow |
| SDA | A4 | 🔵 blue |

> The I2C address is `0x3C` on most modules. If the screen stays blank, set
> `OLED_ADDRESS` to `0x3D`. On an Arduino Nano the pins are the same (A4/A5).

## 🚀 Quick start

### Option A: Arduino IDE

1. Install the libraries from **Tools → Manage Libraries…**:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library` (offered automatically as a dependency)
2. Open `OledLyricsSync/OledLyricsSync.ino`.
3. Select **Board → Arduino Uno** and your port, then **Upload**.

### Option B: arduino-cli

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "Adafruit SSD1306" "Adafruit GFX Library"
arduino-cli compile --fqbn arduino:avr:uno OledLyricsSync
arduino-cli upload  --fqbn arduino:avr:uno -p /dev/ttyUSB0 OledLyricsSync
```

### Option C: ready-made firmware from a release

Download [**oled-lyrics-sync.zip**](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest/download/oled-lyrics-sync.zip) from the latest release.
It contains the source code and precompiled `.hex` files in `firmware/`:

```bash
avrdude -p atmega328p -c arduino -P /dev/ttyUSB0 -b 115200 \
        -U flash:w:firmware/OledLyricsSync-uno.hex:i
```

> The precompiled firmware shows the placeholder lines. For your own song, edit
> `lyrics.h` and upload with option A or B.

### Option D: try it in Wokwi (no hardware)

1. Create a new **Arduino Uno** project on [wokwi.com](https://wokwi.com).
2. Replace `diagram.json` with [`wokwi/diagram.json`](wokwi/diagram.json).
3. Add `libraries.txt` from [`wokwi/libraries.txt`](wokwi/libraries.txt).
4. Paste in `OledLyricsSync.ino`, add a new file `lyrics.h`, and press ▶.

## 🎤 Using it

1. Cue the song on your phone or laptop.
2. Reset or power the Arduino. It shows **Ready**, then **3 → 2 → 1**.
3. Press play the moment **1** disappears.
4. The lyrics appear in time with the song. The last line stays on screen.

## 📝 Adding your own song

All song data lives in [`OledLyricsSync/lyrics.h`](OledLyricsSync/lyrics.h):

```cpp
const LyricLine LYRICS[] PROGMEM = {
  //  time ms  size  text
  {      0,    2,   "Lyric line 01" },
  {   4770,    2,   "Lyric line 02" },
  // ...
  {  69120,    2,   "Lyric line 17" },
};
```

| Field | Meaning |
|---|---|
| `time` | Milliseconds after the countdown ends. Keep entries in increasing order. |
| `size` | `1` = 21 chars × 8 rows, `2` = 10 chars × 4 rows, `3` = 7 chars × 2 rows |
| `text` | Up to 40 characters. Word-wrapped automatically. |

The number of lines is counted automatically, so there is no `totalLines` to keep in sync.

> **Why placeholders?** Song lyrics are usually copyrighted, so this public
> repo ships with placeholder lines and the real timestamps. Put the real
> lines into your local `lyrics.h`.

### Recording timestamps with TapTimer

1. Upload [`tools/TapTimer/TapTimer.ino`](tools/TapTimer/TapTimer.ino).
2. Open the Serial Monitor at **115200 baud**, line ending **Newline**.
3. Press **Enter** to start the countdown, then start the song on **GO**.
4. Press **Enter** each time a new line begins. Every press prints a ready-to-paste row:
   ```
   {  4770, 2, "Lyric line 02" },
   ```
5. Paste the rows into `lyrics.h` and replace the text.

## ⚙️ Configuration

All settings are at the top of `OledLyricsSync.ino`:

| Constant | Default | Purpose |
|---|---|---|
| `OLED_ADDRESS` | `0x3C` | I2C address of the display |
| `READY_SCREEN_MS` | `2000` | How long "Ready" is shown |
| `COUNTDOWN_STEP_MS` | `1000` | Time per countdown number |
| `SYNC_OFFSET_MS` | `0` | Shift all lyrics: `+` = later, `−` = earlier |
| `CENTER_TEXT` | `true` | `false` = top-left text |
| `DEBUG_SERIAL` | `false` | Print each line's real vs planned time at 115200 baud |

## 🧠 How it works

```mermaid
flowchart LR
    A[Power on] --> B[Ready screen<br/>2 s]
    B --> C[Countdown<br/>3 · 2 · 1]
    C --> D[songStart = millis]
    D --> E{elapsed ≥ next<br/>line time?}
    E -- no --> E
    E -- yes --> F[Word-wrap + centre<br/>draw the line]
    F --> G{more lines?}
    G -- yes --> E
    G -- no --> H[Last line stays<br/>on screen]
```

The sketch never waits inside `loop()`. It only compares the elapsed time with the next
line's timestamp, so the timing stays accurate for the whole song.

**Resource use on an Arduino Uno:** about 17 KB of flash (53%) and 608 bytes of
static RAM (30%), plus the 1 KB display buffer the SSD1306 library allocates at start-up.

## 📁 Project structure

```
oled-lyrics-sync/
├── OledLyricsSync/
│   ├── OledLyricsSync.ino   # main sketch: screens, timing, word wrap
│   └── lyrics.h             # song timeline (edit this for a new song)
├── tools/
│   └── TapTimer/
│       └── TapTimer.ino     # records timestamps over Serial
├── wokwi/
│   ├── diagram.json         # circuit for the Wokwi simulator
│   └── libraries.txt
├── docs/images/             # circuit diagram and OLED previews
├── .github/workflows/
│   ├── compile.yml          # CI: compiles both sketches on every push
│   └── release.yml          # builds firmware + zip on every v* tag
├── CHANGELOG.md
├── LICENSE
└── README.md
```

## 🛠️ Troubleshooting

| Problem | Fix |
|---|---|
| Screen stays blank | Check the wiring, then try `OLED_ADDRESS 0x3D` |
| Lyrics are a little early or late | Change `SYNC_OFFSET_MS` (e.g. `150` or `-200`) |
| A line is cut off | Shorten it, or use a smaller text size |
| `Adafruit_SSD1306.h: No such file` | Install the two libraries listed above |
| Upload fails | Check the board/port, and close the Serial Monitor while uploading |

## 🗺️ Roadmap

- [ ] Start the song from the Arduino (DFPlayer Mini + SD card) to remove reaction-time lag
- [ ] Button to restart or pause the song
- [ ] Scrolling for lines longer than the screen
- [ ] Beat-synced animations between lines

## 🙏 Credits

- Built by **Forhad**
- Inspired by *Day 6: Lyrics Display in OLED* from [mi-robo/Mi-Robo-Projects](https://github.com/mi-robo/Mi-Robo-Projects)
- Uses the [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) and [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) libraries

## 📄 License

Released under the [MIT License](LICENSE).
