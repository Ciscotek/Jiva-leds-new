#include "leds.h"

CRGB leds[NUM_LEDS];

void show() {
#if defined(MAPPING_REVERSE0_30)
  /**
   В костюмах перепутали направление светодиодов, поэтому надо развернуть первые
   30 светодиодов Разворачиваем 30 диодов
  */
  for (int i = 0; i < 15; i++) {
    CRGB tmp = leds[i];
    leds[i] = leds[30 - i - 1];
    leds[30 - i - 1] = tmp;
  }
  /* Отправляем на ленту */
  FastLED.show();
  /* Разворачиваем обратно, чтобы не нарушить логику эффектов */
  for (int i = 0; i < 15; i++) {
    CRGB tmp = leds[i];
    leds[i] = leds[30 - i - 1];
    leds[30 - i - 1] = tmp;
  }

#elif defined(MAPPING_REVERSE0_36)
  /**
   С перчатками 36 диодов
  */
  for (int i = 0; i < 18; i++) {
    CRGB tmp = leds[i];
    leds[i] = leds[36 - i - 1];
    leds[36 - i - 1] = tmp;
  }
  /* Отправляем на ленту */
  FastLED.show();
  /* Разворачиваем обратно, чтобы не нарушить логику эффектов */
  for (int i = 0; i < 18; i++) {
    CRGB tmp = leds[i];
    leds[i] = leds[36 - i - 1];
    leds[36 - i - 1] = tmp;
  }

#else
  /**
   Без разворота
  */
  FastLED.show();
#endif
}

void ledsSetup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS)
      .setCorrection(TypicalSMD5050);
  FastLED.setBrightness(BRIGHTNESS);
#ifdef MAX_MILLIAMPS
  FastLED.setMaxPowerInVoltsAndMilliamps(5, MAX_MILLIAMPS);
#endif
}
