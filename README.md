<div align="center">

# 🎵 OLED Lyrics Sync

**A mini offline karaoke display for Arduino.**
It shows timed lyric lines on a 0.96" OLED, in sync with a song playing on your phone or laptop.

![Platform](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino&logoColor=white)
![Display](https://img.shields.io/badge/display-SSD1306%20128x64-informational)
![Language](https://img.shields.io/badge/language-C%2B%2B-blue?logo=cplusplus)
![License](https://img.shields.io/badge/license-MIT-green)

</div>

---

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
- **GitHub Actions CI** that compiles every sketch on each push

## 🧰 Hardware

| Part | Qty |
|---|---|
| Arduino Uno (or Nano / any ATmega328P board) | 1 |
| 0.96" OLED, SSD1306, 128x64, I2C | 1 |
| Jumper wires (+ breadboard, optional) | 4 |

## 🔌 Wiring

| OLED pin | Arduino Uno |
|---|---|
| GND | GND |
| VCC / VDD | 5V |
| SCL | A5 |
| SDA | A4 |

```
  OLED SSD1306            Arduino Uno
  ┌───────────┐          ┌───────────┐
  │       GND ├──────────┤ GND       │
  │       VCC ├──────────┤ 5V        │
  │       SCL ├──────────┤ A5        │
  │       SDA ├──────────┤ A4        │
  └───────────┘          └───────────┘
```

> The I2C address is `0x3C` on most modules. If the screen stays blank, set
> `OLED_ADDRESS` to `0x3D`.

## 🚀 Getting started

### Arduino IDE

1. Install the libraries from **Tools → Manage Libraries…**:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library` (offered automatically as a dependency)
2. Open `OledLyricsSync/OledLyricsSync.ino`.
3. Select **Board → Arduino Uno** and your port, then **Upload**.

### arduino-cli

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "Adafruit SSD1306" "Adafruit GFX Library"
arduino-cli compile --fqbn arduino:avr:uno OledLyricsSync
arduino-cli upload  --fqbn arduino:avr:uno -p /dev/ttyUSB0 OledLyricsSync
```

### Try it in Wokwi (no hardware)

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
├── .github/workflows/
│   └── compile.yml          # CI: compiles both sketches for the Uno
├── LICENSE
└── README.md
```

## 🧠 How it works

```
setup():  init OLED → "Ready" → 3-2-1 countdown → songStart = millis()
loop():   elapsed = millis() − songStart
          if elapsed ≥ LYRICS[current].time → draw the line → current++
```

The sketch never waits inside `loop()`. It only compares the elapsed time with the next
line's timestamp, so the timing stays accurate for the whole song. Each line is
word-wrapped to fit the chosen text size and then centred on the 128×64 screen.

## 🛠️ Troubleshooting

| Problem | Fix |
|---|---|
| Screen stays blank | Check the wiring, then try `OLED_ADDRESS 0x3D` |
| Lyrics are a little early or late | Change `SYNC_OFFSET_MS` (e.g. `150` or `-200`) |
| A line is cut off | Shorten it, or use a smaller text size |
| `Adafruit_SSD1306.h: No such file` | Install the two libraries listed above |

## 🗺️ Roadmap

- [ ] Start the song from the Arduino (DFPlayer Mini + SD card) to remove reaction-time lag
- [ ] Button to restart or pause the song
- [ ] Scrolling for lines longer than the screen
- [ ] Beat-synced animations between lines

## 🙏 Credits

- Built by **Forhad & Munem**
- Inspired by *Day 6: Lyrics Display in OLED* from [mi-robo/Mi-Robo-Projects](https://github.com/mi-robo/Mi-Robo-Projects)
- Uses the [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) and [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) libraries

## 📄 License

Released under the [MIT License](LICENSE).
