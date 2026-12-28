# Builds DeadJunction.nro. Needs devkitPro with the packages switch-dev and switch-mesa.
ifeq ($(strip $(DEVKITPRO)),)
$(error Set DEVKITPRO first, e.g. export DEVKITPRO=/opt/devkitpro)
endif
include $(DEVKITPRO)/libnx/switch_rules
NAME    := Dead Junction
AUTHOR  := kleftangel
VER     := 3.0.0
OUT     := DeadJunction
B       := build
ARCH    := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
CXXF    := -std=gnu++20 -O2 -g -fno-math-errno -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -Wall -Wno-misleading-indentation -Wno-dangling-pointer $(ARCH) -D__SWITCH__ -I$(PORTLIBS)/include -I$(LIBNX)/include
LDF     := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,--gc-sections -L$(PORTLIBS)/lib -L$(LIBNX)/lib
LIBS    := -lEGL -lglapi -ldrm_nouveau -lnx -lm

$(OUT).nro: $(B)/game.elf $(B)/game.nacp icon.jpg $(wildcard romfs/*)
	elf2nro $(B)/game.elf $@ --icon=icon.jpg --nacp=$(B)/game.nacp --romfsdir=romfs
$(B)/game.elf: $(B)/main.o $(B)/platform_switch.o
	$(CXX) $(LDF) $^ $(LIBS) -o $@
$(B)/%.o: src/%.cpp $(wildcard src/*.h)
	@mkdir -p $(B)
	$(CXX) $(CXXF) -c $< -o $@
$(B)/game.nacp: Makefile
	@mkdir -p $(B)
	nacptool --create "$(NAME)" "$(AUTHOR)" "$(VER)" $@
clean:
	rm -rf $(B) $(OUT).nro
.PHONY: clean
