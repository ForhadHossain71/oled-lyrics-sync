/*
 * OLED Lyrics Sync
 * ----------------
 * A mini offline karaoke display: shows timed lyric lines on a 128x64
 * SSD1306 I2C OLED, in sync with a song playing on a phone or laptop.
 *
 * Hardware : Arduino Uno + 0.96" SSD1306 OLED (I2C, address 0x3C)
 * Wiring   : GND -> GND, VCC -> 5V, SCL -> A5, SDA -> A4
 * Libraries: Adafruit SSD1306, Adafruit GFX Library
 *
 * Authors  : Forhad & Munem
 * License  : MIT (see LICENSE)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "lyrics.h"

// ----------------------------------------------------------------------------
// Configuration
// ----------------------------------------------------------------------------
constexpr uint8_t  SCREEN_WIDTH      = 128;
constexpr uint8_t  SCREEN_HEIGHT     = 64;
constexpr int8_t   OLED_RESET        = -1;    // OLED shares the Arduino reset pin
constexpr uint8_t  OLED_ADDRESS      = 0x3C;  // try 0x3D if the screen stays blank

constexpr uint16_t READY_SCREEN_MS   = 2000;  // how long "Ready" is shown
constexpr uint16_t COUNTDOWN_STEP_MS = 1000;  // time per countdown number

// Fine-tune the sync without editing every timestamp:
// positive = lyrics appear later, negative = lyrics appear earlier.
constexpr int16_t  SYNC_OFFSET_MS    = 0;

constexpr bool     CENTER_TEXT       = true;  // false = top-left, like the original sketch
constexpr bool     DEBUG_SERIAL      = false; // print each line's timing to Serial (115200)

// Size of one character of the built-in font at text size 1 (incl. spacing).
constexpr uint8_t  CHAR_W            = 6;
constexpr uint8_t  CHAR_H            = 8;
constexpr uint8_t  MAX_ROWS          = SCREEN_HEIGHT / CHAR_H;

// ----------------------------------------------------------------------------
// State
// ----------------------------------------------------------------------------
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

uint8_t  currentLine = 0;
uint32_t songStartMs = 0;

// ----------------------------------------------------------------------------
// Forward declarations
// ----------------------------------------------------------------------------
void showReady();
void runCountdown();
void showLyric(uint8_t index);
void drawWrappedText(const char* text, uint8_t size);
uint8_t wrapText(const char* text, uint8_t maxCols, uint8_t maxRows,
                 uint8_t* starts, uint8_t* lengths);

// ----------------------------------------------------------------------------
// Arduino entry points
// ----------------------------------------------------------------------------
void setup() {
  if (DEBUG_SERIAL) {
    Serial.begin(115200);
  }

  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    if (DEBUG_SERIAL) Serial.println(F("SSD1306 not found - check wiring/address"));
    while (true) {}  // nothing useful to do without a display
  }

  oled.setTextColor(SSD1306_WHITE);
  oled.setTextWrap(false);  // wrapping is done by drawWrappedText()

  showReady();
  delay(READY_SCREEN_MS);

  runCountdown();
  songStartMs = millis() + SYNC_OFFSET_MS;
}

void loop() {
  if (currentLine >= LYRIC_COUNT) {
    return;  // song finished: the last line stays on screen
  }

  // Signed so that a positive SYNC_OFFSET_MS simply waits instead of underflowing.
  const int32_t elapsed = (int32_t)(millis() - songStartMs);
  if (elapsed < 0) {
    return;
  }

  const uint32_t lineTime = pgm_read_dword(&LYRICS[currentLine].timeMs);
  if ((uint32_t)elapsed >= lineTime) {
    showLyric(currentLine);

    if (DEBUG_SERIAL) {
      Serial.print(F("Line "));
      Serial.print(currentLine + 1);
      Serial.print(F(" @ "));
      Serial.print(elapsed);
      Serial.print(F(" ms (planned "));
      Serial.print(lineTime);
      Serial.println(F(" ms)"));
    }

    currentLine++;
  }
}

// ----------------------------------------------------------------------------
// Screens
// ----------------------------------------------------------------------------
void showReady() {
  oled.clearDisplay();
  drawWrappedText("Ready", 2);
  oled.display();
}

void runCountdown() {
  for (uint8_t n = 3; n >= 1; n--) {
    char digit[2] = { (char)('0' + n), '\0' };
    oled.clearDisplay();
    drawWrappedText(digit, 4);
    oled.display();
    delay(COUNTDOWN_STEP_MS);
  }
  oled.clearDisplay();
  oled.display();
}

void showLyric(uint8_t index) {
  LyricLine line;
  memcpy_P(&line, &LYRICS[index], sizeof(LyricLine));
  line.text[LYRIC_MAX_LEN - 1] = '\0';

  oled.clearDisplay();
  drawWrappedText(line.text, line.textSize);
  oled.display();
}

// ----------------------------------------------------------------------------
// Text layout
// ----------------------------------------------------------------------------

// Draws text word-wrapped to the screen width. When CENTER_TEXT is true the
// block is centred horizontally and vertically, otherwise it starts top-left.
void drawWrappedText(const char* text, uint8_t size) {
  if (size < 1) size = 1;

  const uint8_t glyphW  = CHAR_W * size;
  const uint8_t glyphH  = CHAR_H * size;
  const uint8_t maxCols = SCREEN_WIDTH / glyphW;
  const uint8_t maxRows = SCREEN_HEIGHT / glyphH;
  if (maxCols == 0 || maxRows == 0) return;

  uint8_t starts[MAX_ROWS];
  uint8_t lengths[MAX_ROWS];
  const uint8_t rows = wrapText(text, maxCols, maxRows, starts, lengths);

  oled.setTextSize(size);

  const uint8_t blockH = rows * glyphH;
  int16_t y = CENTER_TEXT ? (SCREEN_HEIGHT - blockH) / 2 : 0;

  for (uint8_t r = 0; r < rows; r++) {
    // The last column of a glyph is spacing, so leave it out when centring.
    const int16_t rowW = lengths[r] * glyphW - size;
    const int16_t x = CENTER_TEXT ? (SCREEN_WIDTH - rowW) / 2 : 0;

    oled.setCursor(x < 0 ? 0 : x, y);
    for (uint8_t c = 0; c < lengths[r]; c++) {
      oled.write(text[starts[r] + c]);
    }
    y += glyphH;
  }
}

// Splits text into rows of at most maxCols characters, breaking at spaces
// where possible (a single word longer than a row is split). Fills the start
// index and length of each row and returns the number of rows.
uint8_t wrapText(const char* text, uint8_t maxCols, uint8_t maxRows,
                 uint8_t* starts, uint8_t* lengths) {
  const uint8_t len = strlen(text);
  uint8_t rows = 0;
  uint8_t i = 0;

  while (i < len && rows < maxRows) {
    while (i < len && text[i] == ' ') i++;  // skip spaces at the start of a row
    if (i >= len) break;

    const uint8_t rowStart = i;
    uint8_t j = i;
    int16_t lastSpace = -1;

    while (j < len && (uint8_t)(j - rowStart) < maxCols) {
      if (text[j] == ' ') lastSpace = j;
      j++;
    }

    uint8_t rowEnd;
    if (j >= len || text[j] == ' ') rowEnd = j;  // rest fits, or break falls on a space
    else if (lastSpace > rowStart)  rowEnd = (uint8_t)lastSpace;
    else                            rowEnd = j;  // one long word: hard break

    uint8_t end = rowEnd;
    while (end > rowStart && text[end - 1] == ' ') end--;  // trim trailing spaces

    starts[rows]  = rowStart;
    lengths[rows] = end - rowStart;
    rows++;
    i = rowEnd;
  }

  return rows;
}
