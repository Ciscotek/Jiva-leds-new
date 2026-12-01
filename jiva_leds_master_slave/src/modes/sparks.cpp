#include "modes.h"

#define M_SPARKS_INTERVAL       10
#define M_SPARKS_ON_CHANCE      5
#define N_SPARKS_ON_LOW_CHANCE  6
#define M_SPARKS_BR_MIN         255
#define M_SPARKS_BR_MAX         255
#define M_SPARKS_DECAY_INTERVAL 30
#define M_SPARKS_DECAY_AMMOUNT  100

void modeSparks(bool justSwitched, uint32_t t) {
  static uint32_t timer = 0;
  if (millis() - timer > M_SPARKS_INTERVAL) {
    timer = millis();

    for (uint16_t i = 0; i < NUM_LEDS; i++) {
      if (leds[i][0] + leds[i][1] + leds[i][2] > 0) continue;

      if (random(0, 255) < M_SPARKS_ON_CHANCE) {
        leds[i] = palette[0];
      } else if (random(0, 255) < N_SPARKS_ON_LOW_CHANCE) {
        leds[i] = palette[0];
        leds[i] %= 10;
      }
    }
    show();
  }

  decay(M_SPARKS_DECAY_INTERVAL, M_SPARKS_DECAY_AMMOUNT);
}
