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

LyricLine lyrics[] = {

  {0,      "You look  into my   eyes",          2},
  {4770,   "You can't recognize my face",       2},
  {10740,  "You're in my world  now",           2},
  {14110,  "You can   stay",                    2},
  {16780,  "You can   stay",                    2},
  {21370,  "But you   belong to me",            2},
  {27220,  "You belong to me",                  2},
  {30180,  "If it     hurts to  breathe",       2},
  {36130,  "Open the  window",                  2},
  {40770,  "Oh, your  mind wants to leave",     2},
  {46720,  "But you   can't go",                2},
  {52650,  "This is   a happy   house",         2},
  {57960,  "We are    happy here",              2},
  {60440,  "In a happy house",                  2},
  {62560,  "Oh this is fun, fun, fun fun",    2},
  {66330,  "Fun, fun  fun fun",                2},
  {69120,  "Fun, fun  fun fun",          2},
  {80780,  "Dev By    Forhad ", 2}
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


eta amar banano now amar git e professional and superb ekta repo create koro etar upor and amar ino code thakbe
