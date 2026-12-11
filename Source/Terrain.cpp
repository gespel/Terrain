/*
  ==============================================================================

    Terrain.cpp
    Created: 11 Dec 2026 9:50:00pm
    Author:  sten

  ==============================================================================
*/

#include "Terrain.h"
#include <cstdlib>
#include <iostream>
#include <ctime>

Terrain::Terrain(float sampleRate, float frequency) {
    std::srand(std::time(0));
    this->phase = 0;
    this->sample = 0;
    this->frequency = 220;
    this->sampleRate = sampleRate;
    this->frequency = frequency;
    this->numberOfOscillators = 20;

    for (int i = 0; i < this->numberOfOscillators; i++) {
        float r = static_cast <float> (rand()) / static_cast <float> (RAND_MAX);
        this->oscs.push_back(new Sawtooth(sampleRate, frequency + (10 * static_cast <float> (rand()) / static_cast <float> (RAND_MAX) * r)));
    }
    for (int i = 0; i < this->numberOfOscillators; i++) {
        float r = static_cast <float> (rand()) / static_cast <float> (RAND_MAX);
        this->oscs.push_back(new Sawtooth(sampleRate, frequency / 2 + (static_cast <float> (rand()) / static_cast <float> (RAND_MAX) * r)));
    }
}

float Terrain::getSample() {
    float out = 0.f;

    for (auto* osc : this->oscs) {
        out += osc->getSample();
    }

    return out / this->numberOfOscillators / 2;
}
