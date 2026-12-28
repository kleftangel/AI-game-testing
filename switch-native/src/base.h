// Maths, random numbers and file unpacking.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>
typedef uint8_t u8_; typedef uint32_t u32_;
static const double PI = 3.14159265358979323846;
static uint64_t rngState = 0x9E3779B97F4A7C15ull;
static inline double R() { rngState ^= rngState << 13; rngState ^= rngState >> 7; rngState ^= rngState << 17; return (double)(rngState >> 11) * (1.0 / 9007199254740992.0); }
static inline double rnd(double a, double b) { return a + R() * (b - a); }
template <class T> static inline T clampv(T x, T a, T b) { return x < a ? a : x > b ? b : x; }
static inline double clamp(double x, double a, double b) { return x < a ? a : x > b ? b : x; }
static inline double sgn(double v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
static inline double sgn1(double v) { return v < 0 ? -1 : 1; }
static inline double wrapA(double d) { return atan2(sin(d), cos(d)); }
static std::string fmt(const char *f, ...) { char b[512]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); return b; }

struct Quat;
struct V3 {
  double x = 0, y = 0, z = 0;
  V3() {} V3(double a, double b, double c) : x(a), y(b), z(c) {}
  V3 operator+(const V3 &o) const { return {x + o.x, y + o.y, z + o.z}; } V3 operator-(const V3 &o) const { return {x - o.x, y - o.y, z - o.z}; } V3 operator*(double s) const { return {x * s, y * s, z * s}; } V3 operator-() const { return {-x, -y, -z}; }
  V3 &operator+=(const V3 &o) { x += o.x; y += o.y; z += o.z; return *this; } V3 &operator-=(const V3 &o) { x -= o.x; y -= o.y; z -= o.z; return *this; } V3 &operator*=(double s) { x *= s; y *= s; z *= s; return *this; }
  double dot(const V3 &o) const { return x * o.x + y * o.y + z * o.z; } double len2() const { return dot(*this); } double len() const { return sqrt(len2()); } double dist(const V3 &o) const { return (*this - o).len(); }
  V3 norm() const { double l = len(); return *this * (1 / (l ? l : 1)); } V3 cross(const V3 &o) const { return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x}; }
  void lerp(const V3 &v, double t) { x += (v.x - x) * t; y += (v.y - y) * t; z += (v.z - z) * t; }
  inline V3 rot(const Quat &q) const;
};
struct Quat {
  double x = 0, y = 0, z = 0, w = 1;
  Quat() {} Quat(double a, double b, double c, double d) : x(a), y(b), z(c), w(d) {}
  Quat inv() const { return {-x, -y, -z, w}; }
  Quat norm() const { double l = sqrt(x * x + y * y + z * z + w * w); l = 1 / (l ? l : 1); return {x * l, y * l, z * l, w * l}; }
  Quat operator*(const Quat &b) const { return {w * b.x + x * b.w + y * b.z - z * b.y, w * b.y - x * b.z + y * b.w + z * b.x, w * b.z + x * b.y - y * b.x + z * b.w, w * b.w - x * b.x - y * b.y - z * b.z}; }
  static Quat axis(const V3 &v, double a) { double s = sin(a / 2); return {v.x * s, v.y * s, v.z * s, cos(a / 2)}; }
  static Quat yaw(double a) { return {0, sin(a / 2), 0, cos(a / 2)}; }
  static Quat xyz(double x, double y, double z) { return axis({1, 0, 0}, x) * yaw(y) * axis({0, 0, 1}, z); }
  static Quat yzx(double x, double y, double z) { return yaw(y) * axis({0, 0, 1}, z) * axis({1, 0, 0}, x); }
  static Quat random() { return Quat(R() - .5, R() - .5, R() - .5, R() - .5).norm(); }
};
inline V3 V3::rot(const Quat &q) const { double a = q.w * x + q.y * z - q.z * y, b = q.w * y + q.z * x - q.x * z, c = q.w * z + q.x * y - q.y * x, d = -q.x * x - q.y * y - q.z * z; return {a * q.w - d * q.x - b * q.z + c * q.y, b * q.w - d * q.y - c * q.x + a * q.z, c * q.w - d * q.z - a * q.y + b * q.x}; }
struct M4 {
  float e[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
  static M4 make(const V3 &p, const Quat &q, const V3 &s) { M4 m; float *e = m.e; double x = q.x, y = q.y, z = q.z, w = q.w, a = x + x, b = y + y, c = z + z; e[0] = (1 - y * b - z * c) * s.x; e[1] = (x * b + w * c) * s.x; e[2] = (x * c - w * b) * s.x; e[4] = (x * b - w * c) * s.y; e[5] = (1 - x * a - z * c) * s.y; e[6] = (y * c + w * a) * s.y; e[8] = (x * c + w * b) * s.z; e[9] = (y * c - w * a) * s.z; e[10] = (1 - x * a - y * b) * s.z; e[12] = p.x; e[13] = p.y; e[14] = p.z; return m; }
  M4 operator*(const M4 &B) const { M4 o; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) o.e[i * 4 + j] = e[j] * B.e[i * 4] + e[4 + j] * B.e[i * 4 + 1] + e[8 + j] * B.e[i * 4 + 2] + e[12 + j] * B.e[i * 4 + 3]; return o; }
};
static double lin(double c) { return c < .04045 ? c / 12.92 : pow((c + .055) / 1.055, 2.4); }
static double srgb(double c) { return c < .0031308 ? c * 12.92 : 1.055 * pow(c, 1 / 2.4) - .055; }
struct Col { float r = 1, g = 1, b = 1; Col() {} Col(int c) : r(lin((c >> 16 & 255) / 255.)), g(lin((c >> 8 & 255) / 255.)), b(lin((c & 255) / 255.)) {} void lift(double l) { for (float *k : {&r, &g, &b}) *k = lin(clamp(srgb(*k) + l, 0, 1)); } };

// ---------- raw deflate, enough for our own data files
struct Inflate {
  const u8_ *p, *end; u8_ *o, *oe; u32_ bits = 0; int nb = 0; bool bad = false;
  struct Huff { uint16_t count[16], sym[288]; };
  int bit(int n) { while (nb < n) { if (p >= end) { bad = true; return 0; } bits |= (u32_)*p++ << nb; nb += 8; } int v = bits & ((1u << n) - 1); bits >>= n; nb -= n; return v; }
  static void build(Huff &h, const u8_ *len, int n) { memset(h.count, 0, sizeof h.count); for (int i = 0; i < n; i++) h.count[len[i]]++; h.count[0] = 0; uint16_t off[16]; off[1] = 0; for (int i = 1; i < 15; i++) off[i + 1] = off[i] + h.count[i]; for (int i = 0; i < n; i++) if (len[i]) h.sym[off[len[i]]++] = i; }
  int code(const Huff &h) { int c = 0, first = 0, idx = 0; for (int l = 1; l <= 15; l++) { c |= bit(1); int n = h.count[l]; if (c - n < first) return h.sym[idx + (c - first)]; idx += n; first = (first + n) << 1; c <<= 1; if (bad) return 256; } bad = true; return 256; }
  bool run(const u8_ *in, size_t n, u8_ *out, size_t m) {
    p = in; end = in + n; o = out; oe = out + m; static const uint16_t LB[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258}, LE[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0}, DB[] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577}, DE[] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
    int last; do { last = bit(1); int t = bit(2); if (t == 0) { bits = 0; nb = 0; if (end - p < 4) return false; int l = p[0] | p[1] << 8; p += 4; if (end - p < l || oe - o < l) return false; memcpy(o, p, l); p += l; o += l; continue; } if (t == 3) return false;
      Huff L, D; u8_ len[320]; if (t == 1) { int i = 0; for (; i < 144; i++) len[i] = 8; for (; i < 256; i++) len[i] = 9; for (; i < 280; i++) len[i] = 7; for (; i < 288; i++) len[i] = 8; build(L, len, 288); for (i = 0; i < 30; i++) len[i] = 5; build(D, len, 30); }
      else { static const u8_ ord[] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15}; int nl = bit(5) + 257, nd = bit(5) + 1, nc = bit(4) + 4; memset(len, 0, 19); for (int i = 0; i < nc; i++) len[ord[i]] = bit(3); Huff C; build(C, len, 19); int i = 0; while (i < nl + nd && !bad) { int s = code(C); if (s < 16) len[i++] = s; else { int v = 0, r; if (s == 16) { if (!i) return false; v = len[i - 1]; r = 3 + bit(2); } else if (s == 17) r = 3 + bit(3); else r = 11 + bit(7); if (i + r > nl + nd) return false; while (r--) len[i++] = v; } } u8_ dl[32]; memcpy(dl, len + nl, nd); build(L, len, nl); build(D, dl, nd); }
      for (;;) { int s = code(L); if (bad) return false; if (s < 256) { if (o >= oe) return false; *o++ = s; } else if (s == 256) break; else { s -= 257; if (s > 28) return false; int l = LB[s] + bit(LE[s]), d = code(D); if (d > 29) return false; int dist = DB[d] + bit(DE[d]); if (o - out < dist || oe - o < l) return false; const u8_ *q = o - dist; while (l--) *o++ = *q++; } }
    } while (!last && !bad); return !bad && o == oe;
  }
};
struct Bytes : std::vector<u8_> { using std::vector<u8_>::vector; };
[[noreturn]] void die(const std::string &why);
Bytes readFile(const std::string &path);
static Bytes unpack(const Bytes &f) { u32_ n; if (f.size() < 4) die("empty data file"); memcpy(&n, f.data(), 4); Bytes o(n); Inflate z; if (!z.run(f.data() + 4, f.size() - 4, o.data(), n)) die("damaged data file"); return o; }
struct Reader {
  const u8_ *p, *end; Reader(const Bytes &b) : p(b.data()), end(b.data() + b.size()) {}
  void need(size_t n) { if ((size_t)(end - p) < n) die("data file too short"); }
  u32_ u() { need(4); u32_ v; memcpy(&v, p, 4); p += 4; return v; } float f() { need(4); float v; memcpy(&v, p, 4); p += 4; return v; }
  std::vector<float> fs(size_t n) { need(n * 4); std::vector<float> v(n); if (n) memcpy(v.data(), p, n * 4); p += n * 4; return v; } std::vector<u32_> us(size_t n) { need(n * 4); std::vector<u32_> v(n); if (n) memcpy(v.data(), p, n * 4); p += n * 4; return v; }
  std::string s() { u32_ n = u(); need(n); std::string v((const char *)p, n); p += (n + 3) & ~3u; return v; }
};
