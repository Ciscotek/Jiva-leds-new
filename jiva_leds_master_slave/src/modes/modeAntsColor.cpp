#include "modes.h"

#define M_ANTS_COLOR_INTERVAL 55
#define M_ANTS_COLOR_COUNT 1

#define M_ANTS_COLOR_GAP 10
#define M_ANTS_COLOR_BLOCK 10

// Ogni blocco ha un colore "casuale" ma identico su tutti i costumi
void modeAntsColor(bool justSwitched, uint32_t t) {
  drawAnts(justSwitched, t, M_ANTS_COLOR_INTERVAL, M_ANTS_COLOR_COUNT,
           M_ANTS_COLOR_BLOCK, M_ANTS_COLOR_GAP, true);
}
