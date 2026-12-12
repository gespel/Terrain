/*
    ==============================================================================

    Sine.h
    Created: 12 Dec 2026 11:31:37am
    Author:  sten

    ==============================================================================
*/

#pragma once

class Sine {
public:
    Sine(float sampleRate, float frequency);
    float getSample();

private:
    float phase;
    float frequency;
    float sampleRate;
    float sample;
};