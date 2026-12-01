# jiva_leds - master-slave branch

## First setup (once per block)
1. Upload the firmware (env `nanoatmega328`).
2. Open the Serial Monitor (115200) and type:
   - `id 0` on the director's remote
   - `id 1`...`id 11` on the costumes, `id 12`... on the props (max 99) (each block a DIFFERENT number)
3. `info` shows: ID, master/slave, radio, state version, step.

The ID stays in EEPROM even when the firmware is re-uploaded. Without an ID the block is 255 (lowest priority) and reports it at startup.

WARNING: the radio protocol is new. ALL blocks + the remote must be updated together.

## How it behaves
- Master = lowest ID that is switched on (remote = 0). It broadcasts the state every 500 ms.
- If the master disappears: after 1.5 s + 0.3 s x ID the next one takes over (ID 1 after ~1.8 s).
- At power-on every block listens for 2 s and syncs to the show in progress (the remote too: it doesn't reset anything).
- Button on any block = controls all of them (as before). The last action always wins.
- Fixed 300 LEDs: effects are calculated from LED 0, identical on 250-LED and 300-LED costumes.

## Main parameters
- `platformio.ini`: NUM_LEDS, SHOW_ID, MAX_MILLIAMPS (optional)
- `src/leds.h`: BRIGHTNESS (100)
- `src/show.cpp`: show sequence
- `src/sync.cpp`: radio protocol timings
