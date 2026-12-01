#include "helpers.h"

/*
 * Se la striscia e' gia' tutta nera e l'ho gia' mandata, NON rifaccio show():
 * durante show() gli interrupt sono spenti (~9 ms con 300 LED) e la Serial
 * perde i caratteri in arrivo. Cosi' a costumi spenti la console funziona.
 */
void decay(uint32_t interval, uint8_t ammount) {
  static uint32_t timer = 0;
  static bool blackShown = false;
  if (millis() - timer > interval) {
    timer = millis();
    bool any = false;
    for(uint16_t i = 0; i < NUM_LEDS; i++) {
      leds[i].fadeToBlackBy(ammount);
      if (leds[i]) any = true;
    }
    if (!any && blackShown) return;
    show();
    blackShown = !any;
  }
}

void drawWave(bool justSwitched, uint32_t t, uint16_t interval, uint8_t count,
              uint8_t block, uint8_t gap) {
  static int32_t lastPos = -1;
  int32_t pos = (int32_t)(t / interval) * count;
  if (!justSwitched && pos == lastPos) return;
  lastPos = pos;

  const int16_t period = (int16_t)block + 1 + gap + 1;
  for (int16_t i = 0; i < NUM_LEDS; i++) {
    int16_t phase = posMod((int32_t)i - pos, period);
    if (phase <= block) {
      int16_t br = map(phase, 0, block, 0, 16);
      br = br * br;
      if (br > 255) br = 255;  // prima 256 andava in overflow e la testa diventava nera
      leds[i] = palette[0];
      leds[i] %= (uint8_t)br;
    } else {
      leds[i] = CRGB::Black;
    }
  }
  show();
}

// Colore pseudo-casuale ma deterministico per ogni blocco (uguale su tutti i costumi)
static uint8_t blockHue(int32_t blockIndex) {
  uint32_t x = (uint32_t)blockIndex * 2654435761UL;  // hash di Knuth
  x ^= x >> 15;
  x *= 2246822519UL;
  x ^= x >> 13;
  return (uint8_t)(x >> 24);
}

void drawAnts(bool justSwitched, uint32_t t, uint16_t interval, uint8_t count,
              uint8_t block, uint8_t gap, bool colorPerBlock) {
  static int32_t lastPos = -1;
  int32_t pos = (int32_t)(t / interval) * count;
  if (!justSwitched && pos == lastPos) return;
  lastPos = pos;

  const int16_t period = (int16_t)block + gap;
  for (int16_t i = 0; i < NUM_LEDS; i++) {
    int32_t x = (int32_t)i - pos;
    int16_t phase = posMod(x, period);
    if (phase >= block) {
      leds[i] = CRGB::Black;
    } else if (colorPerBlock) {
      int32_t blockIndex = (x - phase) / period;  // divisione esatta: floor anche per x < 0
      leds[i] = CHSV(blockHue(blockIndex), 255, 255);
    } else {
      leds[i] = palette[0];
    }
  }
  show();
}
