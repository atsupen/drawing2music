#ifndef ADSR_ENVELOPE_H
#define ADSR_ENVELOPE_H

#include <cstdint>
#include <array>
#include <queue>

#include "constants.h"

using namespace Constants;
using std::array;

enum NOTE_ADSR_CASE
{
    SHORT,
    PARTIAL,
    FULL
};

enum envelopePhase
{
    ATTACK,
    DECAY,
    HOLD,
    RELEASE
};

struct ADSR_env
{
    const uint32_t attackSamp, decaySamp, releaseSamp;
    const double decayCoef, sustain;
    
    void matchEvelopePhase(uint64_t samplesComputed);
    void updateAmplitude(uint64_t samplesComputed, double* target);
    
    double envAttack(uint32_t iSample);
    double envDecay(uint32_t iSample);
    double envRelease(uint32_t iSample);
    void nextPhase();
    
    ADSR_env(uint16_t attack_ms, uint16_t decay_ms, double sustain, uint16_t release_ms);
};

struct noteADSRprofile
{
    ADSR_env* synthEnvelope;
    uint32_t targetSamples;
    array<uint32_t, 4> ADSR_sampleCounts;
    char envelopePhases;
};

struct envelopeController
{
    double releaseMultiplier { 1.0 };
    ADSR_env* synthEnvelope;
    uint32_t& voiceSamplesComputed;
    std::queue<int> phases;
    envelopePhase envPhase;
    
    envelopeController(ADSR_env* synthEnvelope, uint32_t& samplesComputed);
    void update(NOTE_ADSR_CASE note_case, uint32_t noteSampleCount);
    double process() const;
    void nextPhase();
};

#endif