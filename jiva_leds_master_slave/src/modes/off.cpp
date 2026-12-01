#include "modes.h"

#define M_OFF_INTERVAL       10
#define M_OFF_DECAY_AMMOUNT  10

void modeOff(bool justSwitched, uint32_t t) {
  decay(M_OFF_INTERVAL, M_OFF_DECAY_AMMOUNT);
}
