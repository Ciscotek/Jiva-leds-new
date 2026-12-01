#include "show.h"
#include "leds.h"
#include "modes/modes.h"

#define MODE_OFF 0
#define MODE_SPARKS 1
#define MODE_SPARKS_COLOR 2
#define MODE_SPARKS_COLOR_ALL 3
#define MODE_FILL 4
#define MODE_RAINBOW 5
#define MODE_ANTS 6
#define MODE_ANTS_COLOR 7
#define MODE_WAVE 8
#define MODE_MICRO_WAVE 9

struct Step {
  uint8_t effect;
  uint32_t duration;  // ms (0 = usa count)
  uint8_t count;      // numero di cicli di fill
  CRGB color;
};

static const Step sequence[] = {
    {MODE_SPARKS, 7000, 0, CRGB::White},
    {MODE_FILL, 0, 2, CRGB(80, 80, 80)},
    {MODE_MICRO_WAVE, 7000, 0, CRGB::White},
    {MODE_SPARKS, 7000, 0, CRGB::White},
    {MODE_WAVE, 7000, 0, CRGB::White},
    {MODE_RAINBOW, 15000, 0, 0},
    {MODE_SPARKS_COLOR, 15000, 0, 0},
    {MODE_FILL, 0, 1, CRGB(80, 80, 80)},
    {MODE_ANTS_COLOR, 10000, 0, 0},
    {MODE_WAVE, 7000, 0, CRGB(255, 0, 80)},
    {MODE_ANTS_COLOR, 10000, 0, 0},
    {MODE_FILL, 0, 1, CRGB::Red},
    {MODE_FILL, 0, 1, CRGB(80, 80, 80)},
    {MODE_SPARKS_COLOR_ALL, 10000, 0, 0},
    {MODE_MICRO_WAVE, 7000, 0, CRGB(0, 255, 80)},
};

#define SEQ_LEN (sizeof(sequence) / sizeof(sequence[0]))

ShowState state = {false, false, 0, 0, 0};
static bool justSwitched = true;

uint8_t seqLength() { return SEQ_LEN; }

uint32_t stepDuration(uint8_t pos) {
  if (pos >= SEQ_LEN) pos = 0;
  if (sequence[pos].duration) return sequence[pos].duration;
  return (uint32_t)sequence[pos].count * fillCycleMs();
}

uint32_t showElapsed() { return millis() - state.stepStart; }

static void enterStep(uint8_t pos) {
  if (pos >= SEQ_LEN) pos = 0;
  state.seqPos = pos;
  palette[0] = sequence[pos].color;
  justSwitched = true;
  Serial.print(F("step "));
  Serial.println(pos);
}

void showSetup() { enterStep(0); }

void showGoto(uint8_t pos) {
  enterStep(pos);
  state.stepStart = millis();
}

void showNext() { showGoto(state.seqPos + 1); }

void showApply(bool enabled, bool frozen, uint8_t pos, uint32_t elapsed) {
  if (pos >= SEQ_LEN) pos = 0;
  if (pos != state.seqPos || (enabled && !state.enabled)) enterStep(pos);
  state.enabled = enabled;
  state.frozen = frozen;
  state.stepStart = millis() - elapsed;
}

void showLoop() {
  if (state.enabled && !state.frozen) {
    uint32_t d = stepDuration(state.seqPos);
    uint32_t e = showElapsed();
    if (e >= d) {
      uint32_t over = e - d;           // ritardo accumulato: lo porto nel passo successivo
      if (over > 1000) over = 0;       // (se enorme, riparto pulito)
      enterStep(state.seqPos + 1);
      state.stepStart = millis() - over;
    }
  }

  if (!state.enabled) {
    modeOff();
    justSwitched = false;
    return;
  }

  uint32_t t = showElapsed();
  switch (sequence[state.seqPos].effect) {
    case MODE_SPARKS:           modeSparks(justSwitched, t); break;
    case MODE_SPARKS_COLOR:     modeSparksColor(justSwitched, t); break;
    case MODE_SPARKS_COLOR_ALL: modeSparksColorAll(justSwitched, t); break;
    case MODE_FILL:             modeFill(justSwitched, t); break;
    case MODE_RAINBOW:          modeRainbow(justSwitched, t); break;
    case MODE_ANTS:             modeAnts(justSwitched, t); break;
    case MODE_ANTS_COLOR:       modeAntsColor(justSwitched, t); break;
    case MODE_WAVE:             modeWave(justSwitched, t); break;
    case MODE_MICRO_WAVE:       modeMicroWave(justSwitched, t); break;
  }
  justSwitched = false;
}
