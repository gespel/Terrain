/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TerrainAudioProcessorEditor::TerrainAudioProcessorEditor (TerrainAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (960, 540);
}

TerrainAudioProcessorEditor::~TerrainAudioProcessorEditor()
{
}

//==============================================================================
void TerrainAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::black);
    juce::Image background = juce::ImageCache::getFromMemory (BinaryData::bg_png, BinaryData::bg_pngSize);
    g.drawImage (background, getLocalBounds().toFloat(), juce::RectanglePlacement::centred);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Made by Phi-Instruments", getLocalBounds(), juce::Justification::bottomRight, 1);
}

void TerrainAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}
