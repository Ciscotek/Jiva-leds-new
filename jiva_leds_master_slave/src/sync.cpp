#include "sync.h"
#include "show.h"
#include "nodeid.h"
#include <RF24.h>

#define RADIO_PIPE_ADDRESS    0x0102030405060708LL
#define RADIO_CHANNEL         0x65

#ifndef SHOW_ID
#define SHOW_ID 1
#endif

#define PKT_MAGIC             0x4A   // 'J'
#define PKT_STATE             1      // battito del master
#define PKT_CMD               2      // azione del pulsante
#define PKT_REPLY             3      // correzione di uno stato vecchio

#define BOOT_LISTEN_MS        2000   // ascolto iniziale prima di poter comandare
#define HEARTBEAT_MS          500    // ogni quanto il master trasmette
#define MASTER_TIMEOUT_MS     1500   // + MASTER_STAGGER_MS * ID
#define MASTER_STAGGER_MS     300
#define MASTER_STAGGER_MAX_ID 14     // oltre l'ID 14 il tempo di subentro non cresce piu'
#define SYNC_TOLERANCE_MS     40     // sotto questo scarto non correggo il tempo
#define BOUNDARY_MS           250    // tolleranza al cambio passo (slave appena avanti)
#define CMD_COPIES            3      // copie immediate di un comando
#define CMD_RETRY_MS          150    // ritrasmissione finche' il master non conferma
#define CMD_MAX_RETRIES       8
#define RADIO_CHECK_MS        3000   // controllo salute modulo radio
#define RX_LATENCY_MS         2      // ritardo medio di ricezione

struct __attribute__((__packed__)) Packet {
  uint8_t  magic;
  uint8_t  showId;
  uint8_t  sender;
  uint8_t  type;
  uint16_t version;
  uint8_t  flags;     // bit0 enabled, bit1 frozen
  uint8_t  seqPos;
  uint32_t elapsed;   // ms trascorsi nel passo
};

static RF24 radio(RF_CE, RF_CS);
static bool     radioOk = false;
static bool     synced = false;       // ho gia' uno stato valido (adottato o mio)
static bool     master = false;
static uint32_t bootTime = 0;
static uint32_t lastLowerState = 0;   // ultimo battito ricevuto da un ID piu' basso
static uint8_t  lastMasterId = 255;
static uint32_t lastHeartbeat = 0;
static uint32_t lastRadioCheck = 0;
static uint32_t replyAt = 0;          // 0 = nessuna risposta programmata
static uint16_t pendingVersion = 0;
static uint8_t  pendingRetries = 0;
static uint32_t pendingNext = 0;

static bool newer(uint16_t a, uint16_t b) { return (int16_t)(a - b) > 0; }

static uint32_t masterTimeout() {
  uint8_t k = myId > MASTER_STAGGER_MAX_ID ? MASTER_STAGGER_MAX_ID : myId;
  return MASTER_TIMEOUT_MS + (uint32_t)MASTER_STAGGER_MS * k;
}

static bool radioInit() {
  if (!radio.begin()) return false;
  radio.setAutoAck(false);
  radio.setPayloadSize(sizeof(Packet));
  radio.openReadingPipe(1, RADIO_PIPE_ADDRESS);
  radio.openWritingPipe(RADIO_PIPE_ADDRESS);
  radio.setChannel(RADIO_CHANNEL);
  radio.setPALevel(RF24_PA_MAX);
  radio.setDataRate(RF24_250KBPS);
  radio.powerUp();
  radio.startListening();
  return radio.isChipConnected();
}

static void send(uint8_t type, uint8_t copies) {
  if (!radioOk) return;
  Packet p;
  p.magic = PKT_MAGIC;
  p.showId = SHOW_ID;
  p.sender = myId;
  p.type = type;
  p.version = state.version;
  p.flags = (state.enabled ? 1 : 0) | (state.frozen ? 2 : 0);
  p.seqPos = state.seqPos;
  p.elapsed = showElapsed();
  radio.stopListening();
  for (uint8_t i = 0; i < copies; i++) radio.write(&p, sizeof(p));
  radio.startListening();
}

static void adopt(const Packet &p) {
  showApply(p.flags & 1, p.flags & 2, p.seqPos, p.elapsed + RX_LATENCY_MS);
  state.version = p.version;
}

// Stessa versione, arriva dal master: allineo il tempo senza far ripartire l'effetto
static void softSync(const Packet &p) {
  bool en = p.flags & 1, fr = p.flags & 2;
  if (en != state.enabled || fr != state.frozen) { adopt(p); return; }
  if (!en) return;

  if (p.seqPos != state.seqPos) {
    // Sono appena passato al passo successivo e il master no (questione di ms): ignoro
    uint8_t prev = state.seqPos ? state.seqPos - 1 : seqLength() - 1;
    if (!fr && p.seqPos == prev) {
      uint32_t d = stepDuration(prev);
      uint32_t left = p.elapsed < d ? d - p.elapsed : 0;
      if (left < BOUNDARY_MS) return;
    }
    adopt(p);
    return;
  }

  uint32_t target = millis() - p.elapsed - RX_LATENCY_MS;
  int32_t diff = (int32_t)(target - state.stepStart);
  if (diff > SYNC_TOLERANCE_MS || diff < -SYNC_TOLERANCE_MS) state.stepStart = target;
}

static void handle(const Packet &p) {
  if (p.magic != PKT_MAGIC || p.showId != SHOW_ID) return;
  if (p.sender == myId && myId != NODE_ID_UNSET) {
    static uint32_t lastWarn = 0;
    if (millis() - lastWarn > 5000) {
      lastWarn = millis();
      Serial.println(F("!! ATTENZIONE: un altro blocco ha il mio stesso ID"));
    }
    return;
  }

  bool fromLower = p.sender < myId;
  if (p.type == PKT_STATE && fromLower) {
    lastLowerState = millis();
    lastMasterId = p.sender;
  }

  // Appena acceso: adotto il primo stato che sento, qualunque esso sia
  if (!synced) {
    adopt(p);
    synced = true;
    Serial.print(F("sincronizzato da ID "));
    Serial.println(p.sender);
    return;
  }

  if (newer(p.version, state.version)) {
    adopt(p);
    replyAt = 0;
  } else if (p.version == state.version) {
    if (p.type == PKT_REPLY) replyAt = 0;           // qualcun altro ha gia' corretto
    if (fromLower && p.type != PKT_REPLY) softSync(p);
  } else {
    // Chi trasmette ha uno stato vecchio: lo correggo (con ritardo casuale anti-collisione)
    if (!replyAt) replyAt = millis() + random(10, 300);
  }

  // Il master ha recepito il mio comando?
  if (pendingRetries && p.type == PKT_STATE && !newer(pendingVersion, p.version)) {
    pendingRetries = 0;
  }
}

void syncSetup() {
  bootTime = millis();
  lastLowerState = bootTime;
  radioOk = radioInit();
  lastRadioCheck = millis();
  Serial.println(radioOk ? F("Radio ok") : F("Radio NOT ok - lavoro da solo"));
}

void syncLocalChange() {
  state.version++;
  synced = true;
  replyAt = 0;
  if (master) {
    send(PKT_STATE, CMD_COPIES);
    lastHeartbeat = millis();
    pendingRetries = 0;
  } else {
    send(PKT_CMD, CMD_COPIES);
    pendingVersion = state.version;
    pendingRetries = CMD_MAX_RETRIES;
    pendingNext = millis() + CMD_RETRY_MS;
  }
}

void syncLoop() {
  uint32_t now = millis();

  // --- salute del modulo radio: se sparisce lavoro da solo, se ricompare lo riattivo ---
  if (now - lastRadioCheck > RADIO_CHECK_MS) {
    lastRadioCheck = now;
    if (radioOk && !radio.isChipConnected()) {
      radioOk = false;
      Serial.println(F("Radio persa - lavoro da solo"));
    } else if (!radioOk && radioInit()) {
      radioOk = true;
      Serial.println(F("Radio ritrovata"));
    }
  }

  // --- ricezione ---
  if (radioOk) {
    for (uint8_t n = 0; n < 4 && radio.available(); n++) {
      Packet p;
      radio.read(&p, sizeof(p));
      handle(p);
    }
  }

  // --- fine ascolto iniziale ---
  if (!synced && now - bootTime > BOOT_LISTEN_MS) {
    synced = true;
    Serial.println(F("nessuno in onda: parto con lo stato mio"));
  }

  // --- elezione del master ---
  bool shouldMaster = synced && (now - bootTime > BOOT_LISTEN_MS) &&
                      (now - lastLowerState > masterTimeout());
  if (shouldMaster != master) {
    master = shouldMaster;
    if (master) {
      Serial.println(F(">> sono MASTER"));
      lastHeartbeat = now - HEARTBEAT_MS;  // trasmetto subito
      pendingRetries = 0;
    } else {
      Serial.print(F(">> slave di ID "));
      Serial.println(lastMasterId);
    }
  }

  // --- battito del master ---
  if (master && now - lastHeartbeat >= HEARTBEAT_MS) {
    lastHeartbeat = now;
    send(PKT_STATE, 1);
  }

  // --- ritrasmissione comando finche' il master non lo conferma ---
  if (pendingRetries && (int32_t)(now - pendingNext) >= 0) {
    pendingRetries--;
    pendingNext = now + CMD_RETRY_MS;
    send(PKT_CMD, 1);
  }

  // --- correzione di chi ha uno stato vecchio ---
  if (replyAt && (int32_t)(now - replyAt) >= 0) {
    replyAt = 0;
    send(PKT_REPLY, 1);
  }
}

bool syncIsMaster() { return master; }
bool syncRadioOk() { return radioOk; }

void syncPrintInfo() {
  Serial.print(F("ID ")); Serial.print(myId);
  if (myId == NODE_ID_UNSET) Serial.print(F(" (NON IMPOSTATO!)"));
  Serial.print(F(" | ")); Serial.print(master ? F("MASTER") : F("slave"));
  if (!master && lastMasterId != 255) { Serial.print(F(" di ")); Serial.print(lastMasterId); }
  Serial.print(F(" | radio ")); Serial.print(radioOk ? F("ok") : F("NO"));
  Serial.print(F(" | show ")); Serial.print(SHOW_ID);
  Serial.print(F(" | ver ")); Serial.print(state.version);
  Serial.print(F(" | ")); Serial.print(state.enabled ? F("ON") : F("off"));
  if (state.frozen) Serial.print(F(" BLOCCATO"));
  Serial.print(F(" | passo ")); Serial.print(state.seqPos);
  Serial.print(F(" t=")); Serial.println(showElapsed());
}
