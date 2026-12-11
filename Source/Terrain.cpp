/*
  ==============================================================================

    Terrain.cpp
    Created: 11 Dec 2026 9:50:00pm
    Author:  sten

  ==============================================================================
*/

#include "Terrain.h"

Terrain::Terrain(float sampleRate, float frequency) {
    this->phase = 0;
    this->sample = 0;
    this->frequency = 220;
    this->sampleRate = sampleRate;
    this->frequency = frequency;
}

float Terrain::getSample() {
    this->sample = this->sample + (this->frequency / this->sampleRate);
    if (this->sample > 1) {
        this->sample = -1.0;
    }
    return this->sample;
}
