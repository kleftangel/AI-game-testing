// Mixes the recorded effects and engine loops; runs on its own thread.
#pragma once
#include <mutex>
#include "base.h"
#include "platform.h"
#include "tables.h"
struct Sound {
  std::vector<int16_t> pcm; std::mutex mu; struct Voice { const Clip *c = nullptr; double at = 0; float vol = 0, rate = 1; }; Voice v[24]; struct Loop { const Clip *c = nullptr; double at = 0; float vol = 0, rate = 1, tv = 0, tr = 1; }; Loop lp[5]; bool on = true, hush = true, ready = false; float master = 0; std::map<std::string, std::vector<const Clip *>> kinds; std::map<std::string, double> last;
  static Sound *self; static void mixCb(short *o, int n) { self->mix(o, n); }
  void init() { self = this; Bytes b = readFile(plData("sounds.bin")); pcm.resize(b.size() / 2); memcpy(pcm.data(), b.data(), pcm.size() * 2); static const char *L[] = {"wind", "skid", "burn", "engLo", "engHi"}; for (auto &c : CLIPS) { std::string k = c.name; bool loop = false; for (int i = 0; i < 5; i++) if (k == L[i]) { lp[i].c = &c; loop = true; } if (loop) continue; while (!k.empty() && isdigit(k.back())) k.pop_back(); kinds[k].push_back(&c); } ready = true; plAudio(mixCb); }
  void mix(short *o, int n) { std::lock_guard<std::mutex> g(mu); static std::vector<float> f; f.assign(n, 0); for (Loop &l : lp) { if (!l.c) continue; const int16_t *d = &pcm[l.c->off]; for (int i = 0; i < n; i++) { l.vol += (l.tv - l.vol) * .0008f; l.rate += (l.tr - l.rate) * .0008f; if (l.vol > .0002f) { int a = l.at; float t = l.at - a; f[i] += (d[a] + (d[a + 1 < l.c->len ? a + 1 : 0] - d[a]) * t) * l.vol; } l.at += l.rate; if (l.at >= l.c->len) l.at -= l.c->len; } }
    for (Voice &q : v) { if (!q.c) continue; const int16_t *d = &pcm[q.c->off]; for (int i = 0; i < n; i++) { int a = q.at; if (a + 1 >= q.c->len) { q.c = nullptr; break; } float t = q.at - a; f[i] += (d[a] + (d[a + 1] - d[a]) * t) * q.vol; q.at += q.rate; } }
    float want = on && !hush ? .8f : 0; for (int i = 0; i < n; i++) { master += (want - master) * .002f; float x = f[i] / 32768 * master; x = x / (1 + fabsf(x) * .35f); int s = clampv(x * 32767.f, -32767.f, 32767.f); o[i * 2] = o[i * 2 + 1] = s; } }
  void loop(int i, double vol, double rate = 1) { lp[i].tv = vol / .2 * lp[i].c->gain; lp[i].tr = rate; }
  void engine(double sp, double load, bool run, double skid, double fire) { if (!ready) return; std::lock_guard<std::mutex> g(mu); double gear = std::min(5., floor(sp / 9)), rpm = 38 + (sp - gear * 9) * 5.2 + gear * 9 + load * 14, r = rpm / 60, e = run ? .13 + load * .06 : 0, hi = std::min(1., (sp * 26 + load * 500) / 1700); loop(3, e * (1 - hi), r); loop(4, e * hi, r); loop(0, std::min(.16, sp * .0035)); loop(1, skid); loop(2, std::min(.3, fire * .1)); }
  void hit(const char *n, double ms, double k = 1, int i = -1, double rate = 1) { double t = plTime() * 1000; if (!ready || !on || hush) return; double &l = last[n]; if (l && t - l < ms) return; l = t; auto &c = kinds[n]; if (c.empty()) return; const Clip *q = c[i < 0 ? (int)(R() * c.size()) : i % c.size()]; std::lock_guard<std::mutex> g(mu); for (Voice &s : v) if (!s.c) { s.at = 0; s.vol = q->gain * k; s.rate = rate; s.c = q; return; } }
};
Sound *Sound::self = nullptr;
