#ifndef SYNTH_UTILITIES_H
#define SYNTH_UTILITIES_H

#include <cmath>
#include "global_constants.h"

inline double MIDInumber_to_Freq(uint8_t note_number)
{
    double freq = 440.0 * exp2(note_number / 12.0 - 5.75);
    return freq;
}

enum Wavetype
{
    WAVETYPE_SINE,
    WAVETYPE_TRIANGLE
};

inline double sine(double n) {return sin(n);}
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
/*
class Small_BQ
{
    using u8 = uint8_t;
    u8 Data[MAX_VOICES_];

    public:
        Small_BQ() 
        {
            for (u8 i{}; i < MAX_VOICES_; ++i) Data[i] = i+1;
        }

        u8* data() {return Data;}

        void reinsert(u8 iTarget, u8 iDest)
        {
            assert(iTarget < MAX_VOICES_ && iDest < MAX_VOICES_);
            u8 targetElement = Data[iTarget];
            u8 diff;
            
            if (iTarget > iDest)
            {
                diff = iTarget - iDest;
                for (u8 i{}; i < diff; ++i)
                {
                    u8 iElement = Data[iTarget-1-i];
                    Data[iTarget-i] = iElement;
                }
            }
            else
            {
                diff = iDest - iTarget;
                for (u8 i{}; i < diff; ++i)
                {
                    u8 iElement = Data[iTarget+1+i];
                    Data[iTarget+i] = iElement;
                }
            }
            Data[iDest] = targetElement;
        }
};
*/
#endif