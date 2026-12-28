#include <EGL/egl.h>
#include <malloc.h>
#include <switch.h>
#include <cstdio>
#include <cstring>
#include "gl.h"
#include "platform.h"
#include <string>
void die(const std::string &);
static EGLDisplay dpy = EGL_NO_DISPLAY; static EGLSurface surf = EGL_NO_SURFACE; static EGLContext ctx = EGL_NO_CONTEXT; static int swapEvery = -1;
static PadState pad; static Thread thr; static bool audioOn = false; static volatile bool audioStop = false; static void (*mixer)(short *, int);
static HidVibrationDeviceHandle vib[3][2]; static double vibEnd = 0;
static void *getProc(const char *n) { return (void *)eglGetProcAddress(n); }
void plInit() {
  romfsInit(); padConfigureInput(1, HidNpadStyleSet_NpadStandard); padInitializeDefault(&pad);
  hidInitializeVibrationDevices(vib[0], 2, HidNpadIdType_Handheld, HidNpadStyleTag_NpadHandheld); hidInitializeVibrationDevices(vib[1], 2, HidNpadIdType_No1, HidNpadStyleTag_NpadJoyDual); hidInitializeVibrationDevices(vib[2], 2, HidNpadIdType_No1, HidNpadStyleTag_NpadFullKey);
  dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY); if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, nullptr, nullptr)) die("could not start the display");
  eglBindAPI(EGL_OPENGL_ES_API); EGLConfig cfg; EGLint n = 0; const EGLint want[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_DEPTH_SIZE, 0, EGL_NONE};
  if (!eglChooseConfig(dpy, want, &cfg, 1, &n) || !n) die("no usable screen mode");
  NWindow *win = nwindowGetDefault(); nwindowSetDimensions(win, 1280, 720); surf = eglCreateWindowSurface(dpy, cfg, win, nullptr); if (surf == EGL_NO_SURFACE) die("could not open the screen");
  const EGLint es3[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE}; ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, es3); if (ctx == EGL_NO_CONTEXT) die("could not start 3D graphics"); eglMakeCurrent(dpy, surf, surf, ctx);
  if (const char *m = gl.load(getProc)) die(std::string("graphics function missing: ") + m);
}
bool plRunning() { return appletMainLoop(); }
void plSwap(int k) { if (k != swapEvery) { eglSwapInterval(dpy, k); swapEvery = k; } eglSwapBuffers(dpy, surf); if (vibEnd && plTime() > vibEnd) plRumble(0, 0); }
double plTime() { return (double)armTicksToNs(armGetSystemTick()) * 1e-9; }
Pad plPad() {
  padUpdate(&pad); u64 k = padGetButtons(&pad); static const u64 map[16] = {HidNpadButton_B, HidNpadButton_A, HidNpadButton_Y, HidNpadButton_X, HidNpadButton_L, HidNpadButton_R, HidNpadButton_ZL, HidNpadButton_ZR, HidNpadButton_Minus, HidNpadButton_Plus, HidNpadButton_StickL, HidNpadButton_StickR, HidNpadButton_Up, HidNpadButton_Down, HidNpadButton_Left, HidNpadButton_Right};
  Pad p; for (int i = 0; i < 16; i++) p.b[i] = (k & map[i]) != 0; for (int i = 0; i < 2; i++) { HidAnalogStickState s = padGetStickPos(&pad, i); p.ax[i * 2] = s.x / 32767.f; p.ax[i * 2 + 1] = s.y / 32767.f; } return p;
}
std::string plData(const char *f) { return std::string("romfs:/") + f; }
std::string plSave() { return "sdmc:/switch/DeadJunction.save.json"; }
std::string plLog() { return "sdmc:/switch/DeadJunction-error.txt"; }
static void audioMain(void *) {
  const int FR = 1024, SZ = FR * 4; static AudioOutBuffer b[3]; for (auto &x : b) { x.next = nullptr; x.buffer = memalign(0x1000, 0x1000); x.buffer_size = 0x1000; x.data_size = SZ; x.data_offset = 0; memset(x.buffer, 0, 0x1000); armDCacheFlush(x.buffer, 0x1000); audoutAppendAudioOutBuffer(&x); }
  while (!audioStop) { AudioOutBuffer *r = nullptr; u32 n = 0; if (R_FAILED(audoutWaitPlayFinish(&r, &n, 100000000ull)) || !r) continue; mixer((short *)r->buffer, FR); armDCacheFlush(r->buffer, SZ); audoutAppendAudioOutBuffer(r); }
}
void plAudio(void (*mix)(short *, int)) { mixer = mix; if (R_FAILED(audoutInitialize())) return; if (R_FAILED(audoutStartAudioOut())) { audoutExit(); return; } if (R_SUCCEEDED(threadCreate(&thr, audioMain, nullptr, nullptr, 0x10000, 0x2B, 1))) { threadStart(&thr); audioOn = true; } }
void plBoost(bool on) { appletSetCpuBoostMode(on ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal); }
void plRumble(float a, float s) { HidVibrationValue v[2]; for (auto &x : v) { x.amp_low = a; x.freq_low = 120; x.amp_high = a * .6f; x.freq_high = 220; } hidSendVibrationValues(vib[padIsHandheld(&pad) ? 0 : padGetStyleSet(&pad) & HidNpadStyleTag_NpadFullKey ? 2 : 1], v, 2); vibEnd = a > 0 ? plTime() + s : 0; }
void plFatal(const std::string &why) { ErrorApplicationConfig c; errorApplicationCreate(&c, "Dead Junction has to close.", why.c_str()); errorApplicationShow(&c); }
void plQuit() {
  if (audioOn) { audioStop = true; threadWaitForExit(&thr); threadClose(&thr); audoutStopAudioOut(); audoutExit(); }
  if (dpy != EGL_NO_DISPLAY) { eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if (ctx) eglDestroyContext(dpy, ctx); if (surf) eglDestroySurface(dpy, surf); eglTerminate(dpy); } romfsExit();
}
