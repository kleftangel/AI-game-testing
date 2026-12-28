// Dead Junction, native edition.
#include "screens.h"
GLApi gl; static bool started = false;
[[noreturn]] void die(const std::string &why) { FILE *f = fopen(plLog().c_str(), "wb"); if (f) { fprintf(f, "Dead Junction 3.0 stopped\n%s\n", why.c_str()); fclose(f); } plFatal(why); plQuit(); exit(1); }
Bytes readFile(const std::string &p) { FILE *f = fopen(p.c_str(), "rb"); if (!f) die("missing file: " + p); fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); Bytes b(n); if (n && fread(b.data(), 1, n, f) != (size_t)n) { fclose(f); die("could not read " + p); } fclose(f); return b; }
static void load(Game &g, Screens &s) {
  g.save.load(); g.init(); g.ui.init(); s.loading("Loading…", .05f); plBoost(true); loadTexIndex(); std::string q = g.save.get("gfx"); g.rn.init(q.empty() ? 1 : clampv(atoi(q.c_str()), 0, 2)); s.loading("Loading…", .3f); g.loadShared(); s.loading("Loading…", .55f); g.loadCity(); s.loading("Building the city…", .75f); g.warm(); g.snd.init(); g.menu();
  s.loading("Building the city…", .9f); for (auto &d : g.fx.dec) d.count = 1; g.frame(1 / 60.); g.rn.render(g.sc, g.cam, 0); for (auto &d : g.fx.dec) d.count = 0; plBoost(false); started = true; }
#ifndef DJ_TEST
int main(int, char **) {
  plInit(); { rngState ^= (uint64_t)(plTime() * 1e9) * 0x2545F4914F6CDD1Dull; if (!rngState) rngState = 1; } auto g = std::make_unique<Game>(); Screens s(*g); load(*g, s); double last = plTime();
  while (plRunning() && !s.quit) {
    double now = plTime(), raw = now - last, dt = std::min(.05, raw); last = now; s.tune(raw); s.input(plPad(), now, dt); if (s.quit) break; if (!g->paused) g->advance(dt); double a = plTime(); g->rn.render(g->sc, g->cam, s.now() == Screens::S_MENU ? .48f : 0); s.draw(); double b = plTime(); s.msGame += ((a - now) * 1000 - s.msGame) * .05f; s.msAll += ((b - now) * 1000 - s.msAll) * .05f; plSwap(s.interval); }
  g->snd.hush = true; plQuit(); fflush(nullptr); _Exit(0); }
#endif
