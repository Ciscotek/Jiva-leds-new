#include "modes.h"

/*
 * Fill a tempo fisso: il riempimento scende dall'ultimo LED (NUM_LEDS-1) al LED 0.
 * Su una striscia piu' corta di NUM_LEDS il riempimento "parte nel vuoto" e
 * arriva sul LED 0 nello stesso istante di tutti gli altri costumi.
 *
 * Ciclo: [riempimento NUM_LEDS * MS_PER_LED] [pieno FULL_DELAY] [dissolvenza DECAY_DURATION]
 */
#define M_FILL_MS_PER_LED         4      // ~ come prima: 2 LED ogni ~8 ms
#define M_FILL_FULL_DELAY         500
#define M_FILL_DECAY_INTERVAL     50
#define M_FILL_DECAY_AMMOUNT      30
#define M_FILL_DECAY_DURATION     2000

#define M_FILL_FILL_MS  ((uint32_t)NUM_LEDS * M_FILL_MS_PER_LED)

uint32_t fillCycleMs() {
  return M_FILL_FILL_MS + M_FILL_FULL_DELAY + M_FILL_DECAY_DURATION;
}

void modeFill(bool justSwitched, uint32_t t) {
  static int16_t  lastFront = -1;   // ultimo LED riempito disegnato
  static int16_t  lastDecay = -1;   // ultimo passo di dissolvenza disegnato
  static uint8_t  phase = 255;      // 0 riempimento, 1 pieno, 2 dissolvenza
  static uint32_t lastCycle = 0xFFFFFFFF;

  uint32_t cycle = t / fillCycleMs();
  uint32_t tc    = t % fillCycleMs();

  if (justSwitched || cycle != lastCycle) {
    lastCycle = cycle;
    lastFront = NUM_LEDS;  // niente ancora riempito in questo ciclo
    lastDecay = -1;
    phase = 255;
  }

  if (tc < M_FILL_FILL_MS) {
    // --- riempimento ---
    int16_t front = NUM_LEDS - 1 - (int16_t)(tc / M_FILL_MS_PER_LED);
    if (front < 0) front = 0;
    if (front != lastFront || phase != 0) {
      for (int16_t i = front; i < lastFront && i < NUM_LEDS; i++) leds[i] = palette[0];
      lastFront = front;
      phase = 0;
      show();
    }
  } else if (tc < M_FILL_FILL_MS + M_FILL_FULL_DELAY) {
    // --- tutto pieno ---
    if (phase != 1) {
      fill_solid(leds, NUM_LEDS, palette[0]);
      phase = 1;
      show();
    }
  } else {
    // --- dissolvenza: come prima, fadeToBlackBy(30) ogni 50 ms, ma calcolata da t ---
    int16_t step = (tc - M_FILL_FILL_MS - M_FILL_FULL_DELAY) / M_FILL_DECAY_INTERVAL;
    if (step != lastDecay) {
      CRGB c = palette[0];
      for (int16_t k = 0; k <= step; k++) c.fadeToBlackBy(M_FILL_DECAY_AMMOUNT);
      fill_solid(leds, NUM_LEDS, c);
      lastDecay = step;
      phase = 2;
      show();
    }
  }
}
