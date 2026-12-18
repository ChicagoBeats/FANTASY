#pragma once
#include "PluginProcessor.h"
// Default window size: change here. (Nexus 2's exact pixel size was not verified; this is a Nexus-style wide default.)
constexpr int kDefaultW = 1000, kDefaultH = 630;
class FantasyEditor : public juce::AudioProcessorEditor, public juce::FileDragAndDropTarget {
public:
  explicit FantasyEditor(FantasyProcessor&);
  ~FantasyEditor() override { setLookAndFeel(nullptr); }
  void paint(juce::Graphics&) override;
  void resized() override;
  bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
  void filesDropped(const juce::StringArray& f, int, int) override { if (f.size() && proc.loadSample(juce::File(f[0]))) { wave.repaint(); showTab(2); } }
private:
  struct Wave : juce::Component, private juce::Timer {
    FantasyProcessor& p; explicit Wave(FantasyProcessor& pp) : p(pp) { startTimerHz(10); }
    void timerCallback() override { if (isVisible()) repaint(); }
    void paint(juce::Graphics& g) override {
      g.fillAll(juce::Colour(0xff050102)); g.setColour(juce::Colour(0xff802020)); g.drawRect(getLocalBounds());
      auto s = std::atomic_load(&p.sample);
      if (!s) { g.setColour(juce::Colours::grey); g.drawText("Drop a .wav .ogg .mp3 .flac file here, or press LOAD", getLocalBounds(), juce::Justification::centred); return; }
      int W = getWidth(), H = getHeight(), len = s->getNumSamples(); const float* d = s->getReadPointer(0); g.setColour(juce::Colour(0xffff2a1f));
      for (int x = 0; x < W; ++x) { int a = (int) ((juce::int64) x * len / W), e = juce::jmax(a + 1, (int) ((juce::int64) (x + 1) * len / W));
        float lo = 0, hi = 0; int stp = juce::jmax(1, (e - a) / 32);
        for (int j = a; j < e; j += stp) { lo = juce::jmin(lo, d[j]); hi = juce::jmax(hi, d[j]); }
        g.drawVerticalLine(x, H * .5f - hi * H * .45f, H * .5f - lo * H * .45f + 1.f); }
      float s0 = p.param("sstart") * W, s1 = p.param("send") * W;
      g.setColour(juce::Colour(0x99000000)); g.fillRect(0.f, 0.f, s0, (float) H); g.fillRect(s1, 0.f, W - s1, (float) H);
      g.setColour(juce::Colours::white); g.drawVerticalLine((int) s0, 0.f, (float) H); g.drawVerticalLine((int) s1, 0.f, (float) H);
      g.setFont(14.f); g.drawText(p.samplePath.fromLastOccurrenceOf("\\", false, false), 6, 4, W - 12, 18, juce::Justification::topLeft); } };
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
  FantasyProcessor& proc; Wave wave; juce::LookAndFeel_V4 laf;
  std::vector<std::unique_ptr<Knob>> knobs;
  juce::Label title, nameLabel; juce::TextButton prevB { "<" }, nextB { ">" }, dice { "DICE" }, tabF { "FRACTION" }, tabP { "PRESETS" }, tabS { "SOUND DESIGN" }, loadB { "LOAD" };
  juce::ToggleButton loopT { "Loop" }; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> loopA;
  std::unique_ptr<juce::FileChooser> chooser;
  juce::ComboBox amt, engBox, waveBox; juce::TextEditor goBox;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> engA, waveA;
  LModel catM, preM; juce::ListBox catList, preList; int cat = 3; int64_t k = 0; int tab = 0;
  juce::MidiKeyboardComponent keys;
};
