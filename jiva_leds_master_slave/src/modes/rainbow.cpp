#include "modes.h"

// Arcobaleno che scorre verso i LED alti, ancorato al LED 0.
#define M_RAINBOW_LENGTH       247   // LED per un giro completo di colori (come la versione a 247 LED)
#define M_RAINBOW_MS_PER_LED   8     // velocita': ~1 LED ogni 8 ms (come prima, limitata dal show())

void modeRainbow(bool justSwitched, uint32_t t) {
  static int32_t lastPos = -1;
  int32_t pos = t / M_RAINBOW_MS_PER_LED;
  if (!justSwitched && pos == lastPos) return;
  lastPos = pos;

  for (int16_t i = 0; i < NUM_LEDS; i++) {
    int16_t p = posMod((int32_t)i - pos, M_RAINBOW_LENGTH);
    leds[i] = CHSV((uint16_t)p * 256 / M_RAINBOW_LENGTH, 255, 255);
  }
  show();
}
