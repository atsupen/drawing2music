#ifndef VOICE_H
#define VOICE_H

#include <array>
#include <cstdint>
#include <deque>
#include <cmath>
#include <atomic>
#include <chrono>
#include <functional>

#include "constants.h"
#include "adsr_envelope.h"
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

struct noteInfo
{
    uint32_t noteSampleCount;
    
};

struct keyState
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
    ADSR_env* synthADSR_env;
    double increment, time_s{};
    std::atomic<double> amplitude {};
    double (*trans_function)(double);
    
    public:
        std::queue<uint32_t> envelopeSampleCounts;
        uint32_t samplesComputed{};
        envelopeController voiceEnvelopeController;
        uint32_t lastNoteSampleCount{};
        uint32_t targetSamples{};
        Voice(Wavetype wavetype, midiState* synthMidiState, ADSR_env* synthADSR_env);
        float compute();
        void setNote(unsigned char midiNumber, unsigned char velocity);
};

class Synth
{
    std::array<unique_ptr<Voice>, MAX_VOICES> voices;
    SPSCQueue<Voice*> freeVoices;
    
    public:
        ADSR_env envelope;
        midiState midiState;
        std::deque<Voice*> activeVoices;
        void showInfo() const;
        Synth(Wavetype wavetype, uint16_t attack_ms=60, uint16_t decay_ms=1000,
              double sustain=0.6f, uint16_t release_ms=250);
        float compute();
        Voice* find_free_voice();
        void assignNote(unsigned char midiNumber, unsigned char velocity, uint32_t timeDiff);
        void releaseNote(unsigned char midiNumber);
};

void synth_read_pcm_frames(Synth* target, void* pOutput, unsigned int frameCount);

#endif