#include <cstdio>
#include <cassert>
#include <algorithm>
#include "voice.h"

using namespace Constants;

Voice::Voice(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms,
              double sustain_, uint16_t release_ms)
    : ADSR_controller(attack_ms, decay_ms, sustain_, release_ms)
    // , oscillator{}
{
    /*
    switch (wavetype)
    {
        case WAVETYPE_SINE:
            oscillator = oscSine{};
            break;
        case WAVETYPE_TRIANGLE:
            
            break;
    }
    */
}

Voice::Voice()
    : ADSR_controller{}
    // , oscillator{}
{
}

Voice& Voice::operator=(const Voice& otherVoice)
{
    if (this == &otherVoice) return *this;
    // oscillator = otherVoice.oscillator;
    ADSR_controller = otherVoice.ADSR_controller;
    return *this;
}

void Voice::computeSection(float* pOut, uint32_t frameCount)
{
    double time_s_ { time_s }, amp = ADSR_controller.getAmplitude();
    const double increment_ { increment };
    const double currentCoef = ADSR_controller.getCurrentCoef();

    for (uint32_t iFrame{}; iFrame < frameCount; ++iFrame)
    {
        double amp_adj = amp - 1.0;
        float sample = static_cast<float>(amp_adj * sin(time_s_) * NORMALISING_FACTOR);
        time_s_ += increment_;
        amp *= currentCoef;
        // amp = std::clamp(amp, 1.0, 2.0);

        if (time_s_ > twoPi) time_s_ -= twoPi;
        
        for (uint8_t iChannel{}; iChannel < CHANNEL_COUNT; ++iChannel)
            pOut[iFrame * CHANNEL_COUNT + iChannel] += sample;
    }
    // printf("Current amp: %f, Current Coef: %f\n", amp, currentCoef);
    time_s = time_s_;
    ADSR_controller.setAmplitude(amp);
}

void Voice::computeFrames(float* pOut, uint32_t frameCount)
{
    uint32_t framesLeftInPhase = ADSR_controller.getFramesLeft();
    uint32_t framesComputedTotal { 0 };

    while (framesComputedTotal < frameCount && !ADSR_controller.isDone())
    {
        if (framesLeftInPhase == 0)
        {
            ADSR_controller.nextPhase();
            framesLeftInPhase = ADSR_controller.getFramesLeft();
            continue;
        }
        // printf("Frames left: %u (voice ID: %u)\n", framesLeftInPhase, voiceID);
        uint32_t framesToCompute = std::min(frameCount-framesComputedTotal, framesLeftInPhase);
        computeSection(pOut + framesComputedTotal, framesToCompute);

        framesLeftInPhase -= framesToCompute;
        framesComputedTotal += framesToCompute;
    }
    // printf("Frames left: %u\n", framesLeftInPhase);
    ADSR_controller.updateFramesLeft(framesLeftInPhase);
}

void Voice::setNote(uint8_t midiNumber, uint8_t velocity) noexcept
{
    this->keystate.velocity = velocity;
    this->increment = increment_const * MIDI_NOTE[midiNumber];
}

void VoiceManager::reinsert(const u8 iTarget, const u8 iDest)
{
    assert(iTarget < MAX_VOICES_ && iDest < MAX_VOICES_);
    assert(iTarget != iDest);

    u8 targetElement = voicePool[iTarget];
    u8 diff;
    if (iTarget > iDest)
    {
        diff = iTarget - iDest;
        for (u8 i{}; i < diff; ++i)
        {
            u8 iElement = voicePool[iTarget-1-i];
            voicePool[iTarget-i] = iElement;
        }
    }
    else
    {
        diff = iDest - iTarget;
        for (u8 i{}; i < diff; ++i)
        {
            u8 iElement = voicePool[iTarget+1+i];
            voicePool[iTarget+i] = iElement;
        }
    }
    voicePool[iDest] = targetElement;
}

VoiceManager::VoiceManager()
{
    for (u8 i{}; i < MAX_VOICES_; ++i) voicePool[i] = i;
}

void VoiceManager::printVoicePool() const
{
    std::printf("[ ");
    for (u8 i{}; i < MAX_VOICES_; ++i)
        std::printf("%u ", voicePool[i]);
    std::printf("]\n");
}

void VoiceManager::freeVoices(const std::array<Voice, Constants::MAX_VOICES>& voices)
{
    u8 voicesFreed { };
    u8 voicePoolCopy[MAX_VOICES_] {};
    
    for (u8 i{}; i < MAX_VOICES_; ++i)
        voicePoolCopy[i] = voicePool[i];
    for (u8 i{}; i < activeVoiceCount; ++i)
    {
        u8 iVoice = voicePoolCopy[i];
        if (voices[iVoice].isFree())
        {
            reinsert(i - voicesFreed, MAX_VOICES_ - 1);
            voicesFreed += 1;
        }
    }
    // if (voicesFreed != 0) printVoicePool();
    activeVoiceCount -= voicesFreed;
}

uint8_t VoiceManager::findFreeVoice()
{
    if (activeVoiceCount != MAX_VOICES_)
    {
        reinsert(MAX_VOICES_-1, activeVoiceCount);
        u8 assigned_voice_idx = voicePool[activeVoiceCount];
        activeVoiceCount += 1;
        return assigned_voice_idx;
    }
    else
    {
        reinsert(activeVoiceCount-1, 0);
        u8 assigned_voice_idx = voicePool[0];
        return assigned_voice_idx;
    }
}

uint8_t VoiceManager::getActiveVoiceCount() const noexcept
{
    return activeVoiceCount;
}

void VoiceManager::getActiveVoices(std::array<u8, MAX_VOICES_>& out_arr) const noexcept
{
    u8 currentActiveVoiceCount = activeVoiceCount;
    for (u8 iVoice{}; iVoice < currentActiveVoiceCount; ++iVoice)
        out_arr[iVoice] = voicePool[iVoice];
}

Synth::Synth(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms, double sustain_, uint16_t release_ms)
    : instructions(127)
{
    Voice SynthVoice(wavetype, attack_ms, decay_ms, sustain_, release_ms);
    std::fill(voices.begin(), voices.end(), SynthVoice);
    for (uint8_t i{}; i < MAX_VOICES_; ++i) 
        voices[i].voiceID = i;
}

void Synth::showInfo() const
{
    voices[0].showInfo();
    /*
    int voicesPlaying = this->activeVoices.size();
    int voicesFree = this->freeVoices.size();
    const char* playing = this->activeVoices.empty() ? "no" : "yes";
 
    printf("Voices currently playing: %d\n", voicesPlaying);
    printf("Voices currently free: %d\n", voicesFree);
    printf("Is playing? %s\n", playing);
    */
}

void Synth::assignNote(uint8_t midiNumber, uint8_t velocity, uint32_t noteLength_ms)
{
    uint32_t noteFrameCount = MS_TO_FRAMES_CONV * noteLength_ms;
    noteInstruction instruction;
    instruction.midiNumber = midiNumber;
    instruction.velocity = velocity;
    instruction.frameCount = noteFrameCount;

    this->instructions.emplace(instruction);
}

void Synth::releaseNote(unsigned char midiNumber)
{
    this->midiState.keystates[midiNumber].isKeyDown = false;
}

void Synth::computeFrames(float* pOut, uint32_t frameCount)
{
    voice_manager.freeVoices(voices);
    
    while (!instructions.empty())
    {
        noteInstruction instruction = *instructions.front();
        instructions.pop();
        uint8_t midiNumber = instruction.midiNumber;
        uint8_t velocity = instruction.velocity;
        uint32_t noteFrameCount = instruction.frameCount;
        
        uint8_t vIndex = voice_manager.findFreeVoice();
        voices[vIndex].setNote(midiNumber, velocity);
        voices[vIndex].updateEnvelopeControllerState(noteFrameCount);

        midiState.keystates[midiNumber].isKeyDown = true;
        midiState.keystates[midiNumber].velocity = velocity;
        midiState.lastHeldKey = midiNumber;
        // std::printf("Active voice count: %d\n", voice_manager.getActiveVoiceCount());
        // voice_manager.printVoicePool();
    }
    
    std::array<uint8_t, MAX_VOICES_> activeVoices {};
    voice_manager.getActiveVoices(activeVoices);
    uint8_t activeVoiceCount = voice_manager.getActiveVoiceCount();

    std::fill_n(pOut, frameCount, 0.0f);
    for (uint8_t i{}; i < activeVoiceCount; ++i)
    {
        uint8_t iVoice = activeVoices[i];
        assert(!voices[iVoice].isFree());
        voices[iVoice].computeFrames(pOut, frameCount);
    }
}
void synth_read_pcm_frames(Synth* target, float* pOutput, unsigned int frameCount)
{
    target->computeFrames(pOutput, frameCount);
}

/*
target_voice->noteADSRprofile.ADSR_sampleCounts[0] = noteFrameCount;
target_voice->noteADSRprofile.ADSR_sampleCounts[1] = 0;
target_voice->noteADSRprofile.ADSR_sampleCounts[2] = 0;
target_voice->noteADSRprofile.ADSR_sampleCounts[3] = this->envelope.releaseSamp;
*/