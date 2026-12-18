#pragma once
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <vector>
#include <map>
// Remembers any number of sample folders (internal or external drives), scans them recursively in the
// background, and saves the folder list in %APPDATA%\Fantasy\folders.txt so every instance reloads it.
class SampleLibrary : public juce::ChangeBroadcaster, private juce::Thread {
public:
  struct Folder { juce::String label, root; juce::Array<juce::File> files; };
  static SampleLibrary& get() { static SampleLibrary inst; return inst; }
  void addRoot(const juce::File& f) { { const juce::ScopedLock l(cs); if (!roots.contains(f.getFullPathName())) roots.add(f.getFullPathName()); } save(); rescan(); }
  void removeRoot(const juce::String& p) { { const juce::ScopedLock l(cs); roots.removeString(p); } save(); rescan(); }
  void rescan() { stopThread(3000); startThread(); }
  int folderCount() { const juce::ScopedLock l(cs); return (int) data.size(); }
  juce::String folderLabel(int i) { const juce::ScopedLock l(cs); if (i < 0 || i >= (int) data.size()) return {}; return data[(size_t) i].label + "  (" + juce::String(data[(size_t) i].files.size()) + ")"; }
  juce::String rootOf(int i) { const juce::ScopedLock l(cs); return (i >= 0 && i < (int) data.size()) ? data[(size_t) i].root : juce::String(); }
  int fileCount(int i) { const juce::ScopedLock l(cs); return (i >= 0 && i < (int) data.size()) ? data[(size_t) i].files.size() : 0; }
  juce::File fileAt(int f, int i) { const juce::ScopedLock l(cs); if (f < 0 || f >= (int) data.size()) return {}; auto& a = data[(size_t) f].files; return (i >= 0 && i < a.size()) ? a[i] : juce::File(); }
  int totalFiles() { const juce::ScopedLock l(cs); int n = 0; for (auto& d : data) n += d.files.size(); return n; }
  std::vector<juce::File> search(const juce::String& q, int maxHits) {
    std::vector<juce::File> r; const juce::ScopedLock l(cs);
    for (auto& fo : data) for (auto& f : fo.files) if (f.getFileName().containsIgnoreCase(q)) { r.push_back(f); if ((int) r.size() >= maxHits) return r; }
    return r; }
private:
  SampleLibrary() : juce::Thread("Fantasy sample scan") { load(); startThread(); }
  ~SampleLibrary() override { stopThread(4000); }
  static juce::File storeFile() { auto d = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("Fantasy"); d.createDirectory(); return d.getChildFile("folders.txt"); }
  void save() { const juce::ScopedLock l(cs); storeFile().replaceWithText(roots.joinIntoString("\n")); }
  void load() { const juce::ScopedLock l(cs); roots.addLines(storeFile().loadFileAsString()); roots.removeEmptyStrings(); roots.removeDuplicates(false); }
  void run() override {
    juce::StringArray rs; { const juce::ScopedLock l(cs); rs = roots; }
    std::vector<Folder> out;
    for (auto& rp : rs) {
      if (threadShouldExit()) return;
      juce::File root(rp); if (!root.isDirectory()) continue;        // an unplugged drive is skipped, and returns on rescan
      auto rn = root.getFileName(); if (rn.isEmpty()) rn = rp;
      std::map<juce::String, Folder> m;
      for (const auto& e : juce::RangedDirectoryIterator(root, true, "*.wav;*.ogg;*.mp3;*.flac;*.aif;*.aiff", juce::File::findFiles)) {
        if (threadShouldExit()) return;
        auto f = e.getFile(); auto rel = f.getParentDirectory().getRelativePathFrom(root).replaceCharacter('\\', '/');
        if (rel == ".") rel = {};
        auto& fo = m[rel]; if (fo.label.isEmpty()) { fo.label = rel.isEmpty() ? rn : rn + "/" + rel; fo.root = rp; }
        fo.files.add(f); }
      for (auto& kv : m) out.push_back(std::move(kv.second)); }
    { const juce::ScopedLock l(cs); data = std::move(out); }
    sendChangeMessage(); }
  juce::CriticalSection cs; juce::StringArray roots; std::vector<Folder> data;
};
