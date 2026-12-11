/*
  ==============================================================================

    Sawtooth.h
    Created: 11 Dec 2026 9:50:00pm
    Author:  sten

  ==============================================================================
*/

#pragma once

class Sawtooth {
public:
    Sawtooth(float sampleRate, float frequency);
    float getSample();

private:
    float phase;
    float frequency;
    float sampleRate;
    float sample;
    
};