#include "audio.h"
#include "global_constants.h"

#include <algorithm>

using namespace std;
using namespace Constants;

void processImage()
{
    using CanvasData::binaryImage;

    vector<midiEvent> midiEventBuffer;
    midiEventBuffer.reserve(static_cast<size_t>(SCALED_HEIGHT / 2u + 2));
    for (uint8_t iCol{}; iCol < SCALED_WIDTH; ++iCol)
    {
        uint8_t chunkStart, previousSpace = binaryImage[iCol * SCALED_WIDTH];
        if (previousSpace) chunkStart = 0;

        for (uint8_t iRow{1}; iRow < SCALED_HEIGHT; ++iRow)
        {
            uint8_t iSpace = binaryImage[iCol * SCALED_WIDTH + iRow];
            if (iSpace < previousSpace)
            {
                uint8_t midiNum = static_cast<uint8_t>((iRow + chunkStart) / 2u);
                for (auto it = midiEventBuffer.begin(); it != midiEventBuffer.end();)
                {
                    midiEvent midi_event = *it;
                    if (midi_event.midiNum == midiNum)
                    {
                        midi_event.length += TIME_UNIT;
                        ++it;
                    }
                    else
                    {
                        MidiScheduler::midiEvents.push_back(midi_event);
                        it = midiEventBuffer.erase(it);
                    }
                }
            }
            if (iSpace > previousSpace) chunkStart = iRow;
            previousSpace = iSpace;
        }
    }
    for (const auto& event : midiEventBuffer)
        MidiScheduler::midiEvents.push_back(event);
}

void MidiScheduler::init_device(void* user_data)
{
    ma_device_config device_config  = ma_device_config_init(ma_device_type_playback);
    device_config.playback.format   = ma_format_f32;
    device_config.playback.channels = CHANNEL_COUNT;
    device_config.sampleRate        = SAMPLE_RATE;
    device_config.dataCallback      = data_callback;
    device_config.pUserData         = user_data;

    if (ma_device_init(NULL, &device_config, &device) != MA_SUCCESS) 
    {
        printf("FAILED TO INITIALISE DEVICE!!!!!!");
        exit(-1);
    }
}

void MidiScheduler::togglePlay()
{
    if (deviceIsPlaying.load(std::memory_order_acquire))
    {
        ma_device_stop(&device);
        playhead_pos &= 0u;
        static_cast<Synth*>(device.pUserData)->resetState();
    }
    else
    {
        processImage();
        ma_device_start(&device);
    }
    deviceIsPlaying ^= 1;
}

void MidiScheduler::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    uint32_t playhead_pos_ = playhead_pos.load(std::memory_order_relaxed);
    //printf("%d\n", playhead_pos_);
    const uint32_t blockStart = playhead_pos_, blockEnd = playhead_pos_ + frameCount;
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
    // static_cast<void>(pInput);
}