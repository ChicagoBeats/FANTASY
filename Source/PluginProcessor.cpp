#include "PluginProcessor.h"
#include "PluginEditor.h"
static juce::AudioProcessorValueTreeState::ParameterLayout createLayout() {
  using Pid = juce::ParameterID;
  std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
  auto f = [&](const char* id, const char* n, float d) {
    p.push_back(std::make_unique<juce::AudioParameterFloat>(Pid{id, 1}, n, juce::NormalisableRange<float>(0.f, 1.f), d)); };
  f("cutA","Filter A",.7f); f("cutB","Filter B",.2f); f("res","Resonance",.2f); f("fcut","Cutoff",.5f); f("fenv","Filter Env",.3f);
  f("hum","Humanize",0.f); f("vin","Vintage",.4f); f("atk","Attack",0.f); f("dec","Decay",.4f); f("sus","Sustain",.7f);
  f("rel","Release",.3f); f("spread","Spread",.4f); f("rv","Reverb",.3f); f("dlm","Delay Mix",0.f); f("dlt","Delay Time",.3f);
  f("dlf","Delay Feedback",.3f); f("vol","Volume",.7f);
  p.push_back(std::make_unique<juce::AudioParameterChoice>(Pid{"eng",1}, "Engine",
    juce::StringArray{"Analog","FM Tine","FM Bell","FM Bass","Additive","Drawbar","Ensemble","Vowel","Wavetable","Hybrid","Sample"}, 0));
  p.push_back(std::make_unique<juce::AudioParameterChoice>(Pid{"wave",1}, "Wave", juce::StringArray{"Saw","Square","Triangle","Sine"}, 0));
  p.push_back(std::make_unique<juce::AudioParameterInt>(Pid{"oct",1}, "Octave", -2, 2, 0));
  p.push_back(std::make_unique<juce::AudioParameterBool>(Pid{"sloop",1}, "Loop", true));
  f("sstart","Sample Start",0.f); f("send","Sample End",1.f);
  return { p.begin(), p.end() };
}
struct FantasySound : juce::SynthesiserSound { bool appliesToNote(int) override { return true; } bool appliesToChannel(int) override { return true; } };
class FantasyVoice : public juce::SynthesiserVoice {
public:
  explicit FantasyVoice(FantasyProcessor& p) : proc(p) {}
  bool canPlaySound(juce::SynthesiserSound* s) override { return dynamic_cast<FantasySound*>(s) != nullptr; }
  void prep(double sr, int bs) {
    juce::dsp::ProcessSpec sp{ sr, (juce::uint32) bs, 1 };
    for (int c = 0; c < 2; ++c) { lp[c].prepare(sp); hp[c].prepare(sp);
      lp[c].setType(juce::dsp::StateVariableTPTFilterType::lowpass); hp[c].setType(juce::dsp::StateVariableTPTFilterType::highpass); } }
  void startNote(int midi, float vel, juce::SynthesiserSound*, int) override {
    sr = getSampleRate(); eng = (int) proc.param("eng"); int oct = (int) proc.param("oct");
    float hum = proc.param("hum"), vin = proc.param("vin"), sp = proc.param("spread");
    level = vel * (1.f - hum * rnd.nextFloat() * .4f); spread = sp;
    float f = 440.f * std::pow(2.f, (midi - 69 + oct * 12) / 12.f), det = 3.f + sp * 25.f; const float d[3] = {-1.f, 1.f, 0.f};
    fp::Rng R((int64_t) proc.seed.load() * 17 + eng);
    smp = std::atomic_load(&proc.sample); sloop = proc.param("sloop") > .5f;
    useSmp = eng == 10 && smp && smp->getNumSamples() > 1;
    if (useSmp) { double len = smp->getNumSamples(); sstart = proc.param("sstart") * len; send = juce::jmax(sstart + 2.0, proc.param("send") * len);
      pos = sstart; rate = (double) f / 261.6256 * proc.sampleSr / sr; }
    if (eng == 2) { static const float rr[4] = {3.5f, 2.76f, 5.19f, 1.4f}; ra = rr[(int) (R.next() * 4)]; ix = 2.5f + R.next() * 3.f; }
    else if (eng == 3) { ra = 1.f; ix = 1.2f + R.next(); }
    else { ra = R.next() < .5f ? 1.f : 2.f; ix = .8f + R.next() * 1.8f; }
    float tau = eng == 2 ? .8f : eng == 3 ? .15f : .45f; fmDecay = std::exp(-1.f / (tau * (float) sr)); fmEnv = 1.f;
    for (int k = 0; k < 3; ++k) {
      float cents = d[k] * det + (rnd.nextFloat() - .5f) * vin * 20.f + (rnd.nextFloat() - .5f) * hum * 20.f;
      inc[k] = f * std::pow(2.f, cents / 1200.f) / (float) sr; ph[k] = rnd.nextFloat(); mph[k] = 0.f; }
    float a = proc.param("atk"), dc = proc.param("dec"), rl = proc.param("rel");
    adsr.setSampleRate(sr); adsr.setParameters({ .003f + a * a * 2.f, .05f + dc * dc * 3.f, proc.param("sus"), .03f + rl * rl * 3.f }); adsr.noteOn();
    baseCut = juce::jlimit(40.f, 18000.f, 100.f * std::pow(180.f, proc.param("cutA")) * (.25f + proc.param("fcut") * 1.5f));
    fenv = proc.param("fenv");
    for (int c = 0; c < 2; ++c) { lp[c].reset(); hp[c].reset(); lp[c].setResonance(.5f + proc.param("res") * 4.f);
      lp[c].setCutoffFrequency(baseCut); hp[c].setCutoffFrequency(20.f * std::pow(2.f, proc.param("cutB") * 5.f)); } }
  void stopNote(float, bool allow) override { if (allow) adsr.noteOff(); else { adsr.reset(); clearCurrentNote(); } }
  void pitchWheelMoved(int) override {}
  void controllerMoved(int, int) override {}
  void renderNextBlock(juce::AudioBuffer<float>& out, int start, int n) override {
    if (!isVoiceActive()) return;
    const float tp = juce::MathConstants<float>::twoPi; const int nch = out.getNumChannels();
    for (int i = 0; i < n; ++i) {
      float env = adsr.getNextSample();
      if (!adsr.isActive()) { clearCurrentNote(); break; }
      if ((cc++ & 31) == 0) { float fq = juce::jlimit(40.f, 19000.f, baseCut * std::pow(2.f, fenv * 4.f * env)); lp[0].setCutoffFrequency(fq); lp[1].setCutoffFrequency(fq); }
      float l, r;
      if (useSmp) {
        if (pos >= send) { if (sloop) pos = sstart + std::fmod(pos - sstart, send - sstart); else { clearCurrentNote(); break; } }
        int last = smp->getNumSamples() - 1, i0 = juce::jmin((int) pos, last), i1 = juce::jmin(i0 + 1, last); float fr = (float) (pos - i0);
        const float* L = smp->getReadPointer(0); const float* R = smp->getReadPointer(smp->getNumChannels() > 1 ? 1 : 0);
        l = L[i0] + (L[i1] - L[i0]) * fr; r = R[i0] + (R[i1] - R[i0]) * fr; pos += rate;
      } else {
        float o[3];
        for (int k = 0; k < 3; ++k) {
          if (eng >= 1 && eng <= 3) { float beta = ix / ra * (.12f + .88f * fmEnv);
            o[k] = std::sin(tp * ph[k] + beta * std::sin(tp * mph[k])); mph[k] += inc[k] * ra; if (mph[k] >= 1.f) mph[k] -= 1.f; }
          else { float x = ph[k] * 2048.f; int i0 = (int) x & 2047; float fr = x - std::floor(x);
            o[k] = proc.table[i0] + (proc.table[(i0 + 1) & 2047] - proc.table[i0]) * fr; }
          ph[k] += inc[k]; if (ph[k] >= 1.f) ph[k] -= 1.f; }
        fmEnv *= fmDecay;
        l = o[2] * .7f + o[0] * (.5f + .5f * spread) + o[1] * (.5f - .5f * spread);
        r = o[2] * .7f + o[1] * (.5f + .5f * spread) + o[0] * (.5f - .5f * spread);
      }
      l = hp[0].processSample(0, lp[0].processSample(0, l)); r = hp[1].processSample(0, lp[1].processSample(0, r));
      float amp = env * level * (useSmp ? .5f : .25f); out.addSample(0, start + i, l * amp); if (nch > 1) out.addSample(1, start + i, r * amp); } }
private:
  FantasyProcessor& proc; juce::ADSR adsr; juce::Random rnd;
  juce::dsp::StateVariableTPTFilter<float> lp[2], hp[2];
  double sr = 44100, pos = 0, sstart = 0, send = 0, rate = 1; int eng = 0; unsigned cc = 0; bool useSmp = false, sloop = true;
  std::shared_ptr<juce::AudioBuffer<float>> smp;
  float level = 0, spread = 0, ra = 1, ix = 1, fmDecay = .9999f, fmEnv = 1, baseCut = 1000, fenv = 0, inc[3] {}, ph[3] {}, mph[3] {};
};
FantasyProcessor::FantasyProcessor()
  : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    apvts(*this, nullptr, "STATE", createLayout()) {
  synth.addSound(new FantasySound());
  for (int i = 0; i < 16; ++i) synth.addVoice(new FantasyVoice(*this));
  formats.registerBasicFormats(); loadPreset(3); }
void FantasyProcessor::prepareToPlay(double sr, int bs) {
  sampleRate = sr; synth.setCurrentPlaybackSampleRate(sr);
  for (int i = 0; i < synth.getNumVoices(); ++i) static_cast<FantasyVoice*>(synth.getVoice(i))->prep(sr, bs);
  juce::dsp::ProcessSpec sp{ sr, (juce::uint32) bs, 2 }; delay.prepare(sp); delay.reset(); reverb.reset(); tableKey = ~0ull; }
void FantasyProcessor::buildTable() {
  int e = (int) param("eng"), w = (int) param("wave"); fp::Rng r((int64_t) seed.load() * 31 + e);
  const int N = 64; float a[N + 1] = {};
  float f1 = 2.f + r.next() * 5.f, f2 = 8.f + r.next() * 10.f;
  for (int h = 1; h <= N; ++h) { float hh = (float) h, v = 0;
    if (e == 0) { if (w == 0) v = 1.f / hh; else if (w == 1) v = (h & 1) ? 1.f / hh : 0.f;
      else if (w == 2) v = (h & 1) ? ((((h - 1) / 2) & 1) ? -1.f : 1.f) / (hh * hh) : 0.f; else v = h == 1 ? 1.f : 0.f; }
    else if (e == 4) { float t = r.next(); v = (t < .45f ? r.next() * 1.5f : r.next() * .25f) / std::pow(hh, .7f); }
    else if (e == 5) { float t = r.next(); v = h == 1 ? .9f : (h == 2 || h == 3) ? t : h == 4 ? t * .7f : h == 6 ? t * .5f : h == 8 ? t * .4f : 0.f; }
    else if (e == 6) v = 1.f / std::pow(hh, 1.1f);
    else if (e == 7) v = (std::exp(-std::pow(hh - f1, 2.f) / 3.f) + .7f * std::exp(-std::pow(hh - f2, 2.f) / 10.f) + .04f) / std::pow(hh, .3f);
    else if (e == 8) { float t1 = r.next(), t2 = r.next(), t3 = r.next(); v = (.3f + t1) * std::pow(hh, -(.5f + t2 * 1.1f)) * (t3 < .2f ? 2.f : 1.f); }
    else { float t = r.next(); v = ((h & 1) ? 1.f : .35f) * (.4f + t) / hh; }
    a[h] = v; }
  float peak = 1e-6f;
  for (int i = 0; i < 2048; ++i) { float ph = juce::MathConstants<float>::twoPi * i / 2048.f, s = 0;
    for (int h = 1; h <= N; ++h) s += a[h] * std::sin(h * ph); table[i] = s; peak = std::max(peak, std::abs(s)); }
  for (int i = 0; i < 2048; ++i) table[i] /= peak; }
void FantasyProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer& m) {
  juce::ScopedNoDenormals nd; const int n = b.getNumSamples(); b.clear();
  uint64_t key = ((uint64_t) (int) param("eng") << 40) | ((uint64_t) (int) param("wave") << 32) | seed.load();
  if (key != tableKey) { tableKey = key; buildTable(); }
  keyState.processNextMidiBuffer(m, 0, n, true);
  synth.renderNextBlock(b, m, 0, n);
  const float vin = param("vin"), dm = param("dlm"), df = param("dlf") * .85f, dt = (.02f + param("dlt") * .9f) * (float) sampleRate;
  const float norm = std::tanh(1.f + vin * 3.f);
  for (int c = 0; c < b.getNumChannels(); ++c) { float* d = b.getWritePointer(c);
    delay.setDelay(dt);
    for (int i = 0; i < n; ++i) { float x = std::tanh(d[i] * (1.f + vin * 3.f)) / norm * (1.f + vin);
      float del = delay.popSample(c); delay.pushSample(c, x + del * df); d[i] = x + del * dm; } }
  juce::Reverb::Parameters rp; rp.roomSize = .6f; rp.damping = .5f; rp.wetLevel = param("rv") * .5f; rp.dryLevel = 1.f; rp.width = 1.f; reverb.setParameters(rp);
  reverb.processStereo(b.getWritePointer(0), b.getWritePointer(1), n);
  float v = param("vol"); b.applyGain(v * v * 3.f); }
void FantasyProcessor::loadPreset(int64_t id) {
  auto p = fp::gen(id); presetId = id; seed = p.seed;
  auto s = [&](const char* k, float v) { if (auto* pa = apvts.getParameter(k)) pa->setValueNotifyingHost(pa->convertTo0to1(v)); };
  s("cutA", p.fa); s("cutB", p.fb); s("res", p.res); s("fcut", p.fcut); s("fenv", p.fenv); s("atk", p.atk); s("dec", p.dec); s("sus", p.sus);
  s("rel", p.rel); s("spread", p.spread); s("hum", p.hum); s("vin", p.vin); s("rv", p.rv); s("dlm", 0.f);
  s("eng", (float) p.eng); s("wave", (float) p.wave); s("oct", (float) p.oct); }
void FantasyProcessor::randomise(float amt) {
  for (auto* pa : getParameters()) { auto* rp = dynamic_cast<juce::RangedAudioParameter*>(pa);
    if (!rp || rp->paramID == "vol") continue;
    float cur = rp->getValue(); rp->setValueNotifyingHost(juce::jlimit(0.f, 1.f, cur + (rng.nextFloat() - cur) * amt)); }
  seed = (uint32_t) rng.nextInt(1000000); }
void FantasyProcessor::getStateInformation(juce::MemoryBlock& d) {
  auto s = apvts.copyState(); s.setProperty("pid", (juce::int64) presetId.load(), nullptr); s.setProperty("seed", (juce::int64) seed.load(), nullptr); s.setProperty("spath", samplePath, nullptr);
  if (auto x = s.createXml()) copyXmlToBinary(*x, d); }
void FantasyProcessor::setStateInformation(const void* p, int n) {
  if (auto x = getXmlFromBinary(p, n)) { auto s = juce::ValueTree::fromXml(*x);
    if (s.isValid()) { presetId = (int64_t) (juce::int64) s.getProperty("pid", 3); seed = (uint32_t) (juce::int64) s.getProperty("seed", 3); apvts.replaceState(s); auto sp = s.getProperty("spath", "").toString(); if (sp.isNotEmpty() && juce::File(sp).existsAsFile()) loadSample(juce::File(sp)); } } }
bool FantasyProcessor::loadSample(const juce::File& f) {
  std::unique_ptr<juce::AudioFormatReader> rd(formats.createReaderFor(f));
  if (!rd || rd->lengthInSamples < 2) return false;
  int n = (int) juce::jmin<juce::int64>(rd->lengthInSamples, (juce::int64) (60.0 * rd->sampleRate));
  auto b = std::make_shared<juce::AudioBuffer<float>>((int) juce::jmin<unsigned>(rd->numChannels, 2u), n);
  rd->read(b.get(), 0, n, 0, true, true);
  sampleSr = rd->sampleRate; samplePath = f.getFullPathName(); std::atomic_store(&sample, b);
  if (auto* pa = apvts.getParameter("eng")) pa->setValueNotifyingHost(pa->convertTo0to1(10.f));
  return true; }
juce::AudioProcessorEditor* FantasyProcessor::createEditor() { return new FantasyEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FantasyProcessor(); }
