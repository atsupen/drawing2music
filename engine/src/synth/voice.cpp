#include <vector>
#include <cstdint>
#include <cmath>

#include "constants.h"
#include "SPSCQueue.h"

using namespace std;
using namespace Constants;
using rigtorp::SPSCQueue;

const float increment_const = 2.0f * PI / SAMPLE_RATE;


enum Wavetype
{
    WAVETYPE_SINE,
    WAVETYPE_TRIANGLE
};

float sine(float n) {return sin(n);}
float triangle(float n) {return 2.0f * asin(sin(n)) / PI;}

struct midiState
{
    int key;
    int velocity;
    bool isKeyDown = false;
};

class Voice
{
    int voiceID;
    midiState midi_state;
    float increment, time_s{};
    float (*trans_function)(float); // ouuuu shi
    
    public:
        Voice(Wavetype wavetype)
        {
            switch (wavetype)
            {
                case WAVETYPE_SINE: trans_function = sine;
                case WAVETYPE_TRIANGLE: trans_function = triangle;
            }
        }
        
        float compute()
        {
            float sample = trans_function(time_s);
            time_s += increment;
            return sample;
        }
        void setFreq(float frequency) {increment = increment_const * frequency;}
};

class Synth
{
    vector<Voice> voices;
    SPSCQueue<Voice*> freeVoices{MAX_VOICES};


    Synth(Wavetype wavetype)
    {
        voices.reserve(MAX_VOICES);
        for (int i{}; i < MAX_VOICES; ++i)
            voices.emplace_back(wavetype);
    }

    
};
