/*
  ==============================================================================

    Terrain.h
    Created: 11 Dec 2026 9:50:00pm
    Author:  sten

  ==============================================================================
*/

#pragma once
#include "Sawtooth.h"
#include <vector>

class Terrain {
public:
    Terrain(float sampleRate, float frequency);
    float getSample();

private:
    float phase;
    float frequency;
    float sampleRate;
    float sample;
    int numberOfOscillators;
    std::vector<Sawtooth*> oscs;
};