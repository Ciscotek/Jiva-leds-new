#ifndef SYNC_H
#define SYNC_H

#include <Arduino.h>

/*
 * Sincronizzazione radio master/slave con subentro automatico.
 *
 * - Master = blocco con l'ID piu' basso ancora vivo (telecomando = 0).
 *   Trasmette lo stato ogni 500 ms (passo + ms trascorsi nel passo).
 * - Gli slave ascoltano e correggono il loro tempo senza far ripartire l'effetto.
 * - Se un blocco non sente un master con ID piu' basso per
 *   1500 ms + 300 ms * ID, diventa master lui.
 * - All'accensione ogni blocco ascolta 2 s e adotta lo stato in corso:
 *   riaccendere il telecomando a show avviato NON resetta niente.
 * - Ogni azione col pulsante (su qualsiasi blocco) aumenta la "versione" dello
 *   stato: vince sempre la piu' recente, uno stato vecchio non puo' annullarla.
 */

void syncSetup();
void syncLoop();
void syncLocalChange();  // chiamala dopo ogni azione del pulsante
bool syncIsMaster();
bool syncRadioOk();
void syncPrintInfo();

#endif
