/*
  ==============================================================================

    Sawtooth.cpp
    Created: 11 Dec 2026 9:50:00pm
    Author:  sten

  ==============================================================================
*/

#include "Sawtooth.h"

Sawtooth::Sawtooth(float sampleRate, float frequency) {
    this->phase = 0;
    this->sample = 0;
    this->frequency = 220;
    this->sampleRate = sampleRate;
    this->frequency = frequency;
}

float Sawtooth::getSample() {
    this->sample = this->sample + (this->frequency / this->sampleRate);
    if (this->sample > 1) {
        this->sample = -1.0;
    }
    return this->sample;
}
