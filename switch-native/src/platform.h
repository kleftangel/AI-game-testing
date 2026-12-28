// What the game needs from the machine it runs on. platform_switch.cpp and platform_linux.cpp each provide it.
#pragma once
#include <string>
struct Pad { bool b[16] = {}; float ax[4] = {}; }; // right and up are positive
enum { B_B, B_A, B_Y, B_X, B_L, B_R, B_ZL, B_ZR, B_MINUS, B_PLUS, B_LS, B_RS, B_UP, B_DOWN, B_LEFT, B_RIGHT };
void plInit();
bool plRunning();            // false once the console asks us to close
void plSwap(int interval);   // show the picture, holding it for this many screen refreshes
double plTime();             // seconds
Pad plPad();
std::string plData(const char *file);
std::string plSave();
std::string plLog();
void plAudio(void (*mix)(short *stereo, int frames)); // starts calling mix from its own thread, 48 kHz
void plBoost(bool on);       // extra processor speed while loading
void plRumble(float strength, float seconds);
void plFatal(const std::string &why); // tell the player something broke
void plExit();
