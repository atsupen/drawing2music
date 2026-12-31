#pragma once

#include "global_constants.h"

namespace
{
    using namespace Constants;

    double tSine(double n)
    {
        const double n_sq = n*n;
        return ((0.00829333333333 * n_sq - 0.165866666667) * n_sq + 0.9952) * n;
    }
}

inline double fastSine(double n)
{
    double output {1.0};
    if (n > Constants::Pi)
    {
        n -= Constants::Pi;
        output *= -1.0;
    }
    output *= n < Constants::halfPi ? tSine(n) : -tSine(n - Constants::Pi);

    return output;
}

enum Wavetype
{
    WAVETYPE_SINE,
    WAVETYPE_TRIANGLE
};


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