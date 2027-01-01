#pragma once

#include <array>
#include <cstdint>

// #include "oscillator.h"
#include "synth_utilities.h"
#include "global_constants.h"
#include "adsr_envelope.h"
#include "SPSCQueue.h"

static constexpr double increment_const = 2.0 * Constants::Pi / Constants::SAMPLE_RATE;
static constexpr uint8_t MAX_VOICES_ { Constants::MAX_VOICES };

class Voice
{
    public:
    Voice(Wavetype wavetype);
    Voice();
    Voice& operator=(const Voice& otherVoice);
    void computeFrames(float* pOut, uint32_t frameCount, const ADSR_params& envelope_params);
    void setNote(const noteInstruction& note, const ADSR_params& envelope_params) noexcept
    {
        this->keystate.velocity = note.velocity;
        this->increment = increment_const * Constants::MIDI_NOTE[note.midiNumber];
        this->currentNoteOffset = note.sampleOffset;
        this->ADSR_controller.update(envelope_params, note.frameCount);
        time_s = 0.0;
    }
    bool isFree() const noexcept {return ADSR_controller.isDone();}
    void resetState() {ADSR_controller.resetState();}
    
    private:
    // Oscillator oscillator;
    envelopeController ADSR_controller;
    // midiState* synthMidiState;
    double increment{}, time_s{};
    uint16_t currentNoteOffset{};
    keyState keystate;
    
    void computeSection(float* pOut, uint32_t frameCount, const ADSR_params& envelope_params);
    /*
    public:
    uint8_t voiceID;
    */
};

class VoiceManager
{
    using u8 = uint8_t;

    public:
    VoiceManager()
    {
        for (u8 i{}; i < MAX_VOICES_; ++i) voicePool[i] = i;
    }
    void printVoicePool() const
    {
        std::printf("[ ");
        for (u8 i{}; i < MAX_VOICES_; ++i)
            std::printf("%u ", voicePool[i]);
        std::printf("]\n");
    }
    void freeVoices(const std::array<Voice, Constants::MAX_VOICES>& voices);
    u8 findFreeVoice();
    u8 getActiveVoiceCount() const noexcept {return activeVoiceCount;}
    void getActiveVoices(std::array<u8, MAX_VOICES_>& out_arr) const noexcept;
    void resetState()
    {
        activeVoiceCount = 0u;
        for (u8 i{}; i < MAX_VOICES_; ++i) voicePool[i] = i;
    }
    
    private:
    u8 voicePool[MAX_VOICES_] {};
    u8 activeVoiceCount { 0u };
    
    void reinsert(u8 iTarget, u8 iDest);
};
    
class Synth
{
    public:
    void showInfo() const noexcept;
    Synth(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms, double sustain_, uint16_t release_ms);
    void computeFrames(float* pOut, uint32_t frameCount);
    void assignNote(uint32_t frameCount, uint16_t sampleOffset, uint8_t midiNumber, uint8_t velocity)
    {
        this->instructions.emplace(frameCount, sampleOffset, midiNumber, velocity);
    }
    void releaseNote(uint8_t midiNumber)
    {
        this->midiState.keystates[midiNumber].isKeyDown = false;
    }
    void resetState() noexcept
    {
        for (Voice& voice : voices) voice.resetState();
        while (!instructions.empty()) instructions.pop();
        voice_manager.resetState();
    }
    private:
    std::array<Voice, Constants::MAX_VOICES> voices;
    rigtorp::SPSCQueue<noteInstruction> instructions;
    midiState midiState;
    VoiceManager voice_manager;
    ADSR_params envelope_params;
};