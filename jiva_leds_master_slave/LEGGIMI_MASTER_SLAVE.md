# jiva_leds - branch master-slave

## Prima installazione (una volta per blocco)
1. Carica il firmware (env `nanoatmega328`).
2. Apri il Serial Monitor (115200) e scrivi:
   - `id 0` sul telecomando del regista
   - `id 1`...`id 11` sui costumi, `id 12`... sugli attrezzi (max 99) (ogni blocco un numero DIVERSO)
3. `info` mostra: ID, master/slave, radio, versione stato, passo.

L'ID resta in EEPROM anche ricaricando il firmware. Senza ID il blocco vale 255 (priorita' minima) e lo segnala all'avvio.

ATTENZIONE: il protocollo radio e' nuovo. Vanno aggiornati TUTTI i blocchi + il telecomando insieme.

## Come si comporta
- Master = ID piu' basso acceso (telecomando = 0). Trasmette lo stato ogni 500 ms.
- Se il master sparisce: dopo 1,5 s + 0,3 s x ID subentra il successivo (ID 1 dopo ~1,8 s).
- All'accensione ogni blocco ascolta 2 s e si aggancia allo show in corso (anche il telecomando: non resetta niente).
- Pulsante su qualsiasi blocco = comanda tutti (come prima). Vince sempre l'ultima azione fatta.
- 300 LED fissi: effetti calcolati dal LED 0, uguali su costumi da 250 e da 300 LED.

## Parametri principali
- `platformio.ini`: NUM_LEDS, SHOW_ID, MAX_MILLIAMPS (opzionale)
- `src/leds.h`: BRIGHTNESS (100)
- `src/show.cpp`: sequenza dello show
- `src/sync.cpp`: tempi del protocollo radio
