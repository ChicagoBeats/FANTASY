#pragma once
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <string>
// Same recipe as the web version: 8 classic categories + 18 families, 500,000 presets each = 13,000,000
namespace fp {
constexpr int64_t PER = 500000, BIG = 100000000;
struct Rng { uint32_t s; explicit Rng(int64_t seed) : s((uint32_t) seed) {}
  float next() { s += 0x6D2B79F5u; uint32_t t = s; t = (t ^ (t >> 15)) * (t | 1u);
    t = (t + ((t ^ (t >> 7)) * (t | 61u))) ^ t; return (float) ((double) (t ^ (t >> 14)) / 4294967296.0); } };
struct Preset { int eng = 0, wave = 0, oct = 0;
  float fa = .7f, fb = .2f, res = .2f, fcut = .5f, fenv = .3f, atk = 0, dec = .4f, sus = .7f, rel = .3f,
        spread = .4f, hum = 0, vin = .4f, rv = .3f; uint32_t seed = 3; };
constexpr float K = -1.f;
struct Fam { const char* name; int eng; int bc; const char* prefix; float atk, dec, sus, rel, spread, rv; int oct; };
static const Fam FAMS[18] = {
 {"Electric Pianos",1,4,"Tine",0,.55f,.2f,K,K,K,99},{"FM Bells & Mallets",2,4,"Chime",0,.7f,.05f,.5f,K,K,99},
 {"FM Basses",3,1,"Digi",0,K,K,K,K,K,-1},{"Additive Pads",4,3,"Spectra",K,K,K,K,K,K,99},
 {"Gospel Organs",5,3,"Drawbar",0,.3f,.95f,.08f,K,K,99},{"String Ensembles",6,5,"Ensemble",K,K,K,K,.9f,K,99},
 {"Choirs & Vocal Pads",7,3,"Choir",K,K,K,K,.7f,K,99},{"Wavetable Leads",8,2,"Wave",K,K,K,K,K,K,99},
 {"Hybrid Keys",9,6,"Hybrid",K,K,K,K,K,K,99},{"Neo-Soul Keys",1,4,"Soul",0,.7f,.4f,K,K,.3f,99},
 {"Quiet Storm Pads",6,3,"Storm",.35f,K,K,K,K,.5f,99},{"Lo-Fi Keys",1,4,"Dusty",K,K,.3f,K,K,K,99},
 {"EDM Supersaws",0,2,"Super",K,K,.9f,K,1.f,K,99},{"House Stabs",9,0,"Stab",0,.3f,.1f,.2f,K,K,99},
 {"Warm Leads",8,2,"Warm",K,K,K,K,K,K,99},{"Soul Brass & Winds",9,2,"Horn",.05f,K,.6f,K,K,K,99},
 {"Trance Plucks",0,4,"Pulse",K,K,K,K,.7f,K,99},{"Cinematic Textures",4,7,"Cine",K,K,K,K,K,.6f,99}};
static const char* CLASSIC[8] = {"Arp & Sequences","Basses","Leads","Pads","Plucks","Strings","Synths","Textures"};
static const char* AD[40] = {"Velvet","Neon","Rusty","Glass","Hollow","Frozen","Burning","Silent","Electric","Dusty","Golden","Dark","Lunar","Solar","Broken","Liquid","Cosmic","Gritty","Tender","Wild","Ancient","Crystal","Smoky","Warped","Faded","Heavy","Shiny","Distant","Fuzzy","Bright","Midnight","Savage","Silver","Cobalt","Amber","Drifting","Hazy","Iron","Sweet","Haunted"};
static const char* NO[40] = {"Pulse","Tide","Ghost","Engine","Bloom","Signal","Echo","Storm","Choir","Wire","Horizon","Voltage","Ember","Orbit","Cascade","Shadow","Machine","Halo","Thunder","Mirage","Drone","Vapor","Aurora","Circuit","Rumble","Whisper","Prism","Harbor","Canyon","Zephyr","Static","Monolith","Lantern","Nebula","Riot","Fable","Glitch","Temple","Comet","Sunrise"};
inline int numCats() { return 26; }
inline const char* catName(int c) { return c < 8 ? CLASSIC[c] : FAMS[c - 8].name; }
inline int64_t idOf(int c, int64_t k) { return c < 8 ? c + 8 * k : BIG + (int64_t) (c - 8) * PER + k; }
inline Preset genBase(int64_t i) {
  Rng r(i * 7919 + 17); auto x = [&] { return r.next(); }; int c = (int) (i % 8);
  static const float SL[8] = {0,0,0,.7f,0,.6f,.1f,.7f}, SH[8] = {.4f,.2f,.1f,0,.9f,0,.3f,0};
  float slow = SL[c], sh = SH[c]; Preset o;
  o.wave = (int) (x() * 4); x();                       // wave, wave2
  float so; if (c == 1) so = .25f; else { float a = x() < .15f ? .25f : 0.f; float b = x() < .1f ? .25f : 0.f; so = .5f + a - b; }
  o.oct = (int) std::lround((so - .5f) * 4);
  o.fa = .25f + x() * .7f; o.fb = x() * .35f; o.res = x() * .6f; o.fcut = .3f + x() * .7f; o.fenv = x() * .9f;
  for (int j = 0; j < 4; ++j) x();                     // fAtk fDec fSus fRel
  o.atk = slow * (.4f + x() * .6f); o.dec = std::max(.05f, .2f + x() * .6f - sh * .5f);
  o.sus = sh > .3f ? x() * .15f : .5f + x() * .5f; o.rel = .1f + x() * .5f * (1 - sh);
  x(); o.spread = x() * .9f;                           // spike, spread
  o.hum = x() * .5f; o.vin = x() * .8f;
  if (c == 1 || c == 2) x();                           // glide
  x(); x(); x();                                       // smooth colour shatter
  if (x() < .3f) x();                                  // pmod
  x(); x(); x(); x(); x();                             // dlOn dlMix dlTime dlFb dlType
  o.rv = .1f + x() * (c == 3 || c == 7 ? .6f : .35f);
  o.seed = (uint32_t) i; return o; }
inline Preset gen(int64_t id) {
  if (id < BIG) return genBase(id);
  int64_t j = id - BIG; int fi = (int) (j / PER); int64_t k = j % PER; const Fam& f = FAMS[fi];
  Preset o = genBase(f.bc + 8 * (k + (int64_t) fi * PER)); o.eng = f.eng;
  if (f.atk >= 0) o.atk = f.atk; if (f.dec >= 0) o.dec = f.dec; if (f.sus >= 0) o.sus = f.sus;
  if (f.rel >= 0) o.rel = f.rel; if (f.spread >= 0) o.spread = f.spread; if (f.rv >= 0) o.rv = f.rv;
  if (f.oct != 99) o.oct = f.oct; o.seed = (uint32_t) id; return o; }
inline std::string nameOf(int64_t id) {
  std::string pre; int64_t k;
  if (id >= BIG) { int64_t j = id - BIG; pre = std::string(FAMS[j / PER].prefix) + " "; k = j % PER; } else k = id >> 3;
  std::string s = pre + AD[k % 40] + " " + NO[(k / 40) % 40]; if (k >= 1600) s += " " + std::to_string(k / 1600 + 1); return s; }
}
