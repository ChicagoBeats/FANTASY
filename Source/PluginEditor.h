#pragma once
#include "PluginProcessor.h"
// Default window size: change here. (Nexus 2's exact pixel size was not verified; this is a Nexus-style wide default.)
constexpr int kDefaultW = 1000, kDefaultH = 630;
class FantasyEditor : public juce::AudioProcessorEditor {
public:
  explicit FantasyEditor(FantasyProcessor&);
  ~FantasyEditor() override { setLookAndFeel(nullptr); }
  void paint(juce::Graphics&) override;
  void resized() override;
private:
  struct Knob { juce::Slider s { juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox }; juce::Label l; int page = 0;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> a; };
  struct LModel : juce::ListBoxModel {
    std::function<int()> rows; std::function<juce::String(int)> text; std::function<void(int)> pick;
    int getNumRows() override { return rows(); }
    void paintListBoxItem(int r, juce::Graphics& g, int w, int h, bool sel) override {
      if (sel) g.fillAll(juce::Colour(0xffc01810)); g.setColour(juce::Colours::white); g.setFont(15.f);
      g.drawText(text(r), 8, 0, w - 8, h, juce::Justification::centredLeft); }
    void listBoxItemClicked(int r, const juce::MouseEvent&) override { pick(r); } };
  void showTab(int t); void choose(int c, int k); void refreshName();
  FantasyProcessor& proc; juce::LookAndFeel_V4 laf;
  std::vector<std::unique_ptr<Knob>> knobs;
  juce::Label title, nameLabel; juce::TextButton prevB { "<" }, nextB { ">" }, dice { "DICE" }, tabF { "FRACTION" }, tabP { "PRESETS" };
  juce::ComboBox amt, engBox, waveBox; juce::TextEditor goBox;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> engA, waveA;
  LModel catM, preM; juce::ListBox catList, preList; int cat = 3; int64_t k = 0; int tab = 0;
  juce::MidiKeyboardComponent keys;
};
