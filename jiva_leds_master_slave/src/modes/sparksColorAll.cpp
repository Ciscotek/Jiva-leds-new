#include "modes.h"

#define M_SPARKS_COLOR_ALL_INTERVAL       10
#define M_SPARKS_COLOR_ALL_ON_CHANCE      5
#define N_SPARKS_COLOR_ALL_ON_LOW_CHANCE  6
#define M_SPARKS_COLOR_ALL_BR_MIN         255
#define M_SPARKS_COLOR_ALL_BR_MAX         255
#define M_SPARKS_COLOR_ALL_DECAY_INTERVAL 30
#define M_SPARKS_COLOR_ALL_DECAY_AMMOUNT  100

#define M_SPARKS_COLOR_ALL_HUE_INTERVAL   50
#define M_SPARKS_COLOR_ALL_HUE_STEP       1

void modeSparksColorAll(bool justSwitched, uint32_t t) {
  static uint32_t timer = 0;
  // tinta calcolata da t: ruota allo stesso modo su tutti i costumi
  uint8_t hue = (t / M_SPARKS_COLOR_ALL_HUE_INTERVAL) * M_SPARKS_COLOR_ALL_HUE_STEP;

  if (millis() - timer > M_SPARKS_COLOR_ALL_INTERVAL) {
    timer = millis();

    for (uint16_t i = 0; i < NUM_LEDS; i++) {
      if (leds[i][0] + leds[i][1] + leds[i][2] > 0) continue;

      if (random(0, 255) < M_SPARKS_COLOR_ALL_ON_CHANCE) {
        leds[i] = CHSV(hue, 255, 255);
      } else if (random(0, 255) < N_SPARKS_COLOR_ALL_ON_LOW_CHANCE) {
        leds[i] = CHSV(hue, 255, 255);
        leds[i] %= 10;
      }
    }

    show();
  }




  decay(M_SPARKS_COLOR_ALL_DECAY_INTERVAL, M_SPARKS_COLOR_ALL_DECAY_AMMOUNT);
}
