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
        spread = .4f, hum = 0, vin = .4f, rv = .3f, chor = 0; uint32_t seed = 3; };
constexpr float K = -1.f;
struct Fam { const char* name; int eng; int bc; const char* prefix; float atk, dec, sus, rel, spread, rv; int oct; float vin, hum, fa, chor; };
static const Fam FAMS[214] = {
 {"Electric Pianos",1,4,"Tine",0.f,.55f,.2f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"FM Bells & Mallets",2,4,"Chime",0.f,.7f,.05f,.5f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"FM Basses",3,1,"Digi",0.f,-1.f,-1.f,-1.f,-1.f,-1.f,-1,-1.f,-1.f,-1.f,-1.f},
 {"Additive Pads",4,3,"Spectra",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Gospel Organs",5,3,"Drawbar",0.f,.3f,.95f,.08f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"String Ensembles",6,5,"Ensemble",-1.f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Choirs & Vocal Pads",7,3,"Choir",-1.f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Wavetable Leads",8,2,"Wave",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Hybrid Keys",9,6,"Hybrid",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Neo-Soul Keys",1,4,"Soul",0.f,.7f,.4f,-1.f,-1.f,.3f,99,-1.f,-1.f,-1.f,.35f},
 {"Quiet Storm Pads",6,3,"Storm",.35f,-1.f,-1.f,-1.f,-1.f,.5f,99,-1.f,-1.f,-1.f,.3f},
 {"Lo-Fi Keys",1,4,"Dusty",-1.f,-1.f,.3f,-1.f,-1.f,-1.f,99,.9f,.6f,.4f,-1.f},
 {"EDM Supersaws",0,2,"Super",-1.f,-1.f,.9f,-1.f,1.f,-1.f,99,-1.f,.1f,-1.f,-1.f},
 {"House Stabs",9,0,"Stab",0.f,.3f,.1f,.2f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Warm Leads",8,2,"Warm",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.5f,-1.f,.55f,-1.f},
 {"Soul Brass & Winds",9,2,"Horn",.05f,-1.f,.6f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Trance Plucks",0,4,"Pulse",-1.f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Cinematic Textures",4,7,"Cine",-1.f,-1.f,-1.f,-1.f,-1.f,.6f,99,-1.f,-1.f,-1.f,-1.f},
 {"Vintage Analog Pads",0,3,"Analog",.3f,-1.f,-1.f,-1.f,.6f,-1.f,99,.7f,-1.f,.5f,-1.f},
 {"Vintage Analog Leads",0,2,"Vintage",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.7f,-1.f,.55f,-1.f},
 {"Classic Digital Synths",9,6,"Digital",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.1f,-1.f,.8f,-1.f},
 {"Retro Lo-Fi Tape",0,3,"Tape",-1.f,-1.f,-1.f,-1.f,-1.f,.4f,99,1.f,.8f,.35f,-1.f},
 {"Trap Soul Melodies",1,4,"Trap",-1.f,-1.f,.3f,-1.f,-1.f,.4f,99,.5f,-1.f,.45f,-1.f},
 {"Pop Electronic Keys",9,6,"Pop",-1.f,-1.f,-1.f,-1.f,.6f,-1.f,99,-1.f,-1.f,-1.f,.3f},
 {"Future Bass Chords",0,3,"Future",0.f,-1.f,.8f,-1.f,1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"EDM Plucks",0,4,"EDM",-1.f,.3f,0.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"EDM Festival Leads",8,2,"Festival",-1.f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,.8f,-1.f},
 {"Underground Experimental",8,7,"Underground",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,.8f,-1.f,-1.f},
 {"Hard Edge Sound Design",3,1,"Hard",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,1.f,-1.f,.9f,-1.f},
 {"Club House Chords",9,3,"House",0.f,-1.f,.6f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Deep House Keys",1,4,"Deep",-1.f,-1.f,.3f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.4f},
 {"UK Garage Stabs",9,0,"Garage",-1.f,.25f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Techno Stabs",0,0,"Techno",-1.f,.3f,.05f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.6f,-1.f},
 {"Ambient Dreams",4,3,"Dream",.7f,-1.f,-1.f,-1.f,-1.f,.7f,99,-1.f,-1.f,-1.f,-1.f},
 {"Organic Blends",8,5,"Organic",.2f,-1.f,-1.f,-1.f,.5f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Warm Tones",6,3,"Mellow",.4f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.3f,-1.f},
 {"Meditative Drones",4,7,"Drone",.9f,-1.f,1.f,.9f,-1.f,.6f,99,-1.f,-1.f,-1.f,-1.f},
 {"Live Keys Performance",1,4,"Live",-1.f,.8f,.5f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Vocal Soloists",7,2,"Voice",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.5f,-1.f},
 {"Choral Ensembles",7,5,"Choral",.4f,-1.f,-1.f,-1.f,1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Plucked Strings",9,4,"Strum",-1.f,.4f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.5f,-1.f},
 {"Harp & Mallets",2,4,"Harp",-1.f,.8f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Brass Sections",9,2,"Brass",.08f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Woodwind Solos",7,2,"Wind",.12f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Flutes & Pipes",4,2,"Flute",.1f,-1.f,-1.f,-1.f,.2f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Sound FX Textures",8,7,"FX",.5f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Quiet Storm Keys",1,4,"Midnight",-1.f,-1.f,.4f,-1.f,-1.f,.5f,99,-1.f,-1.f,-1.f,.45f},
 {"Funk Keys & Synths",9,4,"Funk",-1.f,.25f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Jazz Chord Keys",1,4,"Jazz",-1.f,-1.f,.35f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.2f},
 {"Synthwave Retro",0,3,"Synthwave",-1.f,-1.f,-1.f,-1.f,.9f,.4f,99,-1.f,-1.f,-1.f,-1.f},
 {"Cinematic Epic Pads",6,3,"Epic",.6f,-1.f,-1.f,-1.f,-1.f,.7f,99,-1.f,-1.f,-1.f,-1.f},
 {"Sine Leads & Pads",0,2,"Sine",-1.f,-1.f,-1.f,-1.f,.3f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Glide Leads",0,2,"Glide",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.6f,-1.f},
 {"808 Sub Basses",3,1,"Sub",0.f,.8f,.7f,-1.f,-1.f,-1.f,-2,-1.f,-1.f,.4f,-1.f},
 {"8-Bit Chiptune",0,6,"Chip",-1.f,-1.f,.7f,-1.f,0.f,-1.f,99,0.f,-1.f,-1.f,-1.f},
 {"Warm Tine Keys",1,4,"Mellow",-1.f,-1.f,.3f,-1.f,-1.f,-1.f,99,.4f,-1.f,-1.f,.35f},
 {"Reed Electric Pianos",1,4,"Reed",-1.f,.4f,.15f,-1.f,-1.f,-1.f,99,.6f,-1.f,.6f,-1.f},
 {"Funky Clav Keys",9,4,"Clav",-1.f,.2f,.05f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.7f,-1.f},
 {"Lo-Fi Vinyl Keys",1,4,"Vinyl",-1.f,-1.f,.3f,-1.f,-1.f,-1.f,99,1.f,.9f,.3f,-1.f},
 {"Lo-Fi Thin Pads",6,3,"Thin",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.9f,.7f,.25f,-1.f},
 {"Gospel Warm Pads",6,3,"Gospel",.3f,-1.f,-1.f,-1.f,.8f,.4f,99,-1.f,-1.f,-1.f,-1.f},
 {"Gospel Piano Layers",1,4,"Chapel",-1.f,.7f,.45f,-1.f,-1.f,.4f,99,-1.f,-1.f,-1.f,-1.f},
 {"Glassy Digital Bells",2,3,"Glassy",.1f,.8f,.2f,-1.f,-1.f,.5f,99,-1.f,-1.f,-1.f,-1.f},
 {"Supersaw Pads",0,3,"Saw Wall",.25f,-1.f,-1.f,-1.f,1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Mono Synth Basses",0,1,"Mono",-1.f,-1.f,.8f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.5f,-1.f},
 {"Formant Textures",7,7,"Formant",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,.5f,-1.f,-1.f},
 {"Dual Layer Stacks",9,6,"Stack",-1.f,-1.f,-1.f,-1.f,.8f,.4f,99,-1.f,-1.f,-1.f,.3f},
 {"Orchestral Strings",6,5,"Orch",.3f,-1.f,-1.f,-1.f,.8f,.4f,99,-1.f,-1.f,-1.f,-1.f},
 {"Synth Brass Stabs",9,2,"Stab Brass",.02f,.3f,.4f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Wavetable Evolutions",8,3,"Morph",.4f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Plucked FM Tones",3,4,"Pluck FM",-1.f,.25f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Arpeggio Seeds",0,0,"Arp",-1.f,.2f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Tremolo Phaser Keys",1,4,"Trem",-1.f,-1.f,.35f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.5f},
 {"Layered Digital Workstation",9,6,"Workstation",-1.f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,.3f},
 {"Filter Sweep Synths",0,6,"Sweep",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.4f,-1.f},
 {"Four-Op FM Keys",1,4,"Four Op",-1.f,.5f,.25f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Four-Op FM Basses",3,1,"FM Four",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Stacked FM Rack Pads",2,3,"Rack FM",.1f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Sampled Performance Pianos",9,4,"Concert",-1.f,.8f,.5f,-1.f,-1.f,.3f,99,-1.f,-1.f,-1.f,-1.f},
 {"Digital Electric Pianos",1,4,"Digital EP",0.f,-1.f,.3f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.4f},
 {"Analog Rack Pads",0,3,"Rack Pad",.3f,-1.f,-1.f,-1.f,.9f,-1.f,99,.7f,-1.f,.45f,-1.f},
 {"Super Analog Basses",0,1,"Super Bass",-1.f,-1.f,.8f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.45f,-1.f},
 {"DCO Brass Leads",0,2,"DCO",-1.f,-1.f,-1.f,-1.f,.5f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Chorus Polysynth Pads",0,3,"Poly",.25f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,.5f},
 {"Mono Synth Leads",0,2,"Mono Lead",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.6f,-1.f},
 {"Circuit Modeled Synths",8,6,"Circuit",-1.f,-1.f,-1.f,-1.f,.6f,-1.f,99,.5f,-1.f,-1.f,-1.f},
 {"PCM Retro Keys",9,4,"PCM",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.3f,-1.f,.7f,-1.f},
 {"Expressive Analog Pads",0,3,"Ribbon",.2f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Early Analog Mono",0,2,"Early",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.8f,-1.f,-1.f,-1.f},
 {"Acid Bass Lines",0,1,"Acid",-1.f,-1.f,.5f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.35f,-1.f},
 {"Vocoder Choirs",7,3,"Vocoder",.2f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"String Machines",6,5,"Machine",.25f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.6f},
 {"Dance Synth Hooks",0,2,"Hook",-1.f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Hyperpop Leads",0,2,"Hyper",-1.f,-1.f,-1.f,-1.f,.9f,-1.f,99,.9f,-1.f,-1.f,-1.f},
 {"Dream Pop Pads",6,3,"Dream Pop",.5f,-1.f,-1.f,-1.f,-1.f,.7f,99,-1.f,-1.f,-1.f,.5f},
 {"K-Pop Hooks",9,2,"K Hook",-1.f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"J-Pop Bells",2,4,"J Bell",-1.f,.5f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Disco Strings",6,5,"Disco",.1f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.4f},
 {"Latin Pop Keys",1,4,"Latin",-1.f,.4f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Afropop Plucks",2,4,"Afro Pluck",-1.f,.25f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Tine Electric Pianos",1,4,"Tine Mk",0.f,-1.f,.3f,-1.f,-1.f,-1.f,99,.3f,-1.f,-1.f,.3f},
 {"Gritty Reed Pianos",1,4,"Bark",-1.f,.35f,.2f,-1.f,-1.f,-1.f,99,.8f,-1.f,.55f,-1.f},
 {"Funk Clav Stabs",9,4,"Funk Clav",0.f,.18f,.05f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.75f,-1.f},
 {"Tonewheel Organs",5,3,"Tonewheel",0.f,-1.f,.95f,.1f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.4f},
 {"Rotary Gospel Organs",5,3,"Rotary",-1.f,-1.f,.95f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,.6f},
 {"Electric Grand Pianos",9,4,"E Grand",-1.f,.75f,.4f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Grand Pianos",9,4,"Grand",0.f,.9f,.35f,-1.f,-1.f,.35f,99,-1.f,-1.f,-1.f,-1.f},
 {"Clean Electric Guitars",9,4,"Clean Gtr",-1.f,.4f,.25f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.6f,.3f},
 {"Driven Electric Guitars",0,2,"Drive Gtr",-1.f,-1.f,.7f,-1.f,-1.f,-1.f,99,.9f,-1.f,.5f,-1.f},
 {"Electric Basses",3,1,"Finger Bass",0.f,.5f,.5f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.4f,-1.f},
 {"Steel String Guitars",9,4,"Steel",-1.f,.5f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Nylon Guitars",1,4,"Nylon",-1.f,.5f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.4f,-1.f},
 {"Violins",6,5,"Violin",.12f,-1.f,-1.f,-1.f,.4f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Cellos & Basses",6,5,"Cello",.15f,-1.f,-1.f,-1.f,-1.f,-1.f,-1,-1.f,-1.f,-1.f,-1.f},
 {"Chamber Strings",6,5,"Chamber",.1f,-1.f,-1.f,-1.f,.5f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Trumpets",9,2,"Trumpet",.04f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Trombones",9,1,"Trombone",.06f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Saxophones",7,2,"Sax",.06f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.6f,-1.f},
 {"French Horns",9,3,"Horn Pad",.15f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.4f,-1.f},
 {"Strings Vibrato",6,5,"Vibrato",.2f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Strings Spiccato",9,5,"Spiccato",0.f,.2f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Strings Pizzicato",9,4,"Pizzicato",-1.f,.25f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Strings Tremolo",6,5,"Tremolo",.1f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.5f},
 {"Oboes & Clarinets",7,2,"Reed Wind",.08f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Bassoons & English Horn",7,1,"Low Wind",.1f,-1.f,-1.f,-1.f,-1.f,-1.f,-1,-1.f,-1.f,-1.f,-1.f},
 {"Piccolo & Flutes",4,2,"Piccolo",.08f,-1.f,-1.f,-1.f,-1.f,-1.f,1,-1.f,-1.f,-1.f,-1.f},
 {"Harpsichord & Baroque Keys",9,4,"Baroque",0.f,.4f,.05f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Celesta & Glockenspiel",2,4,"Celesta",-1.f,.8f,0.f,-1.f,-1.f,-1.f,1,-1.f,-1.f,-1.f,-1.f},
 {"Pipe Organs",5,3,"Cathedral",.05f,-1.f,1.f,-1.f,-1.f,.7f,99,-1.f,-1.f,-1.f,-1.f},
 {"Baroque Ensembles",9,5,"Baroque Ens",-1.f,.3f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Classical Chamber Winds",7,5,"Classical",.1f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Romantic Swells",6,3,"Romantic",.5f,-1.f,-1.f,-1.f,-1.f,.5f,99,-1.f,-1.f,-1.f,-1.f},
 {"Minimalist Ostinatos",9,0,"Minimal",-1.f,.25f,0.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Film Score Strings",6,5,"Score",.3f,-1.f,-1.f,-1.f,-1.f,.6f,99,-1.f,-1.f,-1.f,-1.f},
 {"Epic Trailer Brass",9,2,"Trailer",.03f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Epic Choirs",7,5,"Epic Choir",.4f,-1.f,-1.f,-1.f,1.f,.7f,99,-1.f,-1.f,-1.f,-1.f},
 {"Hybrid Orchestral Synths",8,6,"Hybrid Orch",-1.f,-1.f,-1.f,-1.f,.8f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Orchestral Hip-Hop Strings",6,5,"Cinema Hop",.15f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.5f,-1.f,-1.f,-1.f},
 {"Delta Slide Leads",9,2,"Delta",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.7f,-1.f,-1.f,-1.f},
 {"Harmonica Blues Leads",7,2,"Harp Blues",.04f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.8f,-1.f,-1.f,-1.f},
 {"Boogie Woogie Pianos",9,4,"Boogie",-1.f,.5f,.2f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Blues Rock Guitars",0,2,"Blues Rock",-1.f,-1.f,.8f,-1.f,-1.f,-1.f,99,1.f,-1.f,-1.f,-1.f},
 {"Jump Blues Horns",9,2,"Jump",.03f,-1.f,.5f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Jazz Blues Keys",1,4,"Jazz Blues",-1.f,-1.f,.35f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Gospel Blues Organs",5,3,"Church",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Motown Pop Soul Keys",9,4,"Motor City",-1.f,.5f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Memphis Soul Organs",5,3,"Memphis",-1.f,-1.f,.85f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Philly Soul Strings",6,5,"Philly",.25f,-1.f,-1.f,-1.f,.9f,.45f,99,-1.f,-1.f,-1.f,-1.f},
 {"Deep Soul Keys",9,4,"Deep South",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.6f,-1.f,-1.f,-1.f},
 {"Northern Soul Stabs",9,0,"Northern",-1.f,.2f,.1f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Psychedelic Soul Guitars",0,2,"Psych Soul",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,.8f,-1.f,-1.f,-1.f},
 {"Retro Soul Keys",1,4,"Retro Soul",-1.f,-1.f,.3f,-1.f,-1.f,-1.f,99,.7f,-1.f,-1.f,-1.f},
 {"Cinematic Soul Pads",6,3,"Cinema Soul",.5f,-1.f,-1.f,-1.f,-1.f,.6f,99,-1.f,-1.f,-1.f,-1.f},
 {"Soul Jazz Organs",5,3,"Soul Jazz",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Country Soul Keys",9,4,"Country Soul",-1.f,.5f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Latin Soul Keys",9,4,"Boogaloo",-1.f,.3f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"British Soul Synths",0,6,"Brit Soul",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,99,-1.f,-1.f,-1.f,.4f},
 {"Concert Grand Modeled",12,4,"Concert Model",0.f,.7f,.9f,.4f,.2f,.3f,99,-1.f,.2f,.7f,-1.f},
 {"Felt Piano Intimate",12,4,"Felt",0.f,.6f,.9f,.5f,-1.f,.4f,99,-1.f,.3f,.3f,-1.f},
 {"Bright Studio Pianos",12,4,"Studio Keys",0.f,-1.f,.9f,.3f,-1.f,.2f,99,-1.f,-1.f,.9f,-1.f},
 {"Upright Honky Pianos",12,4,"Honky",0.f,-1.f,.85f,-1.f,-1.f,-1.f,99,.7f,.9f,.6f,-1.f},
 {"Collector Electric Grands",12,4,"Collector",0.f,.5f,.8f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.55f,.3f},
 {"Particle Ambient Pianos",12,3,"Particle",.2f,-1.f,1.f,.7f,-1.f,.8f,99,-1.f,-1.f,.5f,-1.f},
 {"Cinematic Pianos",12,4,"Cine Piano",0.f,-1.f,.9f,.6f,-1.f,.6f,99,-1.f,-1.f,.5f,-1.f},
 {"Studio Electric Basses",11,1,"Studio Bass",0.f,.6f,.9f,.15f,-1.f,-1.f,-1,-1.f,-1.f,.45f,-1.f},
 {"Five String Low B Basses",11,1,"Low B",0.f,.7f,.9f,.2f,-1.f,-1.f,-2,-1.f,-1.f,.35f,-1.f},
 {"Flatwound Worship Basses",11,1,"Flatwound",0.f,.8f,.9f,-1.f,-1.f,-1.f,-1,-1.f,-1.f,.25f,-1.f},
 {"Acoustic Guitar Models",11,4,"Acoustic",0.f,.5f,.9f,.3f,-1.f,-1.f,99,-1.f,-1.f,.65f,-1.f},
 {"Nylon & Harp Strings",11,4,"Harp String",0.f,.8f,.9f,-1.f,-1.f,.4f,99,-1.f,-1.f,.5f,-1.f},
 {"Clean Twang Guitars",11,4,"Twang",0.f,.45f,.9f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.75f,.3f},
 {"Sub Drops",13,1,"Drop",0.f,.9f,.8f,.6f,-1.f,.4f,-2,-1.f,-1.f,-1.f,-1.f},
 {"Cinematic Booms",13,7,"Boom",0.f,-1.f,.4f,.8f,-1.f,.7f,-2,.9f,-1.f,-1.f,-1.f},
 {"Trailer Hits",13,7,"Hit",0.f,.7f,.3f,-1.f,-1.f,.6f,-1,1.f,-1.f,-1.f,-1.f},
 {"Braaam Brass Bass",15,1,"Braaam",.04f,-1.f,.9f,.4f,-1.f,-1.f,-1,.9f,-1.f,.5f,-1.f},
 {"Reese Basses",14,1,"Reese",.02f,-1.f,.9f,-1.f,-1.f,-1.f,-1,.5f,-1.f,.3f,-1.f},
 {"Dark Reese Drones",14,7,"Dark Reese",.4f,-1.f,1.f,-1.f,-1.f,.5f,-1,-1.f,-1.f,.22f,-1.f},
 {"Sub Drones",17,7,"Sub Drone",.5f,-1.f,1.f,.8f,-1.f,.5f,-2,-1.f,-1.f,-1.f,-1.f},
 {"Foghorn Basses",16,1,"Foghorn",-1.f,-1.f,.7f,.5f,-1.f,.5f,-1,.8f,-1.f,-1.f,-1.f},
 {"Vintage Mono Basses",0,1,"Analog Bass",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,99,.6f,-1.f,.35f,-1.f},
 {"Dark Pulse Basses",0,1,"Pulse Bass",0.f,.25f,.2f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.3f,-1.f},
 {"Gospel Altar Basses",3,1,"Altar Bass",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,-1,-1.f,-1.f,.3f,-1.f},
 {"Worship Sub Octave Basses",0,1,"Worship Sub",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,-2,-1.f,-1.f,.3f,-1.f},
 {"Horror Game Drones",17,7,"Survival",.6f,-1.f,-1.f,-1.f,-1.f,.7f,99,-1.f,-1.f,-1.f,-1.f},
 {"Eighties Analog Basses",0,1,"Eighties",-1.f,-1.f,-1.f,-1.f,.7f,-1.f,99,.7f,-1.f,.4f,.4f},
 {"Organ Pedal Basses",5,1,"Pedal",.03f,-1.f,1.f,-1.f,-1.f,.6f,-2,-1.f,-1.f,-1.f,-1.f},
 {"Bowed Bass Textures",6,7,"Bowed",.5f,-1.f,-1.f,-1.f,-1.f,.6f,-1,-1.f,-1.f,-1.f,-1.f},
 {"Granular Formant Basses",7,1,"Formant Bass",-1.f,-1.f,-1.f,-1.f,-1.f,-1.f,-1,-1.f,.6f,-1.f,-1.f},
 {"Poly Voice Pads",0,3,"Poly V",.3f,-1.f,-1.f,-1.f,.8f,-1.f,99,.6f,-1.f,.5f,.2f},
 {"Poly Analog Brass",0,2,"Poly Brass",.05f,-1.f,-1.f,-1.f,.7f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"Unison Mono Leads",0,2,"Unison",-1.f,-1.f,-1.f,-1.f,1.f,-1.f,99,-1.f,-1.f,-1.f,-1.f},
 {"R&B Magic Keys",1,4,"Magic Keys",0.f,.55f,.35f,-1.f,-1.f,.35f,99,.45f,-1.f,.4f,.4f},
 {"R&B Magic Pads",6,3,"Magic Pad",.35f,-1.f,-1.f,-1.f,.7f,.45f,99,.5f,-1.f,.3f,.5f},
 {"R&B Magic Leads",0,2,"Magic Lead",-1.f,-1.f,-1.f,-1.f,.3f,.3f,99,.5f,-1.f,.5f,-1.f},
 {"R&B Magic Basses",3,1,"Magic Bass",-1.f,-1.f,.9f,-1.f,-1.f,-1.f,-1,.5f,-1.f,.3f,-1.f},
 {"R&B Magic Strings",6,5,"Magic Strings",.3f,-1.f,-1.f,-1.f,.8f,.4f,99,-1.f,-1.f,-1.f,.5f},
 {"R&B Magic Plucks",2,4,"Magic Pluck",-1.f,.35f,.05f,-1.f,-1.f,.35f,99,-1.f,-1.f,.55f,-1.f},
 {"R&B Magic Brass Stabs",9,2,"Magic Stab",-1.f,.3f,.3f,-1.f,-1.f,-1.f,99,-1.f,-1.f,.5f,-1.f},
 {"R&B Magic Lo-Fi Chords",1,3,"Magic Lo-Fi",-1.f,-1.f,.5f,-1.f,-1.f,.4f,99,1.f,.7f,.3f,.4f},
 {"R&B Magic Vocal Pads",7,3,"Magic Voice",.35f,-1.f,-1.f,-1.f,.8f,.5f,99,-1.f,-1.f,-1.f,-1.f},
 {"Chorus Ensemble Pads",0,3,"Ensemble Pad",.25f,-1.f,-1.f,-1.f,.9f,-1.f,99,-1.f,-1.f,-1.f,.9f},
 {"Hardware Basses Mix-Ready",0,1,"HW Bass",-1.f,-1.f,.9f,-1.f,-1.f,.3f,99,.5f,-1.f,.4f,.3f},
 {"Hardware Leads Mix-Ready",0,2,"HW Lead",-1.f,-1.f,-1.f,-1.f,.4f,.3f,99,.5f,-1.f,.6f,.3f},
 {"Hardware Pads Mix-Ready",0,3,"HW Pad",.3f,-1.f,-1.f,-1.f,.8f,.3f,99,.5f,-1.f,.5f,.3f},
 {"Hardware Plucks Mix-Ready",0,4,"HW Pluck",-1.f,.3f,0.f,-1.f,-1.f,.3f,99,-1.f,-1.f,.6f,.3f},
 {"Hardware Arps Mix-Ready",0,0,"HW Arp",-1.f,.2f,0.f,-1.f,-1.f,.3f,99,-1.f,-1.f,.65f,.3f},
 {"Hardware Chords Mix-Ready",9,6,"HW Chord",.05f,-1.f,.7f,-1.f,.7f,.3f,99,-1.f,-1.f,-1.f,.3f},
 {"Hardware Acoustic Mix-Ready",9,4,"HW Acoustic",-1.f,.5f,.15f,-1.f,-1.f,.3f,99,-1.f,-1.f,.6f,.3f},
 {"Hardware Basses Raw",0,1,"Raw Bass",-1.f,-1.f,.9f,-1.f,-1.f,0.f,99,.2f,-1.f,.4f,0.f},
 {"Hardware Leads Raw",0,2,"Raw Lead",-1.f,-1.f,-1.f,-1.f,.4f,0.f,99,.2f,-1.f,.6f,0.f},
 {"Hardware Pads Raw",0,3,"Raw Pad",.3f,-1.f,-1.f,-1.f,.8f,0.f,99,.2f,-1.f,.5f,0.f},
 {"Hardware Plucks Raw",0,4,"Raw Pluck",-1.f,.3f,0.f,-1.f,-1.f,0.f,99,.2f,-1.f,.6f,0.f},
 {"Hardware Arps Raw",0,0,"Raw Arp",-1.f,.2f,0.f,-1.f,-1.f,0.f,99,.2f,-1.f,.65f,0.f},
 {"Hardware Chords Raw",9,6,"Raw Chord",.05f,-1.f,.7f,-1.f,.7f,0.f,99,.2f,-1.f,-1.f,0.f},
 {"Hardware Acoustic Raw",9,4,"Raw Acoustic",-1.f,.5f,.15f,-1.f,-1.f,0.f,99,.2f,-1.f,.6f,0.f}};
static const char* CLASSIC[8] = {"Arp & Sequences","Basses","Leads","Pads","Plucks","Strings","Synths","Textures"};
static const char* AD[40] = {"Velvet","Neon","Rusty","Glass","Hollow","Frozen","Burning","Silent","Electric","Dusty","Golden","Dark","Lunar","Solar","Broken","Liquid","Cosmic","Gritty","Tender","Wild","Ancient","Crystal","Smoky","Warped","Faded","Heavy","Shiny","Distant","Fuzzy","Bright","Midnight","Savage","Silver","Cobalt","Amber","Drifting","Hazy","Iron","Sweet","Haunted"};
static const char* NO[40] = {"Pulse","Tide","Ghost","Engine","Bloom","Signal","Echo","Storm","Choir","Wire","Horizon","Voltage","Ember","Orbit","Cascade","Shadow","Machine","Halo","Thunder","Mirage","Drone","Vapor","Aurora","Circuit","Rumble","Whisper","Prism","Harbor","Canyon","Zephyr","Static","Monolith","Lantern","Nebula","Riot","Fable","Glitch","Temple","Comet","Sunrise"};
inline int numCats() { return 222; }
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
  x(); x(); { float cm = x() < .4f ? x() * .5f : 0.f; o.chor = cm; }   // rvDec, rvType, chorus
  o.seed = (uint32_t) i; return o; }
inline Preset gen(int64_t id) {
  if (id < BIG) return genBase(id);
  int64_t j = id - BIG; int fi = (int) (j / PER); int64_t k = j % PER; const Fam& f = FAMS[fi];
  Preset o = genBase(f.bc + 8 * (k + (int64_t) fi * PER)); o.eng = f.eng;
  if (f.atk >= 0) o.atk = f.atk; if (f.dec >= 0) o.dec = f.dec; if (f.sus >= 0) o.sus = f.sus;
  if (f.rel >= 0) o.rel = f.rel; if (f.spread >= 0) o.spread = f.spread; if (f.rv >= 0) o.rv = f.rv;
  if (f.oct != 99) o.oct = f.oct; if (f.vin >= 0) o.vin = f.vin; if (f.hum >= 0) o.hum = f.hum; if (f.fa >= 0) o.fa = f.fa; if (f.chor >= 0) o.chor = f.chor; o.seed = (uint32_t) id; return o; }
inline std::string nameOf(int64_t id) {
  std::string pre; int64_t k;
  if (id >= BIG) { int64_t j = id - BIG; pre = std::string(FAMS[j / PER].prefix) + " "; k = j % PER; } else k = id >> 3;
  std::string s = pre + AD[k % 40] + " " + NO[(k / 40) % 40]; if (k >= 1600) s += " " + std::to_string(k / 1600 + 1); return s; }
}
