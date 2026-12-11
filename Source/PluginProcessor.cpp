/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TerrainAudioProcessor::TerrainAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

TerrainAudioProcessor::~TerrainAudioProcessor()
{
}

//==============================================================================
const juce::String TerrainAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TerrainAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool TerrainAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool TerrainAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double TerrainAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TerrainAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int TerrainAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TerrainAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String TerrainAudioProcessor::getProgramName (int index)
{
    return {};
}

void TerrainAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void TerrainAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    this->t = new Terrain(sampleRate, 220);
    this->lowOsc = new Sawtooth(sampleRate, 0.05);
    *(this->mainFilter).coefficients = juce::dsp::IIR::ArrayCoefficients<float>::makeLowPass(sampleRate, 440);
}

void TerrainAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TerrainAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void TerrainAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    auto* channelLeft = buffer.getWritePointer(0);
    auto* channelRight = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); sample++) {
        *(this->mainFilter).coefficients = juce::dsp::IIR::ArrayCoefficients<float>::makeLowPass(this->getSampleRate(), 220 + std::abs(lowOsc->getSample()) * 2400);
        float s = t->getSample();
        s = this->mainFilter.processSample(s);
        channelLeft[sample] = s;
        channelRight[sample] = s;
    }

}

//==============================================================================
bool TerrainAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* TerrainAudioProcessor::createEditor()
{
    return new TerrainAudioProcessorEditor (*this);
}

//==============================================================================
void TerrainAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void TerrainAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TerrainAudioProcessor();
}
