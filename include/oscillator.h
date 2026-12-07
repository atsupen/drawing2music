#ifndef OSCILLATOR_H
#define OSCILLATOR_H

#include <cmath>

class Oscillator
{   
    public:
    virtual ~Oscillator() {}
    virtual double computeSample(double phase) {return std::sin(phase);}
};

class oscSine: public Oscillator
{
    public:
    double computeSample(double phase) override
    {
        return std::sin(phase); // i gotta optimise this yo.
    }
};

#endif