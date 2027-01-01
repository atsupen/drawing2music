#pragma once

#include <cstdint>
#include "synth_utilities.h"

class envelopeController
{
    public:
    void nextPhase(const ADSR_params& envelope_params);
    void update(const ADSR_params& envelope_params, uint32_t noteFrameCount);
    double getAmplitude() const noexcept {return amplitude;}
    void setAmplitude(double amp) noexcept {amplitude = amp;}
    uint32_t getFramesLeft() const noexcept {return framesLeftInPhase;}
    void setFramesLeft(uint32_t frameCount) noexcept {framesLeftInPhase = frameCount;}
    double getCurrentCoef() const noexcept {return currentCoef;}
    bool isDone() const {return current_phase == envelopePhase::DONE;}
    void resetState()
    {
        current_phase = envelopePhase::FREE;
        framesLeftInPhase = 0u;
    }

    private:
    double amplitude { 1.0 }, currentCoef;
    uint32_t decayFramesActual, holdFrames, framesLeftInPhase {};
    NOTE_ADSR_CASE noteCase;
    envelopePhase current_phase { envelopePhase::FREE };
};