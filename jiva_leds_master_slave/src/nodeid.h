#ifndef NODEID_H
#define NODEID_H

#include <Arduino.h>

/*
 * ID del blocco, salvato in EEPROM. Si imposta UNA volta dal Serial Monitor:
 *   id 0   -> telecomando del regista (priorita' massima)
 *   id 1.. -> costumi e attrezzi (1 = primo sostituto del telecomando, ecc.)
 * Ogni blocco deve avere un ID diverso. ID non impostato = 255 (priorita' minima).
 */
#define NODE_ID_MAX    99
#define NODE_ID_UNSET  255

extern uint8_t myId;

void nodeIdSetup();
bool nodeIdSave(uint8_t id);

#endif
