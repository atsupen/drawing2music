#pragma once

#include <array>
#include <cstdint>
#include <atomic>

// #include "oscillator.h"
#include "synth_utilities.h"
#include "global_constants.h"
#include "adsr_envelope.h"
#include "SPSCQueue.h"

static constexpr double increment_const = 2.0 * Constants::Pi / Constants::SAMPLE_RATE;
static constexpr float conversionConst = Constants::TUNING_FREQ / 53.8173705762; // used to convert distance from tuning-note to frequency
static constexpr uint8_t MAX_VOICES_ { Constants::MAX_VOICES };

struct noteInstruction {uint8_t midiNumber; uint8_t velocity; uint32_t frameCount;};

class Voice
{
    // Oscillator oscillator;
    envelopeController ADSR_controller;
    // midiState* synthMidiState;
    double increment{}, time_s{};
    keyState keystate;
    
    public:
        uint8_t voiceID;
        Voice(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms,
              double sustain_, uint16_t release_ms);
        Voice();
        Voice& operator=(const Voice& otherVoice);
        void computeSection(float* pOut, uint32_t frameCount);
        void computeFrames(float* pOut, uint32_t frameCount);
        void setNote(unsigned char midiNumber, unsigned char velocity);
        void updateEnvelopeControllerState(uint32_t noteFrameCount)
        {
            this->ADSR_controller.update(noteFrameCount);
        }
        bool isFree() const {return ADSR_controller.isDone();}
        void showInfo() const {ADSR_controller.showInfo();}
};

class VoiceManager
{
    using u8 = uint8_t;
    u8 voicePool[MAX_VOICES_] {};
    u8 activeVoiceCount { 0 };

    void reinsert(const u8 iTarget, const u8 iDest);

    public:
        VoiceManager();
        void printVoicePool() const;
        void freeVoices(const std::array<Voice, Constants::MAX_VOICES>& voices);
        u8 findFreeVoice();
        u8 getActiveVoiceCount() const;
        void getActiveVoices(std::array<u8, MAX_VOICES_>& out_arr) const;
};
    
class Synth
{
    rigtorp::SPSCQueue<noteInstruction> instructions;
    std::array<Voice, Constants::MAX_VOICES> voices;
    VoiceManager voice_manager;

    public:
        midiState midiState;
        void showInfo() const;
        Synth(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms, double sustain_, uint16_t release_ms);
        void computeFrames(float* pOut, uint32_t frameCount);
        void assignNote(unsigned char midiNumber, unsigned char velocity, uint32_t noteLength_ms);
        void releaseNote(unsigned char midiNumber);
};

void synth_read_pcm_frames(Synth* target, float* pOutput, unsigned int frameCount);