#ifndef NOTE_MANAGER_H
#define NOTE_MANAGER_H

#include <chrono>
#include <thread>
#include "voice.h"

class noteManager
{
    Synth* target;
    
    public:
        noteManager(Synth* target);
        void sendNote(unsigned char midiNumber);
};

#endif