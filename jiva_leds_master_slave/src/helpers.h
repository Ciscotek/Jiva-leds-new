#ifndef HELPERS_H
#define HELPERS_H

#include "modes/modes.h"

void decay(uint32_t interval, uint8_t ammount);

/*
 * Onda a blocchi che scorre verso i LED alti, ancorata al LED 0.
 *   pos   = (t / interval) * count     (calcolata da t => sincronizzata)
 *   fase  = (i - pos) mod periodo
 *   blocco: fase 0..block  -> luminosita' a rampa quadratica (coda scura, testa luminosa)
 *   gap   : il resto       -> nero
 * Periodo = block + 1 + gap + 1, identico alla geometria della versione precedente.
 */
void drawWave(bool justSwitched, uint32_t t, uint16_t interval, uint8_t count,
              uint8_t block, uint8_t gap);

/*
 * Formiche (blocchi pieni) che scorrono verso i LED alti, ancorate al LED 0.
 * Se colorPerBlock = true ogni blocco ha un colore proprio, uguale su tutti i costumi.
 */
void drawAnts(bool justSwitched, uint32_t t, uint16_t interval, uint8_t count,
              uint8_t block, uint8_t gap, bool colorPerBlock);

#endif
