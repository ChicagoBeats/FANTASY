#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Presets.h"
#include "Models.h"
#include <map>
class FantasyProcessor : public juce::AudioProcessor {
public:
  FantasyProcessor();
  void prepareToPlay(double sr, int bs) override;
  void releaseResources() override {}
  void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override { return true; }
  const juce::String getName() const override { return "Fantasy"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  bool isMidiEffect() const override { return false; }
  double getTailLengthSeconds() const override { return 3.0; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int) override { return {}; }
  void changeProgramName(int, const juce::String&) override {}
  void getStateInformation(juce::MemoryBlock&) override;
  void setStateInformation(const void*, int) override;
  bool isBusesLayoutSupported(const BusesLayout& l) const override { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }
  void loadPreset(int64_t id);
  void randomise(float amount);
  float param(const char* id) const { return apvts.getRawParameterValue(id)->load(); }
  juce::AudioProcessorValueTreeState apvts;
  juce::MidiKeyboardState keyState;
  std::atomic<int64_t> presetId { 3 };
  std::atomic<uint32_t> seed { 3 };
  float table[2048] {};
  juce::AudioFormatManager formats;
  std::shared_ptr<juce::AudioBuffer<float>> sample;   // loaded one-shot (.wav .ogg .mp3 .flac .aif)
  double sampleSr = 44100; juce::String samplePath;
  bool loadSample(const juce::File& f);
  std::shared_ptr<std::vector<float>> rendered(int e, float fr, float vel, float dec, float fa, uint32_t sd);
private:
  void buildTable();
  juce::Synthesiser synth;
  juce::Reverb reverb; juce::dsp::Chorus<float> chorus;
  std::map<uint64_t, std::shared_ptr<std::vector<float>>> cache;
  juce::dsp::DelayLine<float> delay { 192000 };
  uint64_t tableKey = ~0ull;
  double sampleRate = 44100;
  juce::Random rng;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FantasyProcessor)
};
