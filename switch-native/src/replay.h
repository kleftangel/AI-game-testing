// Run recorder: everything that moves is sampled over time, everything that happens is logged.
#pragma once
#include "base.h"
static struct { double t = -1; bool on = false; } clk; // -1 while waiting on the menu, then seconds since the start
struct Track { // position, optional quaternion, then plain values
  int n; std::vector<float> t, d; double skip = -1; int i = 0; Track(int k = 7) : n(k) {}
  int c() const { return t.size(); } void raw(double T, const float *v) { t.push_back(T); d.insert(d.end(), v, v + n); }
  void push(double T, const float *v) { int k = c(); if (k) { const float *l = &d[(k - 1) * n]; bool same = true; for (int j = 0; j < n; j++) if (fabsf(l[j] - v[j]) > 2e-4f) { same = false; break; } if (same) { skip = T; return; } if (skip >= 0) { std::vector<float> q(l, l + n); raw(skip, q.data()); skip = -1; } } raw(T, v); }
  static int seek(const std::vector<float> &T, double at, int &i) { int c = T.size(); if (i >= c) i = 0; if (!(T[i] <= at && (i + 1 >= c || T[i + 1] > at))) { int a = 0, b = c - 1; while (a < b) { int m = (a + b + 1) >> 1; if (T[m] <= at) a = m; else b = m - 1; } i = a; } return i; }
  void at(double T, float *o) { if (t.empty()) return; int k = seek(t, T, i), C = c(); const float *a = &d[k * n]; if (k + 1 >= C || t[k] > T) { memcpy(o, a, n * 4); return; } const float *b = a + n; double dt = t[k + 1] - t[k], u = dt > 0 ? (T - t[k]) / dt : 0; if (sqrt((b[0] - a[0]) * (b[0] - a[0]) + (b[1] - a[1]) * (b[1] - a[1]) + (b[2] - a[2]) * (b[2] - a[2])) > 90 * dt + 1.5) { memcpy(o, a, n * 4); return; } for (int j = 0; j < n; j++) o[j] = a[j] + (b[j] - a[j]) * u;
    double s = a[3] * b[3] + a[4] * b[4] + a[5] * b[5] + a[6] * b[6] < 0 ? -1 : 1, l = 0; for (int j = 3; j < 7; j++) { o[j] = a[j] * (1 - u) + b[j] * u * s; l += o[j] * o[j]; } l = 1 / (l > 0 ? sqrt(l) : 1); for (int j = 3; j < 7; j++) o[j] *= l; }
};
struct BodyTrack { // body points are kept as 1/8 mm steps from the hips
  std::vector<float> t, b; std::vector<int16_t> d; double skip = -1; int i = 0; bool settled = false;
  void push(double T, const float *p, bool still) { if (still && !t.empty()) { if (settled) { skip = T; return; } settled = true; } else settled = false; if (skip >= 0) { t.push_back(skip); size_t B = b.size(), D = d.size(); b.resize(B + 3); d.resize(D + 45); memcpy(&b[B], &b[B - 3], 12); memcpy(&d[D], &d[D - 45], 90); skip = -1; } t.push_back(T); for (int k = 0; k < 3; k++) b.push_back(p[6 + k]); for (int k = 0; k < 45; k++) d.push_back((int16_t)clampv((p[k] - p[6 + k % 3]) * 8000.f, -32767.f, 32767.f)); }
  void at(double T, float *p) { if (t.empty()) return; int a = Track::seek(t, T, i), j = a + 1 < (int)t.size() && t[a] <= T ? a + 1 : a; double dt = t[j] - t[a]; float u = dt > 0 ? (T - t[a]) / dt : 0; for (int k = 0; k < 45; k++) { int m = k % 3; float x = b[a * 3 + m] + d[a * 45 + k] / 8000.f, y = b[j * 3 + m] + d[j * 45 + k] / 8000.f; p[k] = x + (y - x) * u; } }
};
template <class T> static double whenOf(const T &x) { return x.t; } template <class T> static double whenOf(const std::shared_ptr<T> &x) { return x->t; }
template <class L> static int upto(const L &l, double t) { int a = 0, b = l.size(); while (a < b) { int m = (a + b) >> 1; if (whenOf(l[m]) <= t) a = m + 1; else b = m; } return a; }
