#ifndef LEDS_H
#define LEDS_H

#include "Arduino.h"
#include "FastLED.h"

// Luminosita' globale (0-255). I fill restano moderati tramite il loro colore (80,80,80).
#define BRIGHTNESS    100

extern CRGB leds[NUM_LEDS];

void ledsSetup();
void show();

#endif
