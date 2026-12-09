#pragma once

#include <cmath>
#include "global_constants.h"

enum Wavetype
{
    WAVETYPE_SINE,
    WAVETYPE_TRIANGLE
};

inline double triangle(double n) {return 2.0 * asin(sin(n)) / Constants::Pi;}

enum class NOTE_ADSR_CASE
{
    SHORT,
    PARTIAL,
    FULL
};

enum class envelopePhase
{
    ATTACK,
    DECAY,
    HOLD,
    RELEASE,
    DONE,
    FREE
};

struct noteInfo
{
    uint32_t noteSampleCount;
    NOTE_ADSR_CASE ADSR_case;
};

struct keyState
{
    bool isKeyDown = false;
    uint8_t velocity;
};

struct midiState
{
    keyState keystates[128];
    uint8_t lastHeldKey{};
};