#include "modes.h"

#define M_MICRO_WAVE_INTERVAL   75
#define M_MICRO_WAVE_COUNT      1

#define M_MICRO_WAVE_GAP        15
#define M_MICRO_WAVE_BLOCK      15

void modeMicroWave(bool justSwitched, uint32_t t) {
  drawWave(justSwitched, t, M_MICRO_WAVE_INTERVAL, M_MICRO_WAVE_COUNT,
           M_MICRO_WAVE_BLOCK, M_MICRO_WAVE_GAP);
}
