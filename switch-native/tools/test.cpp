#include "../src/main.cpp"
extern double testClock; extern bool testFixed; extern Pad testPad;
static std::function<void()> paint;
static void shot(const char *n) { paint(); std::vector<u8_> p(SW * SH * 4); gl.BindFramebuffer(G_FRAMEBUFFER, 0); gl.ReadPixels(0, 0, SW, SH, G_RGBA, G_UNSIGNED_BYTE, p.data()); FILE *f = fopen(fmt("out/%s.ppm", n).c_str(), "wb"); fprintf(f, "P6 %d %d 255\n", SW, SH); for (int y = SH - 1; y >= 0; y--) for (int x = 0; x < SW; x++) fwrite(&p[(y * SW + x) * 4], 1, 3, f); fclose(f); }
struct T { Game &g; Screens &s; double sim = 0, ren = 0, worst = 0; int n = 0; bool blind = false; static double wall() { testFixed = false; double t = plTime(); testFixed = true; return t; }
  void fr(int k = 1, double dt = 1 / 60.) { while (k--) { testClock += dt; double a = wall(); s.input(testPad, testClock, dt); if (!g.paused) g.advance(dt); double b = wall(); sim += b - a; worst = std::max(worst, b - a); n++; if (!blind) { g.rn.render(g.sc, g.cam, s.now() == Screens::S_MENU ? .48f : 0); s.draw(); } ren += wall() - b; if (int e = gl.GetError()) { printf("GL ERROR %x\n", e); exit(2); } check(); } }
  void check() { for (auto &c : g.cars) { V3 p = c->body.p; if (!(fabs(p.x) < 400 && fabs(p.z) < 400 && p.y > -1.5 && p.y < 90)) { printf("BAD CAR %s %g %g %g\n", c->type->name.c_str(), p.x, p.y, p.z); exit(3); } } for (auto &z : g.horde.z) for (float v : z.p) if (!(fabsf(v) < 500)) { printf("BAD ZOMBIE\n"); exit(3); } }
  void tap(int b) { testPad.b[b] = true; fr(2); testPad.b[b] = false; fr(1); } void hold(int b, bool v) { testPad.b[b] = v; } };
#include "script.inc"
int main() { plInit(); auto g = std::make_unique<Game>(); Screens s(*g); double a = T::wall(); load(*g, s); printf("load %.2fs\n", T::wall() - a); T t{*g, s}; paint = [&] { g->rn.render(g->sc, g->cam, s.now() == Screens::S_MENU ? .48f : 0); s.draw(); }; script(t); return 0; }
