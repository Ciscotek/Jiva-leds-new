#include <Arduino.h>
#include <VirtualButton.h>

#include "leds.h"
#include "nodeid.h"
#include "show.h"
#include "sync.h"

#ifdef ESP8266
#include <ESP8266WiFi.h>
#endif

/*
 * Pulsante (uguale a prima, su qualsiasi blocco, comanda tutti):
 *   tenuto 2 s   -> accende (dal passo 0) / spegne
 *   click        -> passo successivo        (solo se acceso)
 *   doppio click -> blocca / sblocca effetto (solo se acceso)
 *
 * Serial Monitor (115200):
 *   id N   -> imposta l'ID del blocco (0 = telecomando regista, 1..99 = costumi/attrezzi)
 *   info   -> stato del blocco
 */

VButton btn;
static bool btnPinInversed;

static void randomSetup() {
#if defined(__AVR__)
  // A6/A7 del Nano non sono collegati: il loro rumore da' un seme diverso a ogni accensione
  uint32_t seed = micros();
  for (uint8_t i = 0; i < 32; i++) {
    seed = (seed << 1) ^ (analogRead(A6) & 1) ^ ((analogRead(A7) & 1) << 1);
  }
  randomSeed(seed);
#endif
  // ESP8266: random() usa gia' il generatore hardware
}

static void serialConsole() {
  static char buf[16];
  static uint8_t len = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      buf[len] = 0;
      if (len) {
        if (strncmp(buf, "id ", 3) == 0) {
          int id = atoi(buf + 3);
          if (id >= 0 && id <= NODE_ID_MAX && nodeIdSave(id)) {
            Serial.print(F("ID salvato: "));
            Serial.println(id);
          } else {
            Serial.println(F("ID non valido (0..99)"));
          }
        } else if (strcmp(buf, "info") == 0) {
          syncPrintInfo();
        } else {
          Serial.println(F("comandi: id N | info"));
        }
      }
      len = 0;
    } else if (len < sizeof(buf) - 1) {
      buf[len++] = c;
    }
  }
}

void setup() {
  delay(100);
#ifdef ESP8266
  WiFi.mode(WIFI_OFF);   // il WiFi consuma ~70 mA e disturba i 2,4 GHz
  WiFi.forceSleepBegin();
  delay(1);
#endif
  btn.setHoldTimeout(2000);
  Serial.begin(115200);
  Serial.println(F("\nStart"));

  nodeIdSetup();
  Serial.print(F("ID blocco: "));
  Serial.println(myId);
  if (myId == NODE_ID_UNSET) {
    Serial.println(F("!! ID non impostato: scrivi 'id N' nel Serial Monitor"));
  }

  randomSetup();
  ledsSetup();
  showSetup();
  syncSetup();
  delay(100);

  pinMode(BTN_PIN, INPUT);
  btnPinInversed = digitalRead(BTN_PIN);
}

void loop() {
  btn.poll(btnPinInversed ^ digitalRead(BTN_PIN));

  syncLoop();
  serialConsole();

  if (btn.hasClicks(1) && state.enabled) {
    Serial.println(F("click: passo successivo"));
    showNext();
    syncLocalChange();
  }

  if (btn.hasClicks(2) && state.enabled) {
    state.frozen = !state.frozen;
    Serial.print(F("doppio click: blocco "));
    Serial.println(state.frozen);
    if (!state.frozen) showNext();
    syncLocalChange();
  }

  if (btn.held()) {
    if (state.enabled) {
      state.enabled = false;
      Serial.println(F("hold: spengo"));
    } else {
      state.enabled = true;
      state.frozen = false;
      showGoto(0);
      Serial.println(F("hold: accendo"));
    }
    syncLocalChange();
  }

  showLoop();
}
