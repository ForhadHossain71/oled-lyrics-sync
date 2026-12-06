/*
 * lyrics.h — the song timeline shown on the OLED.
 *
 * Each entry is: { time in ms after the countdown ends, text size, "text" }
 *
 *   - time      : when the line appears, in milliseconds after "1" leaves the screen.
 *                 Entries must be in increasing time order.
 *   - text size : 1 = 21 chars x 8 rows, 2 = 10 chars x 4 rows, 3 = 7 chars x 2 rows.
 *   - text      : up to LYRIC_MAX_LEN - 1 characters. Long lines are word-wrapped
 *                 automatically, so no manual space padding is needed.
 *
 * Song lyrics are usually copyrighted, so this public repository ships with
 * placeholder lines. Replace them with your own lines locally.
 * Use tools/TapTimer to record the timestamps for a new song.
 */
#pragma once

#include <Arduino.h>

#define LYRIC_MAX_LEN 41  // 40 characters + null terminator

struct LyricLine {
  uint32_t timeMs;
  uint8_t  textSize;
  char     text[LYRIC_MAX_LEN];
};

// Stored in flash (PROGMEM) so the lyrics use none of the Uno's 2 KB of RAM.
const LyricLine LYRICS[] PROGMEM = {
  {     0, 2, "Lyric line 01" },
  {  4770, 2, "Lyric line 02" },
  { 10740, 2, "Lyric line 03" },
  { 14110, 2, "Lyric line 04" },
  { 16780, 2, "Lyric line 05" },
  { 21370, 2, "Lyric line 06" },
  { 27220, 2, "Lyric line 07" },
  { 30180, 2, "Lyric line 08" },
  { 36130, 2, "Lyric line 09" },
  { 40770, 2, "Lyric line 10" },
  { 46720, 2, "Lyric line 11" },
  { 52650, 2, "Lyric line 12" },
  { 57960, 2, "Lyric line 13" },
  { 60440, 2, "Lyric line 14" },
  { 62560, 2, "Lyric line 15" },
  { 66330, 2, "Lyric line 16" },
  { 69120, 2, "Lyric line 17" },
};

const uint8_t LYRIC_COUNT = sizeof(LYRICS) / sizeof(LYRICS[0]);
