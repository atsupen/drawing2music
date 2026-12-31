#pragma once

#include <cstdint>
#include "synth_utilities.h"

class envelopeController
{
    public:
    envelopeController(uint16_t attack_ms, uint16_t decay_ms, double sustain, uint16_t release_ms);
    envelopeController();
    envelopeController(const envelopeController& otherEnv);
    envelopeController& operator=(const envelopeController& otherEnv);
    void showInfo() const
    {
        printf("attackCoef: %f\ndecayCoef: %f\nreleaseCoef: %f\n",
               attackCoef, decayCoef, releaseCoef);
    }
    void nextPhase();
    void update(uint32_t noteFrameCount);
    double getAmplitude() const noexcept {return amplitude;}
    void setAmplitude(double amp) noexcept {amplitude = amp;}
    uint32_t getFramesLeft() const noexcept {return framesLeftInPhase;}
    void setFramesLeft(uint32_t frameCount) noexcept {framesLeftInPhase=frameCount;}
    double getCurrentCoef() const {return currentCoef;}
    bool isDone() const {return current_phase == envelopePhase::DONE;}
    void resetState()
    {
        current_phase = envelopePhase::FREE;
        framesLeftInPhase = 0u;
    }

    private:
    double amplitude{ 1.0 }, currentCoef, attackCoef, decayCoef, releaseCoef;
    uint32_t attackFrames, decayFrames, releaseFrames;
    uint32_t decayFramesActual { decayFrames }, holdFrames {};
    uint32_t framesInPhase{}, framesLeftInPhase{};
    NOTE_ADSR_CASE noteCase;
    envelopePhase current_phase = envelopePhase::FREE;
};