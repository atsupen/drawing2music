#include "voice.h"

Voice::Voice(Wavetype wavetype, midiState* synthMidiState)
{
    this->synthMidiState = synthMidiState;
    
    switch (wavetype)
    {
        case WAVETYPE_SINE: trans_function = sine;
        case WAVETYPE_TRIANGLE: trans_function = triangle;
    }
}

float Voice::compute()
{
    float sample = (float)trans_function(time_s);
    time_s += increment;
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
    const char* playing = this->isPlaying ? "yes" : "no";

    printf("Voices currently playing: %d\n", voicesPlaying);
    printf("Voices currently free: %d\n", voicesFree);
    printf("Is playing? %s\n", playing);
}

Synth::Synth(Wavetype wavetype) : freeVoices(MAX_VOICES)
{   
    for (int i{}; i < MAX_VOICES; ++i)
        voices[i] = make_unique<Voice>(wavetype, &midiState);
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

void Synth::assignNote(unsigned char midiNumber, unsigned char velocity)
{
    Voice* assigned_voice = find_free_voice();
    assigned_voice->setNote(midiNumber, velocity);
    activeVoices.push_back(assigned_voice);

    this->midiState.keystates[midiNumber].isKeyDown = true;
    this->midiState.keystates[midiNumber].velocity = velocity;
    this->midiState.lastHeldKey = midiNumber;
}

void synth_read_pcm_frames(Synth* target, void* pOutput, unsigned int frameCount)
{
    float* pOutput_float = (float*)pOutput;
    float scaling_factor = 1.0f / target->activeVoices.size();
    
    if (target->isPlaying)
    {
        for (unsigned int frame{}; frame < frameCount; ++frame)
            pOutput_float[frame] = scaling_factor * target->compute();
    } else 
    {
        for (unsigned int frame{}; frame < frameCount; ++frame)
            pOutput_float[frame] = 0.0f;
    }
}