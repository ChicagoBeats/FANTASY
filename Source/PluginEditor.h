#pragma once
#include "PluginProcessor.h"
#include "SampleLibrary.h"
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
  struct LibraryPanel : juce::Component, private juce::ChangeListener {
    std::function<void(const juce::File&)> onPick; std::function<void()> onClose;
    juce::TextButton addB { "ADD FOLDER" }, remB { "REMOVE" }, rescanB { "RESCAN" }, closeB { "CLOSE" };
    juce::TextEditor search; juce::Label info;
    struct M : juce::ListBoxModel { std::function<int()> rows; std::function<juce::String(int)> text; std::function<void(int)> sel;
      int getNumRows() override { return rows(); }
      void paintListBoxItem(int r, juce::Graphics& g, int w, int h, bool s) override { if (s) g.fillAll(juce::Colour(0xffc01810)); g.setColour(juce::Colours::white); g.setFont(14.f); g.drawText(text(r), 8, 0, w - 8, h, juce::Justification::centredLeft); }
      void selectedRowsChanged(int r) override { if (r >= 0) sel(r); } } fm, flm;
    juce::ListBox folders, files; int cur = 0; bool searching = false; std::vector<juce::File> hits; std::unique_ptr<juce::FileChooser> chooser;
    LibraryPanel() {
      for (auto* c : std::initializer_list<juce::Component*>{ &addB, &remB, &rescanB, &closeB, &search, &info, &folders, &files }) addAndMakeVisible(c);
      search.setTextToShowWhenEmpty("search all samples", juce::Colours::grey); info.setJustificationType(juce::Justification::centredRight);
      SampleLibrary::get().addChangeListener(this);
      fm.rows = [] { return SampleLibrary::get().folderCount(); }; fm.text = [](int r) { return SampleLibrary::get().folderLabel(r); };
      fm.sel = [this](int r) { cur = r; files.updateContent(); files.deselectAllRows(); };
      flm.rows = [this] { return searching ? (int) hits.size() : SampleLibrary::get().fileCount(cur); };
      flm.text = [this](int r) { return fileAt(r).getFileName(); };
      flm.sel = [this](int r) { auto f = fileAt(r); if (f.existsAsFile() && onPick) onPick(f); };
      folders.setModel(&fm); files.setModel(&flm); folders.setRowHeight(26); files.setRowHeight(26);
      addB.onClick = [this] { chooser = std::make_unique<juce::FileChooser>("Choose a folder that holds your samples", juce::File());
        chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [](const juce::FileChooser& fc) { auto f = fc.getResult(); if (f.isDirectory()) SampleLibrary::get().addRoot(f); }); };
      remB.onClick = [this] { auto r = SampleLibrary::get().rootOf(cur); if (r.isNotEmpty()) SampleLibrary::get().removeRoot(r); };
      rescanB.onClick = [] { SampleLibrary::get().rescan(); };
      closeB.onClick = [this] { if (onClose) onClose(); };
      search.onTextChange = [this] { auto q = search.getText().trim(); searching = q.isNotEmpty(); hits = searching ? SampleLibrary::get().search(q, 2000) : std::vector<juce::File>(); files.updateContent(); };
      changeListenerCallback(nullptr); }
    ~LibraryPanel() override { SampleLibrary::get().removeChangeListener(this); }
    juce::File fileAt(int i) { if (searching) return (i >= 0 && i < (int) hits.size()) ? hits[(size_t) i] : juce::File(); return SampleLibrary::get().fileAt(cur, i); }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { auto& L = SampleLibrary::get(); cur = juce::jmin(cur, juce::jmax(0, L.folderCount() - 1));
      folders.updateContent(); files.updateContent(); info.setText(juce::String(L.folderCount()) + " folders / " + juce::String(L.totalFiles()) + " samples", juce::dontSendNotification); }
    void paint(juce::Graphics& g) override { g.fillAll(juce::Colour(0xf0070304)); g.setColour(juce::Colour(0xffa01b15)); g.drawRect(getLocalBounds(), 2); }
    void resized() override { auto r = getLocalBounds().reduced(8); auto top = r.removeFromTop(34);
      addB.setBounds(top.removeFromLeft(110).reduced(2)); remB.setBounds(top.removeFromLeft(90).reduced(2)); rescanB.setBounds(top.removeFromLeft(90).reduced(2));
      closeB.setBounds(top.removeFromRight(80).reduced(2)); info.setBounds(top.removeFromRight(220)); search.setBounds(top.reduced(2));
      folders.setBounds(r.removeFromLeft(r.getWidth() * 2 / 5).reduced(2)); files.setBounds(r.reduced(2)); } };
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
  FantasyProcessor& proc; Wave wave; LibraryPanel library; juce::LookAndFeel_V4 laf;
  std::vector<std::unique_ptr<Knob>> knobs;
  juce::Label title, nameLabel; juce::TextButton prevB { "<" }, nextB { ">" }, dice { "DICE" }, randB { "RND" }, libB { "LIBRARY" }, tabF { "FRACTION" }, tabP { "PRESETS" }, tabS { "SOUND DESIGN" }, loadB { "LOAD" };
  juce::ToggleButton loopT { "Loop" }; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> loopA;
  std::unique_ptr<juce::FileChooser> chooser;
  juce::ComboBox amt, engBox, waveBox; juce::TextEditor goBox;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> engA, waveA;
  LModel catM, preM; juce::ListBox catList, preList; int cat = 3; int64_t k = 0; int tab = 0;
  juce::MidiKeyboardComponent keys;
};
