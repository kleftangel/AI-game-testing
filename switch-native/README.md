# Dead Junction for Nintendo Switch

The native version, written in C++ with libnx and OpenGL ES. No browser engine or script runtime inside.

GitHub builds it on every push to this branch: open **Actions**, pick the latest run, and download **DeadJunction-switch**. Copy `DeadJunction.nro` into the `switch` folder on the SD card.

To build it on a computer, install devkitPro with `switch-dev` and `switch-mesa`, then run `make` in this folder.

- `src/` the game. `platform_switch.cpp` is the only Switch-specific file
- `romfs/` levels, cars, textures, lettering and sounds, packed into the `.nro`
- `tools/` a Linux test build (`make -f Makefile.linux`)

If the game stops, the reason is saved on the SD card in `switch/DeadJunction-error.txt`. Press both sticks in to show the frame rate.
