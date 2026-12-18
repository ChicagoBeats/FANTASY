#pragma once
#include "Presets.h"
#include <vector>
// Offline-rendered physical models (same maths as the web version): plucked string and modal piano.
namespace fmodel {
constexpr double kPi = 3.14159265358979323846;
inline void normFade(std::vector<float>& o, float target, int fadeN) {
  float pk = 1e-6f; for (float v : o) pk = std::max(pk, std::abs(v));
  float g = target / pk; for (auto& v : o) v *= g;
  fadeN = std::min(fadeN, (int) o.size() / 4); for (int i = 0; i < fadeN; ++i) o[o.size() - 1 - (size_t) i] *= (float) i / (float) fadeN; }
inline std::vector<float> ksRender(float fr, float vel, float t60, float br, uint32_t seed, double sr) {
  double tot = sr / fr - .5; int L = std::max(2, (int) std::floor(tot)); double dl = tot - L, C = (1 - dl) / (1 + dl);
  int n = (int) (sr * std::min(5.f, t60 * 1.3f)); std::vector<float> o((size_t) n, 0.f), d((size_t) L, 0.f); fp::Rng r(seed);
  float lp = 0, bb = std::min(1.f, std::max(.1f, .25f + vel * .5f + br * .3f));
  for (int i = 0; i < L; ++i) { lp += bb * ((r.next() * 2 - 1) - lp); d[(size_t) i] = lp * 2; }
  double rho = std::pow(10.0, -3.0 / (fr * t60)); int idx = 0; double x1 = 0, y1 = 0;
  for (int i = 0; i < n; ++i) { float cur = d[(size_t) idx], nx = d[(size_t) ((idx + 1) % L)]; double s = .5 * (cur + nx) * rho, y = C * s + x1 - C * y1;
    x1 = s; y1 = y; d[(size_t) idx] = (float) y; o[(size_t) i] = cur; idx = (idx + 1) % L; }
  normFade(o, .8f, 800); return o; }
inline std::vector<float> pianoRender(int m, float vel, uint32_t seed, float dec, float br, double sr) {
  double f0 = 440.0 * std::pow(2.0, (m - 69) / 12.0); double mm = std::min(1.0, std::max(0.0, (m - 30) / 60.0));
  double dur = std::min(5.0, 2.2 + (1 - mm) * 2.8); int n = (int) (sr * dur); std::vector<float> o((size_t) n, 0.f); fp::Rng r((int64_t) seed * 7 + m);
  double T0 = (9 - 7.2 * mm) * (.5 + dec * 1.2), B = .00004 * std::pow(2.0, (m - 30) / 14.0);
  double pp = std::max(.9, 2.5 - 1.3 * vel + (.7 - br) * 1.6), sp = .08 + r.next() * .1;
  for (int k = 1; k <= 22; ++k) {
    double fk = f0 * k * std::sqrt(1 + B * k * k); if (fk > sr * .42) break;
    double rj = .75 + r.next() * .5, a = std::pow((double) k, -pp) * std::abs(std::sin(kPi * k * sp)) * rj;
    double tau = T0 / (1 + .45 * std::pow((double) k, 1.3)), c1 = std::exp(-1 / (sr * tau)), c2 = std::exp(-1 / (sr * tau * 4)); int nu = k <= 10 ? 2 : 1;
    for (int u = 0; u < nu; ++u) {
      double fd = fk * (1 + (nu == 2 ? (u ? 1 : -1) * .00035 : 0)), w = 2 * kPi * fd / sr, cw = std::cos(w), sw = std::sin(w), ph = r.next() * 6.283, aa = a / nu;
      double s = std::sin(ph), c = std::cos(ph), e1 = 1, e2 = 1;
      for (int i = 0; i < n; ++i) { o[(size_t) i] += (float) (aa * s * (.7 * e1 + .3 * e2)); double ns = s * cw + c * sw; c = c * cw - s * sw; s = ns; e1 *= c1; e2 *= c2; } } }
  int hn = (int) (sr * .012); for (int i = 0; i < hn; ++i) o[(size_t) i] += (r.next() * 2 - 1) * vel * .06f * (1 - (float) i / (float) hn);
  normFade(o, .85f, 1500); return o; }
}
