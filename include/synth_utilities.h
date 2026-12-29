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

struct midiEvent
{
    uint32_t timeStamp, length;
    uint8_t midiNum, velocity;
};

struct noteInstruction 
{
    uint32_t frameCount; 
    uint16_t sampleOffset; 
    uint8_t midiNumber, velocity;
};

struct keyState
{
    uint8_t velocity;
    bool isKeyDown = false;
};

struct midiState
{
    keyState keystates[128];
    uint8_t lastHeldKey{};
};