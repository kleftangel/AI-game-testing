// Off-screen build used for testing: same game, no window, driven by a script.
#include <dlfcn.h>
#include <time.h>
#include <cstdio>
#include <cstdlib>
#include "gl.h"
#include "platform.h"
typedef void *(*Fn)(const char *); static void *egl; Pad testPad; double testClock = 0; bool testFixed = true;
#define E(r, n, a) ((r(*) a)dlsym(egl, #n))
static void *surf, *dpy;
void plInit() {
  dlopen("libGLESv2.so.2", RTLD_NOW | RTLD_GLOBAL); egl = dlopen("libEGL.so.1", RTLD_NOW | RTLD_GLOBAL); if (!egl) { fprintf(stderr, "%s\n", dlerror()); exit(1); }
  auto get = E(void *, eglGetProcAddress, (const char *)); auto gpd = (void *(*)(int, void *, const int *))get("eglGetPlatformDisplayEXT"); dpy = gpd ? gpd(0x31DD, nullptr, nullptr) : E(void *, eglGetDisplay, (void *))(nullptr);
  int a, b; if (!E(int, eglInitialize, (void *, int *, int *))(dpy, &a, &b)) { fprintf(stderr, "eglInitialize failed %x\n", E(int, eglGetError, (void))()); exit(1); } E(int, eglBindAPI, (int))(0x30A0); void *cfg = nullptr; int n = 0; const int want[] = {0x3040, 0x40, 0x3033, 1, 0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8, 0x3038}; E(int, eglChooseConfig, (void *, const int *, void **, int, int *))(dpy, want, &cfg, 1, &n);
  const int sz[] = {0x3057, 1280, 0x3056, 720, 0x3038}, es[] = {0x3098, 3, 0x3038}; surf = E(void *, eglCreatePbufferSurface, (void *, void *, const int *))(dpy, cfg, sz); void *ctx = E(void *, eglCreateContext, (void *, void *, void *, const int *))(dpy, cfg, nullptr, es); if (!ctx) { fprintf(stderr, "no context\n"); exit(1); } E(int, eglMakeCurrent, (void *, void *, void *, void *))(dpy, surf, surf, ctx);
  static Fn g; g = get; if (const char *m = gl.load([](const char *s) -> void * { return g(s); })) { fprintf(stderr, "missing %s\n", m); exit(1); } fprintf(stderr, "%s\n", gl.GetString(0x1F01));
}
bool plRunning() { return true; } void plSwap(int) {}
double plTime() { if (testFixed) return testClock; timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
Pad plPad() { return testPad; }
std::string plData(const char *f) { const char *d = getenv("DJ_DATA"); return std::string(d ? d : "romfs") + "/" + f; } std::string plSave() { return "/tmp/dj-native-save.json"; } std::string plLog() { return "/tmp/dj-native-error.txt"; }
void plAudio(void (*)(short *, int)) {} void plBoost(bool) {} void plRumble(float, float) {} void plExit() {}
void plFatal(const std::string &w) { fprintf(stderr, "FATAL %s\n", w.c_str()); }
