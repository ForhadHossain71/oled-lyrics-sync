#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

struct LyricLine {
  unsigned long time;
  const char* text;
  int size;
};

// {time in ms after the countdown, "text", text size}
// Put your own lyric lines in place of "Line 01", "Line 02", ...
LyricLine lyrics[] = {

  {0,      "Line 01",                           2},
  {4770,   "Line 02",                           2},
  {10740,  "Line 03",                           2},
  {14110,  "Line 04",                           2},
  {16780,  "Line 05",                           2},
  {21370,  "Line 06",                           2},
  {27220,  "Line 07",                           2},
  {30180,  "Line 08",                           2},
  {36130,  "Line 09",                           2},
  {40770,  "Line 10",                           2},
  {46720,  "Line 11",                           2},
  {52650,  "Line 12",                           2},
  {57960,  "Line 13",                           2},
  {60440,  "Line 14",                           2},
  {62560,  "Line 15",                           2},
  {66330,  "Line 16",                           2},
  {69120,  "Line 17",                           2},
  {80780,  "Dev By    Forhad",                  2}
};

int totalLines = 18;
int currentLine = 0;

unsigned long songStartTime;

void setup() {

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  oled.setTextColor(SSD1306_WHITE);

  showReady();

  delay(2000);

  runCountdown();

  songStartTime = millis();
}

void loop() {

  unsigned long elapsed = millis() - songStartTime;

  if (currentLine < totalLines &&
      elapsed >= lyrics[currentLine].time) {

    oled.clearDisplay();

    oled.setTextSize(lyrics[currentLine].size);

    // Start from top-left
    oled.setCursor(0, 0);

    oled.print(lyrics[currentLine].text);

    oled.display();

    currentLine++;
  }
}

void showReady() {

  oled.clearDisplay();

  oled.setTextSize(2);

  oled.setCursor(0, 0);

  oled.print("Ready");

  oled.display();
}

void runCountdown() {

  int nums[] = {3, 2, 1};

  for (int i = 0; i < 3; i++) {

    oled.clearDisplay();

    oled.setTextSize(4);

    oled.setCursor(56, 24);

    oled.print(nums[i]);

    oled.display();

    delay(1000);
  }

  oled.clearDisplay();
  oled.display();
}
