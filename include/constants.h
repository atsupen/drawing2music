#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cstddef>

namespace Constants
{
    inline constexpr int MAX_MIDI_NUMBER { 96 };
    inline constexpr int MIN_MIDI_NUMBER { 48 };
    inline constexpr int MIDI_RANGE { MAX_MIDI_NUMBER - MIN_MIDI_NUMBER };
    
    inline constexpr int SCALING_FACTOR { 10 };
    inline constexpr size_t WINDOW_WIDTH { 720 };
    inline constexpr size_t WINDOW_HEIGHT = MIDI_RANGE * SCALING_FACTOR;

    inline constexpr size_t SCALED_WIDTH = WINDOW_WIDTH / SCALING_FACTOR;
    inline constexpr size_t SCALED_HEIGHT = WINDOW_HEIGHT / SCALING_FACTOR;
    
    inline constexpr int CHANNEL_COUNT = 1;
    inline constexpr int SAMPLE_RATE = 44100;
    inline constexpr float TUNING_FREQ = 440.0f; // A4
    inline constexpr float Pi = 3.1415926f;
    inline constexpr double MS_TO_SAMPLES_CONV = SAMPLE_RATE / 1000.0;

    inline constexpr size_t MAX_VOICES = 12;
    inline constexpr double NORMALISING_FACTOR = 1.0 / MAX_VOICES;
}

#endif