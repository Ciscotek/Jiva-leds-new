#include "nodeid.h"
#include <EEPROM.h>

// Indirizzo lontano da 0: il vecchio config.cpp usava i byte 0..19
#define ID_EEPROM_ADDR  64
#define ID_EEPROM_MAGIC 0xA7

uint8_t myId = NODE_ID_UNSET;

void nodeIdSetup() {
#ifdef ESP8266
  EEPROM.begin(128);
#endif
  uint8_t magic = EEPROM.read(ID_EEPROM_ADDR);
  uint8_t id = EEPROM.read(ID_EEPROM_ADDR + 1);
  if (magic == ID_EEPROM_MAGIC && id <= NODE_ID_MAX) {
    myId = id;
  } else {
    myId = NODE_ID_UNSET;
  }
}

bool nodeIdSave(uint8_t id) {
  if (id > NODE_ID_MAX) return false;
  EEPROM.write(ID_EEPROM_ADDR, ID_EEPROM_MAGIC);
  EEPROM.write(ID_EEPROM_ADDR + 1, id);
#ifdef ESP8266
  EEPROM.commit();
#endif
  myId = id;
  return true;
}
