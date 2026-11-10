#include <memory>
#include <cstdio>
#include <thread>

#include "voice.h"

Voice::Voice(Wavetype wavetype, midiState* synthMidiState, ADSR_env* synthADSR_env)
    : voiceEnvelopeController{synthADSR_env, samplesComputed}
{
    this->synthMidiState = synthMidiState;
    this->synthADSR_env = synthADSR_env;
    
    switch (wavetype)
    {
        case WAVETYPE_SINE: 
            trans_function = sine;
            break;
        
        case WAVETYPE_TRIANGLE:
            trans_function = triangle;
            break;
    }
}

float Voice::compute()
{
    if (samplesComputed > targetSamples)
    {
        if (envelopeSampleCounts.empty())
            return 0.0f;
        voiceEnvelopeController.nextPhase();
        samplesComputed = 0;
        targetSamples = envelopeSampleCounts.front();
        envelopeSampleCounts.pop();
    }
    float sample = static_cast<float>(NORMALISING_FACTOR * voiceEnvelopeController.process() * trans_function(time_s));
    time_s += increment;
    ++samplesComputed;
    return sample;
}

void Voice::setNote(unsigned char midiNumber, unsigned char velocity)
{
    this->keystate.velocity = velocity;
    this->increment = increment_const * MIDInumber_to_Freq(midiNumber);
}

void Synth::showInfo() const
{
    int voicesPlaying = this->activeVoices.size();
    int voicesFree = this->freeVoices.size();
    const char* playing = this->activeVoices.empty() ? "no" : "yes";

    printf("Voices currently playing: %d\n", voicesPlaying);
    printf("Voices currently free: %d\n", voicesFree);
    printf("Is playing? %s\n", playing);
}

Synth::Synth(Wavetype wavetype, uint16_t attack_ms, uint16_t decay_ms,
              double sustain, uint16_t release_ms)
        : freeVoices(MAX_VOICES)
        , envelope{attack_ms, decay_ms, sustain, release_ms}
{   
    for (int i{}; i < MAX_VOICES; ++i)
        voices[i] = make_unique<Voice>(wavetype, &midiState, &envelope);
    for (const auto& voice : voices)
        freeVoices.emplace(voice.get());
}

float Synth::compute()
{
    float sample{};
    for (auto& voice : this->activeVoices)
        sample += voice->compute();
    return sample;
}

Voice* Synth::find_free_voice()
{
    Voice* allocated_voice;
    if (freeVoices.front())
    {
        allocated_voice = *freeVoices.front();
        freeVoices.pop();
    } else
    {
        allocated_voice = activeVoices.front();
        activeVoices.pop_front();
    }
    return allocated_voice;
}

void Synth::assignNote(unsigned char midiNumber, unsigned char velocity,
                        uint32_t timeDiff)
{
    uint32_t noteSampleCount = MS_TO_SAMPLES_CONV * timeDiff;

    Voice* target_voice = find_free_voice();
    target_voice->setNote(midiNumber, velocity);
    target_voice->lastNoteSampleCount = noteSampleCount;
    target_voice->envelopeSampleCounts = std::queue<uint32_t>();

    if (noteSampleCount < envelope.attackSamp) 
    {
        target_voice->voiceEnvelopeController.update(SHORT, noteSampleCount);
        target_voice->targetSamples = noteSampleCount;
        target_voice->envelopeSampleCounts.push(envelope.releaseSamp);
    }
    else if (noteSampleCount < envelope.attackSamp + envelope.decaySamp)
    {
        target_voice->voiceEnvelopeController.update(PARTIAL, noteSampleCount);
        target_voice->targetSamples = envelope.attackSamp;
        target_voice->envelopeSampleCounts.push(noteSampleCount - envelope.attackSamp);
        target_voice->envelopeSampleCounts.push(envelope.releaseSamp);
    }    
    else 
    {
        target_voice->voiceEnvelopeController.update(FULL, noteSampleCount);
        target_voice->targetSamples = envelope.attackSamp;
        target_voice->envelopeSampleCounts.push(envelope.decaySamp);
        target_voice->envelopeSampleCounts.push(noteSampleCount - envelope.attackSamp - envelope.decaySamp);
        target_voice->envelopeSampleCounts.push(envelope.releaseSamp);
    }    
    
    this->midiState.keystates[midiNumber].isKeyDown = true;
    this->midiState.keystates[midiNumber].velocity = velocity;
    this->midiState.lastHeldKey = midiNumber;
    
    activeVoices.push_back(target_voice);
}

void Synth::releaseNote(unsigned char midiNumber)
{
    this->midiState.keystates[midiNumber].isKeyDown = false;
}

void synth_read_pcm_frames(Synth* target, void* pOutput, unsigned int frameCount)
{
    float* pOutput_float = (float*)pOutput;
    for (unsigned int frame{}; frame < frameCount; ++frame)
        pOutput_float[frame] = target->compute();
}

/*
target_voice->noteADSRprofile.ADSR_sampleCounts[0] = noteSampleCount;
target_voice->noteADSRprofile.ADSR_sampleCounts[1] = 0;
target_voice->noteADSRprofile.ADSR_sampleCounts[2] = 0;
target_voice->noteADSRprofile.ADSR_sampleCounts[3] = this->envelope.releaseSamp;
*/