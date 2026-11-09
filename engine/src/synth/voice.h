#ifndef VOICE_H
#define VOICE_H

#include <array>
#include <deque>
#include <memory>
#include <cmath>
#include <cstdio>

#include "constants.h"
#include "SPSCQueue.h"

using namespace Constants;
using std::make_unique;
using std::unique_ptr;
using rigtorp::SPSCQueue;

static const double increment_const = 2.0 * Pi / SAMPLE_RATE;
static const float conversionConst = TUNING_FREQ / 53.8173705762; // used to convert distance from tuning-note to frequency

static double MIDInumber_to_Freq(unsigned char note_number)
{
    double freq = 440.0 * exp2l(note_number / 12.0 - 5.75);
    return freq;
}

enum Wavetype
{
    WAVETYPE_SINE,
    WAVETYPE_TRIANGLE
};

static double sine(double n) {return sin(n);}
static double triangle(double n) {return 2.0 * asin(sin(n)) / Pi;}

struct alignas(4) keyState
{
    bool isKeyDown = false;
    unsigned char velocity;
};

struct midiState
{
    keyState keystates[128];
    unsigned char lastHeldKey{};
};

class Voice
{
    keyState keystate;
    midiState* synthMidiState;
    double increment, time_s{};
    double (*trans_function)(double); // ouuuu shi
    
    public:
        Voice(Wavetype wavetype, midiState* synthMidiState);
        float compute();
        void setNote(unsigned char midiNumber, unsigned char velocity);
};

class Synth
{
    std::array<unique_ptr<Voice>, MAX_VOICES> voices;
    SPSCQueue<Voice*> freeVoices;
    midiState midiState;
    
    public:
        std::deque<Voice*> activeVoices;
        void showInfo() const;
        bool isPlaying = activeVoices.empty();    
        Synth(Wavetype wavetype);
        float compute();
        Voice* find_free_voice();
        void assignNote(unsigned char midiNumber, unsigned char velocity);
};

void synth_read_pcm_frames(Synth* target, void* pOutput, unsigned int frameCount);

#endif