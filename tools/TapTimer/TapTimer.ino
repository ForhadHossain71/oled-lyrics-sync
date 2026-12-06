/*
 * TapTimer: record lyric timestamps for OLED Lyrics Sync.
 *
 * How to use:
 *   1. Upload this sketch (the OLED can stay connected; it is not used).
 *   2. Open the Serial Monitor at 115200 baud, line ending "Newline".
 *   3. Press Enter once: a 3-2-1 countdown starts, same as the main sketch.
 *   4. Start the song when the countdown says GO.
 *   5. Press Enter every time a new lyric line starts.
 *
 * Every Enter prints a ready-to-paste line for the lyrics[] array, for example:
 *   {4770,   "Line 02", 2},
 *
 * Author : Forhad
 * License: MIT
 */

constexpr uint16_t COUNTDOWN_STEP_MS = 1000;  // keep equal to the main sketch

uint32_t startMs   = 0;
uint8_t  lineCount = 0;
bool     running   = false;

void waitForEnter() {
  while (true) {
    if (Serial.available() && Serial.read() == '\n') return;
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}

  Serial.println(F("TapTimer: press Enter to start the countdown."));
  waitForEnter();

  for (uint8_t n = 3; n >= 1; n--) {
    Serial.println(n);
    delay(COUNTDOWN_STEP_MS);
  }
  Serial.println(F("GO - start the song now. Press Enter at each new line."));
  Serial.println();

  startMs = millis();
  running = true;
}

void loop() {
  if (!running || !Serial.available()) return;
  if (Serial.read() != '\n') return;

  const uint32_t t = millis() - startMs;
  lineCount++;

  char num[12];
  snprintf(num, sizeof(num), "%lu,", (unsigned long)t);

  char buf[48];
  snprintf(buf, sizeof(buf), "  {%-8s \"Line %02u\", 2},", num, lineCount);
  Serial.println(buf);
}
