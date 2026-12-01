#include "modes.h"

#define M_ANTS_INTERVAL 50
#define M_ANTS_COUNT 1

#define M_ANTS_GAP 30
#define M_ANTS_BLOCK 3

void modeAnts(bool justSwitched, uint32_t t) {
  drawAnts(justSwitched, t, M_ANTS_INTERVAL, M_ANTS_COUNT, M_ANTS_BLOCK, M_ANTS_GAP, false);
}
