#pragma once

#include <miniaudio.h>
#include <vector>
#include <atomic>

#include "global_constants.h"
#include "voice.h"

inline void processImage();

class MidiScheduler
{
    public:
    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
    void add_event(uint32_t timeStamp, uint32_t length, uint8_t midiNum, uint8_t velocity)
    {
        midiEvents.emplace_back(timeStamp, length, midiNum, velocity);
    }
    void add_event(const midiEvent& midi_event)
    {
        midiEvents.push_back(midi_event);
    }
    void init_device(void* user_data);
    void uninit_device() {ma_device_uninit(&device);}
    void togglePlay();
    uint8_t isPlaying() const noexcept
    {
        return deviceIsPlaying.load(std::memory_order_acquire);
    }
    uint32_t getPlayheadPos() const noexcept
    {
        return playhead_pos.load(std::memory_order_acquire);
    }
    inline static std::atomic<uint32_t> playhead_pos = 0;
    inline static std::vector<midiEvent> midiEvents;
    
    private:
    inline static std::atomic<uint8_t> deviceIsPlaying = 0;
    inline static ma_device device;

};