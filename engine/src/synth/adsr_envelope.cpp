#include <string>
#include <iostream>

#include "adsr_envelope.h"
#include "global_constants.h"

using namespace Constants;

envelopeController::envelopeController(
    uint16_t attack_ms, 
    uint16_t decay_ms, 
    double sustain, 
    uint16_t release_ms
)
    : attackCoef { exp2(1.0 / (attack_ms*MS_TO_FRAMES_CONV)) }
    , decayCoef { pow((1.0+sustain) / 2.0, 1.0 / (decay_ms * MS_TO_FRAMES_CONV)) }
    , releaseCoef { exp2(-1.0 / (release_ms*MS_TO_FRAMES_CONV)) }
    , attackFrames(static_cast<uint32_t>(attack_ms * MS_TO_FRAMES_CONV))
    , decayFrames(static_cast<uint32_t>(decay_ms * MS_TO_FRAMES_CONV))
    , releaseFrames(static_cast<uint32_t>(release_ms * MS_TO_FRAMES_CONV))
    {}

envelopeController::envelopeController()
    : attackCoef{}
    , decayCoef{}
    , releaseCoef{}
    , attackFrames{}
    , decayFrames{}
    , releaseFrames{}
    {}

envelopeController::envelopeController(const envelopeController& otherEnv)
    : attackCoef { otherEnv.attackCoef }
    , decayCoef { otherEnv.decayCoef }
    , releaseCoef { otherEnv.releaseCoef }
    , attackFrames(otherEnv.attackFrames)
    , decayFrames(otherEnv.attackFrames)
    , releaseFrames(otherEnv.releaseFrames)
    {}

envelopeController& envelopeController::operator=(const envelopeController& otherEnv)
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
/*
static std::string phase2string(envelopePhase phase)
{
    using enum envelopePhase;
    std::string out_string;
    switch (phase)
    {
    case ATTACK:
    out_string = "ATTACK";
    break;
    case DECAY:
    out_string = "DECAY";
    break;
    case HOLD:
    out_string = "HOLD";
    break;
    case RELEASE:
    out_string = "RELEASE";
    break;
    default:
    out_string = "INACTIVE";
    break;
    }
    return out_string;
}
*/
void envelopeController::nextPhase()
{
    using enum NOTE_ADSR_CASE;
    using enum envelopePhase;
    
    envelopePhase next_phase;
    double nextCoef;
    uint32_t framesInNextPhase;
    // std::cout << "FROM " << phase2string(current_phase) << " TO ";
    switch (current_phase)
    {
        case ATTACK:
            if (noteCase != SHORT) 
            {
                next_phase = DECAY;
                nextCoef = decayCoef;
                framesInNextPhase = decayFramesActual;
            }
            else
            {
                next_phase = RELEASE;
                nextCoef = releaseCoef;
                framesInNextPhase = releaseFrames;
            }
            break;
        case DECAY:
            if (noteCase == PARTIAL)
            {
                next_phase = RELEASE;
                nextCoef = releaseCoef;
                framesInNextPhase = releaseFrames;
            }
            else
            {
                next_phase = HOLD;
                nextCoef = 1.0;
                framesInNextPhase = holdFrames;
            }
            break;
        case HOLD:
            next_phase = RELEASE;
            nextCoef = releaseCoef;
            framesInNextPhase = releaseFrames;
            break;
        case RELEASE:
            next_phase = DONE;
            framesInNextPhase = 0;
            amplitude = 0.0;
            // printf("note... OVER!! :)\n");
            break;
        case DONE:
            next_phase = ATTACK;
            nextCoef = attackCoef;
            break;
    }      
    current_phase = next_phase;
    currentCoef = nextCoef;
    framesLeftInPhase = framesInNextPhase;
    // std::cout << phase2string(next_phase) << std::endl;
    // std::printf("Current Coef: %f\nSamples in phase: %d\n", nextCoef, framesInNextPhase);
}

void envelopeController::update(uint32_t noteFrameCount)
{
    using enum NOTE_ADSR_CASE;
    currentCoef = attackCoef;
    current_phase = envelopePhase::ATTACK;
    amplitude = 1.0;

    NOTE_ADSR_CASE noteCase_;
    uint32_t framesInPhase = attackFrames;
    
    if (noteFrameCount < attackFrames) // Note only lasts for a part of the attack phase
    {
        noteCase_ = SHORT;
        framesInPhase = noteFrameCount;
    }
    else if (noteFrameCount < attackFrames + decayFrames) // Note only lasts for a part of the attack-decay phase
    {
        noteCase_ = PARTIAL;
        // framesInPhase = attackFrames;
        decayFramesActual = noteFrameCount - attackFrames;
    }    
    else // Note lasts for the full attack-decay-hold phase, or more
    {
        noteCase_ = FULL;
        // framesInPhase = attackFrames;
        decayFramesActual = decayFrames;
        holdFrames = noteFrameCount - attackFrames - decayFrames;
    }
    framesLeftInPhase = framesInPhase;
    noteCase = noteCase_;
    // std::printf("Current coef: %f\n", currentCoef);
    // std::printf("Samples in phase: %d\n", framesInPhase);
}