#pragma once

#include <miniaudio.h>
#include <vector>
#include "global_constants.h"
#include "voice.h"

struct midiEvent
{
    uint32_t timeStamp, length;
    uint8_t midiNum, velocity;
};

inline uint32_t playhead_pos = 0;
inline std::vector<midiEvent> midiEvents;

inline void add_event(uint32_t timeStamp, uint32_t length, uint8_t midiNum, uint8_t velocity)
{
    midiEvents.emplace_back(timeStamp, length, midiNum, velocity);
}
void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);