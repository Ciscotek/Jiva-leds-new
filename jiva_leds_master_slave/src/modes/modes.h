#ifndef MODES_H
#define MODES_H

#include "../leds.h"
#include "../helpers.h"

extern CRGB palette[];

/*
 * Ogni effetto riceve:
 *   justSwitched - true al primo frame del passo
 *   t            - ms trascorsi dall'inizio del passo (SINCRONIZZATO via radio)
 *
 * Gli effetti "geometrici" (wave, ants, rainbow, fill) calcolano la posizione
 * da t e dall'indice del LED a partire dal LED 0: due costumi con lo stesso t
 * mostrano esattamente la stessa cosa sullo stesso LED, a prescindere da
 * quanti LED hanno.
 */
void modeOff(bool justSwitched = false, uint32_t t = 0);
void modeSparks(bool justSwitched, uint32_t t);
void modeSparksColor(bool justSwitched, uint32_t t);
void modeSparksColorAll(bool justSwitched, uint32_t t);
void modeFill(bool justSwitched, uint32_t t);
void modeRainbow(bool justSwitched, uint32_t t);
void modeAnts(bool justSwitched, uint32_t t);
void modeAntsColor(bool justSwitched, uint32_t t);
void modeWave(bool justSwitched, uint32_t t);
void modeMicroWave(bool justSwitched, uint32_t t);

// Durata di un ciclo completo di fill (riempimento + pieno + dissolvenza), in ms
uint32_t fillCycleMs();

// Modulo sempre positivo (anche per x negativo)
static inline int16_t posMod(int32_t x, int16_t m) {
  int16_t r = x % m;
  return r < 0 ? r + m : r;
}

#endif
