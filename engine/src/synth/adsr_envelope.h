#pragma once

#include <cstdint>
#include "synth_utilities.h"

class envelopeController
{
    public:
    envelopeController(uint16_t attack_ms, uint16_t decay_ms, double sustain, uint16_t release_ms);
    envelopeController()
        : attackCoef{}
        , decayCoef{}
        , releaseCoef{}
        , attackFrames{}
        , decayFrames{}
        , releaseFrames{}
        {}
    envelopeController(const envelopeController& otherEnv)
        : attackCoef { otherEnv.attackCoef }
        , decayCoef { otherEnv.decayCoef }
        , releaseCoef { otherEnv.releaseCoef }
        , attackFrames(otherEnv.attackFrames)
        , decayFrames(otherEnv.attackFrames)
        , releaseFrames(otherEnv.releaseFrames)
    {
    }
    envelopeController& operator=(const envelopeController& otherEnv)
    {
        if (this == &otherEnv) return *this;
        attackCoef    = otherEnv.attackCoef;
        decayCoef     = otherEnv.decayCoef;
        releaseCoef   = otherEnv.releaseCoef;
        attackFrames  = otherEnv.attackFrames;
        decayFrames   = otherEnv.decayFrames;
        releaseFrames = otherEnv.releaseFrames;
        current_phase = envelopePhase::FREE;

        return *this;
    }
    void showInfo() const
    {
        printf("attackCoef: %f\ndecayCoef: %f\nreleaseCoef: %f\n",
               attackCoef, decayCoef, releaseCoef);
    }
    void nextPhase();
    void update(uint32_t noteFrameCount);
    void setFramesLeft(uint32_t frameCount) noexcept {framesLeftInPhase=frameCount;}
    double getAmplitude() const noexcept {return amplitude;}
    void setAmplitude(double amp) noexcept {amplitude = amp;}
    uint32_t getFramesLeft() const noexcept {return framesLeftInPhase;}
    double getCurrentCoef() const {return currentCoef;}
    bool isDone() const {return current_phase == envelopePhase::DONE;}
    bool isRunning() const 
    {
        bool isRunning_ = !(current_phase == envelopePhase::DONE) || !(current_phase == envelopePhase::FREE);
        return isRunning_;
    }
    
    private:
    double amplitude{ 1.0 }, currentCoef, attackCoef, decayCoef, releaseCoef;
    uint32_t attackFrames, decayFrames, releaseFrames;
    uint32_t decayFramesActual { decayFrames }, holdFrames {};
    uint32_t framesInPhase{}, framesLeftInPhase{};
    NOTE_ADSR_CASE noteCase;
    envelopePhase current_phase = envelopePhase::FREE;
};