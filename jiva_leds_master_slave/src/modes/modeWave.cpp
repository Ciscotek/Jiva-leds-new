#include "modes.h"

#define M_WAVE_INTERVAL   75
#define M_WAVE_COUNT      4

#define M_WAVE_GAP        40
#define M_WAVE_BLOCK      50

void modeWave(bool justSwitched, uint32_t t) {
  drawWave(justSwitched, t, M_WAVE_INTERVAL, M_WAVE_COUNT, M_WAVE_BLOCK, M_WAVE_GAP);
}
