<div align="center">

# 🎵 OLED Lyrics Sync

**A mini offline karaoke display for Arduino.**
It shows timed lyric lines on a 0.96" OLED, in sync with a song playing on your phone or laptop.

[![Release](https://img.shields.io/github/v/release/ForhadHossain71/oled-lyrics-sync)](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest)
![Platform](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino&logoColor=white)
![Display](https://img.shields.io/badge/display-SSD1306%20128x64-informational)
[![License](https://img.shields.io/badge/license-MIT-green)](LICENSE)

<img src="docs/images/demo.gif" alt="OLED preview: Ready, countdown, then lyric lines" width="420">

### [⬇️ Download oled-lyrics-sync.zip](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest/download/oled-lyrics-sync.zip)

</div>

---

## What it does

1. Shows **Ready** for 2 seconds
2. Counts down **3 → 2 → 1**. Press play on the song when **1** disappears.
3. Shows each lyric line at its exact time, using `millis()` (no `delay()` while lyrics run)
4. Ends with a **Dev By Forhad** screen

Everything is in **one file**: [`OledLyricsSync/OledLyricsSync.ino`](OledLyricsSync/OledLyricsSync.ino).

<p align="center"><img src="docs/images/screens.png" alt="Ready screen, countdown and a lyric line" width="820"></p>

## Hardware

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| 0.96" OLED, SSD1306, 128x64, I2C | 1 |
| Jumper wires | 4 |

## Circuit

<p align="center"><img src="docs/images/circuit.png" alt="Wiring diagram: OLED GND to GND, VCC to 5V, SCL to A5, SDA to A4" width="820"></p>

| OLED pin | Arduino Uno |
|---|---|
| GND | GND |
| VCC | 5V |
| SCL | A5 |
| SDA | A4 |

## Upload

1. In the Arduino IDE, open **Tools → Manage Libraries…** and install:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
2. Open `OledLyricsSync/OledLyricsSync.ino`.
3. Select **Board → Arduino Uno** and your port, then click **Upload**.

**No IDE?** The [release zip](https://github.com/ForhadHossain71/oled-lyrics-sync/releases/latest/download/oled-lyrics-sync.zip)
has a ready-made `firmware/OledLyricsSync-uno.hex`:

```bash
avrdude -p atmega328p -c arduino -P /dev/ttyUSB0 -b 115200 -U flash:w:firmware/OledLyricsSync-uno.hex:i
```

**No hardware?** Create an Arduino Uno project on [wokwi.com](https://wokwi.com), paste in
[`wokwi/diagram.json`](wokwi/diagram.json) and the `.ino` file, and press ▶.

## Add your song

Edit the `lyrics[]` array in the `.ino` file:

```cpp
LyricLine lyrics[] = {
  // {time in ms, "text", text size}
  {0,      "Line 01",            2},
  {4770,   "Line 02",            2},
  ...
  {80780,  "Dev By    Forhad",   2}
};

int totalLines = 18;   // must match the number of lines above
```

- **time**: milliseconds after the countdown ends
- **text size 2**: 10 characters per row, 4 rows. Add spaces to push a word onto the next row,
  e.g. `"Dev By    Forhad"` shows `Dev By` on row 1 and `Forhad` on row 2.
- **totalLines**: update it whenever you add or remove lines

**Getting the times:** upload [`tools/TapTimer/TapTimer.ino`](tools/TapTimer/TapTimer.ino), open the
Serial Monitor (115200 baud), press Enter to start, then press Enter at every new line of the song.
It prints the time of each press.

## Files

```
oled-lyrics-sync/
├── OledLyricsSync/
│   └── OledLyricsSync.ino   # the sketch
├── tools/TapTimer/
│   └── TapTimer.ino         # helper for recording line times
├── wokwi/                   # Wokwi simulator circuit
├── docs/images/             # circuit diagram and previews
├── CHANGELOG.md
├── LICENSE
└── README.md
```

## Troubleshooting

| Problem | Fix |
|---|---|
| Screen stays blank | Check the wiring; some modules use address `0x3D` instead of `0x3C` |
| Lyrics early or late | Press play exactly when **1** disappears, or adjust the times |
| Last lines never show | `totalLines` is smaller than the number of lines |
| `Adafruit_SSD1306.h: No such file` | Install the two libraries above |

## Credits

- Developed by **Forhad**
- Inspired by *Day 6: Lyrics Display in OLED* from [mi-robo/Mi-Robo-Projects](https://github.com/mi-robo/Mi-Robo-Projects)
- Uses the [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) and [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) libraries

## License

[MIT](LICENSE)
