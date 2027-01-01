#include <cstdio>
#include <cassert>
#include <algorithm>
#include <cmath>
#include "synth.h"

using namespace Constants;

Voice::Voice(Wavetype wavetype)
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

void Voice::computeSection(float* pOut, uint32_t frameCount, const ADSR_params& envelope_params)
{
    double time_s_ { time_s }, amp = ADSR_controller.getAmplitude();
    const double increment_ { increment };
    const double currentCoef = ADSR_controller.getCurrentCoef();

    for (uint32_t iFrame{}; iFrame < frameCount; ++iFrame)
    {
        float sample = static_cast<float>((amp - 1.0) * trigFunc::fastTriangle(time_s_) * NORMALISING_FACTOR);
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

void Voice::computeFrames(float* pOut, uint32_t frameCount, const ADSR_params& envelope_params)
{   
    uint32_t framesLeftInPhase = ADSR_controller.getFramesLeft();
    uint32_t currentPos = currentNoteOffset;

    while (currentPos < frameCount && !ADSR_controller.isDone())
    {
        if (framesLeftInPhase == 0)
        {
            ADSR_controller.nextPhase(envelope_params);
            framesLeftInPhase = ADSR_controller.getFramesLeft();
            continue;
        }
        // printf("Frames left: %u (voice ID: %u)\n", framesLeftInPhase, voiceID);
        uint32_t framesToCompute = std::min(frameCount-currentPos, framesLeftInPhase);
        computeSection(pOut + currentPos*CHANNEL_COUNT, framesToCompute, envelope_params);

        framesLeftInPhase -= framesToCompute;
        currentPos += framesToCompute;
    }
    // printf("Frames left: %u\n", framesLeftInPhase);
    currentNoteOffset = 0;
    ADSR_controller.setFramesLeft(framesLeftInPhase);
}

void VoiceManager::reinsert(u8 iTarget, u8 iDest)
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

void VoiceManager::getActiveVoices(std::array<u8, MAX_VOICES_>& out_arr) const noexcept
{
    u8 currentActiveVoiceCount = activeVoiceCount;
    for (u8 iVoice{}; iVoice < currentActiveVoiceCount; ++iVoice)
        out_arr[iVoice] = voicePool[iVoice];
}

Synth::Synth(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms, double sustain_, uint16_t release_ms)
    : instructions(127)
{
    uint32_t attackFrames = attack_ms * MS_TO_FRAMES_CONV,
        decayFrames = decay_ms * MS_TO_FRAMES_CONV,
        releaseFrames = release_ms * MS_TO_FRAMES_CONV;
    envelope_params = {
        .attackCoef = exp2(1.0 / attackFrames),
        .decayCoef = pow((1.0+sustain_) / 2.0, 1.0 / decayFrames),
        .releaseCoef = pow(1.0 / (1.0+sustain_), 1.0 / releaseFrames),
        .attackFrames = attackFrames,
        .decayFrames = decayFrames,
        .releaseFrames = releaseFrames
    };
    
    Voice SynthVoice(wavetype);
    std::fill(voices.begin(), voices.end(), SynthVoice);
    /*
    for (uint8_t i{}; i < MAX_VOICES_; ++i) 
        voices[i].voiceID = i;
    */
}

void Synth::showInfo() const noexcept
{
    // voices[0].showInfo();
    /*
    int voicesPlaying = this->activeVoices.size();
    int voicesFree = this->freeVoices.size();
    const char* playing = this->activeVoices.empty() ? "no" : "yes";
 
    printf("Voices currently playing: %d\n", voicesPlaying);
    printf("Voices currently free: %d\n", voicesFree);
    printf("Is playing? %s\n", playing);
    */
}

void Synth::computeFrames(float* pOut, uint32_t frameCount)
{
    voice_manager.freeVoices(voices);
    while (!instructions.empty())
    {
        noteInstruction instruction = *instructions.front();
        instructions.pop();
        
        uint8_t vIndex = voice_manager.findFreeVoice();
        voices[vIndex].setNote(instruction, envelope_params);

        midiState.keystates[instruction.midiNumber].isKeyDown = true;
        midiState.keystates[instruction.midiNumber].velocity = instruction.velocity;
        midiState.lastHeldKey = instruction.midiNumber;
    }
    
    std::array<uint8_t, MAX_VOICES_> activeVoices {};
    voice_manager.getActiveVoices(activeVoices);
    uint8_t activeVoiceCount = voice_manager.getActiveVoiceCount();

    std::fill_n(pOut, frameCount, 0.0f);
    for (uint8_t i{}; i < activeVoiceCount; ++i)
    {
        uint8_t iVoice = activeVoices[i];
        assert(!voices[iVoice].isFree());
        voices[iVoice].computeFrames(pOut, frameCount, envelope_params);
    }
}