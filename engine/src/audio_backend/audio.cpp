#include "audio.h"
#include <algorithm>

using namespace Constants;

void add_event(uint32_t timeStamp, uint32_t length, uint8_t midiNum, uint8_t velocity)
{
    midiEvents.emplace_back(timeStamp, length, midiNum, velocity);
}

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    // printf("%d\n", playhead_pos);
    const uint32_t blockStart = playhead_pos, blockEnd = playhead_pos + frameCount;
    float* pOutput_float = static_cast<float*>(pOutput);
    Synth* targetSynth = static_cast<Synth*>(pDevice->pUserData);
    // printf("%d\n", static_cast<int>(midiEvents.size()));
    for (const auto& event : midiEvents)
    {
        if (blockStart <= event.timeStamp && blockEnd > event.timeStamp)
        {
            assert(event.timeStamp-blockStart < UINT16_MAX);
            targetSynth->assignNote(event.length, static_cast<uint16_t>(event.timeStamp-blockStart), event.midiNum, event.velocity);
        }
    }

    targetSynth->computeFrames(pOutput_float, frameCount);
    playhead_pos += frameCount;
    static_cast<void>(pInput);
}