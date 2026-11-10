#include "adsr_envelope.h"
#include <algorithm>

ADSR_env::ADSR_env(uint16_t attack_ms, uint16_t decay_ms, double sustain, uint16_t release_ms)
: attackSamp(attack_ms * MS_TO_SAMPLES_CONV)
, decaySamp(decay_ms * MS_TO_SAMPLES_CONV)
, releaseSamp(release_ms * MS_TO_SAMPLES_CONV)
, decayCoef((1.0 - sustain) / this->decaySamp)
, sustain(sustain)
{
}

double ADSR_env::envAttack(uint32_t iSample)
{
    double y = std::min(iSample / static_cast<double>(attackSamp), 1.0);
    return y*y*y;
}

double ADSR_env::envDecay(uint32_t iSample)
{
    double y = std::max(1.0 - decayCoef * iSample, sustain);
    return y;
}

double ADSR_env::envRelease(uint32_t iSample)
{
    double y = iSample / static_cast<double>(releaseSamp) - 1.0;
    return std::max(-y*y*y, 0.0);
}

envelopeController::envelopeController(ADSR_env* synthEnvelope, uint32_t& samplesComputed)
    : voiceSamplesComputed(samplesComputed)
    , synthEnvelope(synthEnvelope)
    , envPhase(ATTACK)
{
}

void envelopeController::update(NOTE_ADSR_CASE note_case, uint32_t noteSampleCount)
{
    envPhase = ATTACK;
    switch (note_case)
    {
        case SHORT:
            releaseMultiplier = synthEnvelope->envAttack(noteSampleCount);
            phases = std::queue<int>();
            phases.push(RELEASE);
            break;

        case PARTIAL:
            releaseMultiplier = synthEnvelope->envDecay(noteSampleCount - synthEnvelope->attackSamp);
            phases = std::queue<int>();
            phases.push(DECAY);
            phases.push(RELEASE);
            break;

        case FULL:
            releaseMultiplier = synthEnvelope->sustain;
            phases = std::queue<int>();
            phases.push(DECAY);
            phases.push(HOLD);
            phases.push(RELEASE);
            break;
    }
}

double envelopeController::process() const
{
    double envMultiplier;

    switch (envPhase)
    {
        case ATTACK:
            envMultiplier = synthEnvelope->envAttack(voiceSamplesComputed);
            break;
        
        case DECAY:
            envMultiplier = synthEnvelope->envDecay(voiceSamplesComputed);
            break;
        
        case HOLD:
            envMultiplier = synthEnvelope->sustain;
            break;
        
        case RELEASE:
            envMultiplier = releaseMultiplier * synthEnvelope->envRelease(voiceSamplesComputed);
            break;
    }
    return envMultiplier;
}

void envelopeController::nextPhase()
{
    envPhase = static_cast<envelopePhase>(phases.front());
    phases.pop();
}