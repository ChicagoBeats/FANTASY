#include "PluginEditor.h"
using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
using CA = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
FantasyEditor::FantasyEditor(FantasyProcessor& p)
  : AudioProcessorEditor(&p), proc(p), wave(p), keys(p.keyState, juce::MidiKeyboardComponent::horizontalKeyboard) {
  setLookAndFeel(&laf);
  laf.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff2a1f)); laf.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff3a3a40));
  laf.setColour(juce::Slider::thumbColourId, juce::Colours::white); laf.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2a0a0a));
  laf.setColour(juce::ListBox::backgroundColourId, juce::Colour(0xff06182e)); laf.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff160707));
  int64_t id = proc.presetId.load();
  if (id < fp::BIG) { cat = (int) (id % 8); k = id / 8; } else { int64_t j = id - fp::BIG; cat = 8 + (int) (j / fp::PER); k = j % fp::PER; }
  auto add = [&](const char* pid, const char* name, int page) {
    auto kn = std::make_unique<Knob>(); kn->page = page;
    kn->s.setRotaryParameters(juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
    kn->l.setText(name, juce::dontSendNotification); kn->l.setJustificationType(juce::Justification::centred);
    addChildComponent(kn->s); addChildComponent(kn->l); kn->a = std::make_unique<SA>(proc.apvts, pid, kn->s); knobs.push_back(std::move(kn)); };
  add("cutA","FILTER A",0); add("cutB","FILTER B",0); add("hum","HUMANIZE",0); add("vin","VINTAGE",0);
  add("res","RES",0); add("fcut","CUTOFF",0); add("fenv","ENV",0); add("oct","OCTAVE",0);
  add("atk","ATK",1); add("dec","DEC",1); add("sus","SUS",1); add("rel","REL",1); add("spread","SPREAD",1);
  add("rv","REVERB",1); add("dlm","DELAY",1); add("dlt","TIME",1); add("dlf","F-BACK",1); add("vol","VOL",1);
  add("sstart","START",2); add("send","END",2); add("atk","ATK",2); add("dec","DEC",2); add("sus","SUS",2); add("rel","REL",2);
  add("cutA","FILTER",2); add("res","RES",2); add("rv","REVERB",2); add("dlm","DELAY",2); add("vol","VOL",2);
  title.setText("FANTASY", juce::dontSendNotification); title.setFont(juce::Font(30.f, juce::Font::bold | juce::Font::italic));
  nameLabel.setJustificationType(juce::Justification::centred); nameLabel.setFont(juce::Font(18.f));
  for (auto* c : std::initializer_list<juce::Component*>{ &title, &nameLabel, &prevB, &nextB, &dice, &tabF, &tabP, &tabS, &randB, &libB, &loadB, &loopT, &wave, &amt, &engBox, &waveBox, &goBox, &catList, &preList, &keys }) addAndMakeVisible(c);
  amt.addItemList({ "10%", "25%", "50%", "75%", "100%" }, 1); amt.setSelectedId(3);
  engBox.addItemList({ "Analog","FM Tine","FM Bell","FM Bass","Additive","Drawbar","Ensemble","Vowel","Wavetable","Hybrid","Sample","Pluck String","Modal Piano","Sub Drop","Reese","Braaam","Foghorn FM","Sub Drone" }, 1);
  waveBox.addItemList({ "Saw","Square","Triangle","Sine" }, 1);
  engA = std::make_unique<CA>(proc.apvts, "eng", engBox); waveA = std::make_unique<CA>(proc.apvts, "wave", waveBox);
  goBox.setTextToShowWhenEmpty("go to #", juce::Colours::grey);
  goBox.onReturnKey = [this] { choose(cat, juce::jlimit<int64_t>(0, fp::PER - 1, goBox.getText().getLargeIntValue() - 1)); preList.scrollToEnsureRowIsOnscreen((int) k); };
  catM.rows = [] { return fp::numCats(); }; catM.text = [](int r) { return juce::String(fp::catName(r)); };
  catM.pick = [this](int r) { choose(r, 0); preList.updateContent(); preList.scrollToEnsureRowIsOnscreen(0); };
  preM.rows = [] { return (int) fp::PER; }; preM.text = [this](int r) { return juce::String(fp::nameOf(fp::idOf(cat, r))); };
  preM.pick = [this](int r) { choose(cat, r); };
  catList.setModel(&catM); preList.setModel(&preM); catList.setRowHeight(26); preList.setRowHeight(26);
  prevB.onClick = [this] { choose(cat, std::max<int64_t>(0, k - 1)); preList.scrollToEnsureRowIsOnscreen((int) k); };
  nextB.onClick = [this] { choose(cat, std::min<int64_t>(fp::PER - 1, k + 1)); preList.scrollToEnsureRowIsOnscreen((int) k); };
  dice.onClick = [this] { auto& rr = juce::Random::getSystemRandom(); int c = rr.nextInt(fp::numCats()), kk = rr.nextInt((int) fp::PER); cat = c; preList.updateContent(); catList.selectRow(c, false, false); choose(c, kk); preList.scrollToEnsureRowIsOnscreen(kk); };
  randB.onClick = [this] { static const float a[5] = { .1f, .25f, .5f, .75f, 1.f }; proc.randomise(a[amt.getSelectedId() - 1]); nameLabel.setText("Random " + juce::String(proc.seed.load()), juce::dontSendNotification); };
  tabF.onClick = [this] { showTab(0); }; tabP.onClick = [this] { showTab(1); }; tabS.onClick = [this] { showTab(2); };
  loopA = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts, "sloop", loopT);
  loadB.onClick = [this] { chooser = std::make_unique<juce::FileChooser>("Load a sound", juce::File(), "*.wav;*.ogg;*.mp3;*.flac;*.aif;*.aiff");
    chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this](const juce::FileChooser& fc) {
      auto f = fc.getResult(); if (f.existsAsFile() && proc.loadSample(f)) wave.repaint(); }); };
  addChildComponent(library); library.onClose = [this] { library.setVisible(false); };
  library.onPick = [this](const juce::File& f) { if (proc.loadSample(f)) wave.repaint(); };
  libB.onClick = [this] { library.setVisible(true); library.toFront(false); };
  keys.setAvailableRange(36, 95); catList.selectRow(cat); preList.selectRow((int) k); refreshName(); showTab(0);
  setResizable(true, true); setResizeLimits(700, 441, 1800, 1134); getConstrainer()->setFixedAspectRatio((double) kDefaultW / kDefaultH);
  setSize(kDefaultW, kDefaultH); }
void FantasyEditor::refreshName() { nameLabel.setText(juce::String(fp::nameOf(proc.presetId.load())), juce::dontSendNotification); }
void FantasyEditor::choose(int c, int kk) { cat = c; k = kk; proc.loadPreset(fp::idOf(c, kk)); refreshName(); preList.selectRow((int) kk, false, false); }
void FantasyEditor::showTab(int t) {
  tab = t; for (auto& kn : knobs) { kn->s.setVisible(kn->page == t); kn->l.setVisible(kn->page == t); }
  catList.setVisible(t == 1); preList.setVisible(t == 1); goBox.setVisible(t == 1); loadB.setVisible(t == 2); libB.setVisible(t == 2); if (t != 2) library.setVisible(false); loopT.setVisible(t == 2); wave.setVisible(t == 2); }
void FantasyEditor::paint(juce::Graphics& g) {
  g.setGradientFill(juce::ColourGradient(juce::Colour(0xff2a0a0b), 0, 0, juce::Colour(0xff070405), 0, (float) getHeight(), false)); g.fillAll();
  g.setColour(juce::Colour(0xffff2a1f)); g.drawRect(getLocalBounds(), 2); }
void FantasyEditor::resized() {
  auto r = getLocalBounds().reduced(10); int H = getHeight();
  auto head = r.removeFromTop((int) (H * .1f));
  title.setBounds(head.removeFromLeft((int) (getWidth() * .17f))); prevB.setBounds(head.removeFromLeft(36));
  nameLabel.setBounds(head.removeFromLeft((int) (getWidth() * .26f))); nextB.setBounds(head.removeFromLeft(36));
  dice.setBounds(head.removeFromLeft(64).reduced(2)); randB.setBounds(head.removeFromLeft(56).reduced(2)); amt.setBounds(head.removeFromLeft(70).reduced(2, 10));
  waveBox.setBounds(head.removeFromRight(90).reduced(2, 10)); engBox.setBounds(head.removeFromRight(110).reduced(2, 10));
  auto tabs = r.removeFromTop((int) (H * .06f)); tabF.setBounds(tabs.removeFromLeft(getWidth() / 4)); tabP.setBounds(tabs.removeFromLeft(getWidth() / 4)); tabS.setBounds(tabs.removeFromLeft(getWidth() / 4));
  auto kb = r.removeFromBottom((int) (H * .18f)); keys.setBounds(kb); keys.setKeyWidth(kb.getWidth() / 36.f);
  auto mid = r.reduced(0, 8); auto full = mid;
  auto grid = [&](int page, juce::Rectangle<int> a, int cols) {
    int n = 0; for (auto& kn : knobs) if (kn->page == page) ++n; int rows = (n + cols - 1) / cols, i = 0;
    for (auto& kn : knobs) if (kn->page == page) { int cw = a.getWidth() / cols, ch = a.getHeight() / rows;
      juce::Rectangle<int> c(a.getX() + (i % cols) * cw, a.getY() + (i / cols) * ch, cw, ch); ++i;
      kn->l.setBounds(c.removeFromBottom(20)); kn->s.setBounds(c.reduced(6)); } };
  grid(0, mid, 4);
  auto left = mid.removeFromLeft(mid.getWidth() / 5); auto go = left.removeFromBottom(30); catList.setBounds(left);
  auto mid2 = mid.removeFromLeft(mid.getWidth() / 3); goBox.setBounds(mid2.removeFromTop(30)); preList.setBounds(mid2);
  (void) go; grid(1, mid, 4);
  auto sd = full; auto bar = sd.removeFromTop(34); loadB.setBounds(bar.removeFromLeft(120).reduced(2)); libB.setBounds(bar.removeFromLeft(120).reduced(2)); loopT.setBounds(bar.removeFromLeft(100)); library.setBounds(full);
  wave.setBounds(sd.removeFromTop(sd.getHeight() * 45 / 100).reduced(0, 4)); grid(2, sd, 6); }
