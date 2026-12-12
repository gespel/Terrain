/*
    ==============================================================================

    Sine.cpp
    Created: 12 Dec 2026 11:31:37am
    Author:  sten

    ==============================================================================
*/

#include "Sine.h"
#include <math.h>

Sine::Sine(float sampleRate, float frequency) {
    this->phase = 0;
    this->sampleRate = sampleRate;
    this->frequency = frequency;
    this->sample = 0;
}

float Sine::getSample() {
    this->phase += (this->frequency / this->sampleRate) * 2.0 * M_PI;
    this->sample = sin(this->phase);
    return this->sample;
}
