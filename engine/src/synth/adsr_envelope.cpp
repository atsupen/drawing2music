#include <string>
#include <iostream>

#include "adsr_envelope.h"
#include "global_constants.h"

using namespace Constants;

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

void envelopeController::nextPhase(const ADSR_params& envelope_params)
{
    using enum NOTE_ADSR_CASE;
    using enum envelopePhase;
    
    envelopePhase next_phase;
    double nextCoef;
    uint32_t framesInNextPhase;

    switch (current_phase)
    {
        case ATTACK:
            if (noteCase != SHORT) 
            {
                next_phase = DECAY;
                nextCoef = envelope_params.decayCoef;
                framesInNextPhase = decayFramesActual;
            }
            else
            {
                next_phase = RELEASE;
                nextCoef = envelope_params.releaseCoef;
                framesInNextPhase = envelope_params.releaseFrames;
            }
            break;
        case DECAY:
            if (noteCase == PARTIAL)
            {
                next_phase = RELEASE;
                nextCoef = envelope_params.releaseCoef;
                framesInNextPhase = envelope_params.releaseFrames;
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
            nextCoef = envelope_params.releaseCoef;
            framesInNextPhase = envelope_params.releaseFrames;
            break;
        case RELEASE:
            next_phase = DONE;
            framesInNextPhase = 0u;
            amplitude = 1.0;
            // printf("note... OVER!! :)\n");
            break;
        case DONE:
            next_phase = ATTACK;
            nextCoef = envelope_params.attackCoef;
            break;
    }      
    current_phase = next_phase;
    currentCoef = nextCoef;
    framesLeftInPhase = framesInNextPhase;
    // std::cout << phase2string(next_phase) << std::endl;
    // std::printf("Current Coef: %f\nSamples in phase: %d\n", nextCoef, framesInNextPhase);
}

void envelopeController::update(const ADSR_params& envelope_params, uint32_t noteFrameCount)
{
    using enum NOTE_ADSR_CASE;
    currentCoef = envelope_params.attackCoef;
    current_phase = envelopePhase::ATTACK;
    amplitude = 1.0;

    NOTE_ADSR_CASE noteCase_;
    uint32_t framesInPhase = envelope_params.attackFrames;
    
    if (noteFrameCount < envelope_params.attackFrames) // Note only lasts for a part of the attack phase
    {
        noteCase_ = SHORT;
        framesInPhase = noteFrameCount;
    }
    else if (noteFrameCount < envelope_params.attackFrames + envelope_params.decayFrames) // Note only lasts for a part of the attack-decay phase
    {
        noteCase_ = PARTIAL;
        decayFramesActual = noteFrameCount - envelope_params.attackFrames;
    }    
    else // Note lasts for the full attack-decay-hold phase, or more
    {
        noteCase_ = FULL;
        decayFramesActual = envelope_params.decayFrames;
        holdFrames = noteFrameCount - envelope_params.attackFrames - envelope_params.decayFrames;
    }
    framesLeftInPhase = framesInPhase;
    noteCase = noteCase_;
    // std::printf("Current coef: %f\n", currentCoef);
    // std::printf("Samples in phase: %d\n", framesInPhase);
}