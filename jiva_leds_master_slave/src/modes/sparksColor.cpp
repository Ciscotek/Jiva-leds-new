#include "modes.h"

#define M_SPARKS_COLOR_INTERVAL       10
#define M_SPARKS_COLOR_ON_CHANCE      15
#define N_SPARKS_COLOR_ON_LOW_CHANCE  6
#define M_SPARKS_COLOR_BR_MIN         255
#define M_SPARKS_COLOR_BR_MAX         255
#define M_SPARKS_COLOR_DECAY_INTERVAL 60
#define M_SPARKS_COLOR_DECAY_AMMOUNT  100

void modeSparksColor(bool justSwitched, uint32_t t) {
  static uint32_t timer = 0;
  if (millis() - timer > M_SPARKS_COLOR_INTERVAL) {
    timer = millis();

    for (uint16_t i = 0; i < NUM_LEDS; i++) {
      if (leds[i][0] + leds[i][1] + leds[i][2] > 0) continue;

      if (random(0, 255) < M_SPARKS_COLOR_ON_CHANCE) {
        leds[i] = CHSV(random(0, 255), 255, 255);
      } else if (random(0, 255) < N_SPARKS_COLOR_ON_LOW_CHANCE) {
        leds[i] = CHSV(random(0, 255), 255, 255);
        leds[i] %= 10;
      }
    }

    show();
  }

  decay(M_SPARKS_COLOR_DECAY_INTERVAL, M_SPARKS_COLOR_DECAY_AMMOUNT);
}
