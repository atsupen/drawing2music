#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants
{
    inline constexpr int MAX_MIDI_NUMBER { 96 };
    inline constexpr int MIN_MIDI_NUMBER { 48 };
    inline constexpr int MIDI_RANGE { MAX_MIDI_NUMBER - MIN_MIDI_NUMBER };
    
    inline constexpr int SCALING_FACTOR { 10 };
    inline constexpr int WINDOW_WIDTH { 720 };
    inline constexpr int WINDOW_HEIGHT = MIDI_RANGE * SCALING_FACTOR;

    inline constexpr int SCALED_WIDTH = WINDOW_WIDTH / SCALING_FACTOR;
    inline constexpr int SCALED_HEIGHT = WINDOW_HEIGHT / SCALING_FACTOR;
    
    typedef std::array<unsigned char, 4 * WINDOW_WIDTH * WINDOW_HEIGHT / SCALING_FACTOR> ScaledPixelData;
    typedef std::array<unsigned char, WINDOW_WIDTH * WINDOW_HEIGHT / SCALING_FACTOR> BinaryArray;
    
    inline constexpr int CHANNEL_COUNT = 2;
    inline constexpr int SAMPLE_RATE = 44100;
    inline constexpr float TUNING_FREQ = 440.0f; // A4
    inline constexpr float PI = 3.1415926f;

    inline constexpr int MAX_VOICES = 12;
}

#endif