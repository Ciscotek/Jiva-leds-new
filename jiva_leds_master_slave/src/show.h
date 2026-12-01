#ifndef SHOW_H
#define SHOW_H

#include <Arduino.h>

/*
 * Stato dello show, identico su tutti i blocchi (sincronizzato via radio).
 */
struct ShowState {
  bool     enabled;    // costumi accesi
  bool     frozen;     // effetto bloccato (doppio click)
  uint8_t  seqPos;     // passo corrente della sequenza
  uint32_t stepStart;  // millis() locale a cui e' iniziato il passo corrente
  uint16_t version;    // aumenta a ogni azione umana (pulsante): vince sempre la piu' recente
};

extern ShowState state;

uint8_t  seqLength();
uint32_t stepDuration(uint8_t pos);  // durata del passo in ms (i fill: count * ciclo fill)
uint32_t showElapsed();              // ms trascorsi nel passo corrente

void showSetup();
void showLoop();   // avanzamento automatico dei passi + disegno dell'effetto

// Applica uno stato ricevuto. Se il passo cambia, l'effetto riparte; altrimenti
// viene solo corretto il tempo (nessuno scatto).
void showApply(bool enabled, bool frozen, uint8_t seqPos, uint32_t elapsed);

void showGoto(uint8_t seqPos);  // vai al passo, da zero
void showNext();                // passo successivo, da zero

#endif
