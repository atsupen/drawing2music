#pragma once

#include "global_constants.h"

namespace
{
    using namespace Constants;

    constexpr double triangle_const { 2.0 / Pi };

    double tSine(double n)
    {
        const double n_sq = n*n;
        return ((0.00829333333333 * n_sq - 0.165866666667) * n_sq + 0.9952) * n;
    }
}

namespace trigFunc
{
    using namespace Constants;
    inline double fastSine(double n)
    {
        double output { 1.0 };
        if (n > Pi)
        {
            n -= Pi;
            output = -1.0;
        }
        output *= (n < halfPi) ? tSine(n) : -tSine(n - Pi);
    
        return output;
    }
    
    inline double fastTriangle(double n)
    {
        double output { triangle_const };
        if (n > Pi)
        {
            n -= Pi;
            output = -output;
        }
        output *= (n < halfPi) ? n : Pi - n;
    
        return output;
    }
}

struct ADSR_params
{
    double attackCoef, decayCoef, releaseCoef;
    uint32_t attackFrames, decayFrames, releaseFrames;
};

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