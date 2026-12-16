TARGET = chromium
OBJS = \
    src/main.o \
    src/plugin.o \
    src/bridge.o \
    src/browser_detect.o \
    src/overlay.o \
    src/compositor.o \
    src/input.o \
    src/chromium/chromium_init.o \
    src/chromium/chromium_memory.o \
    src/chromium/chromium_surface.o \
    src/chromium/chromium_text.o \
    src/chromium/react_compat.o

BUILD_PRX = 1
PRX_EXPORTS = exports.exp

INCDIR = include
CFLAGS = -O2 -G0 -Wall -Wextra -std=c99
ASFLAGS = $(CFLAGS)
LIBDIR =
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpspdebug -lpspkernel -lpspnet -lpsphttp -lpspssl

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

.PHONY: all clean install

all: $(TARGET).prx

install: $(TARGET).prx
	@mkdir -p dist/seplugins
	@cp $< dist/seplugins/
	@printf 'ms0:/seplugins/chromium.prx 1\n' > dist/seplugins/vsh.txt
	@printf 'ef0:/seplugins/chromium.prx 1\n' > dist/seplugins/vsh_ef0.txt

clean:
	$(MAKE) -f $(PSPSDK)/lib/build.mak clean
	rm -rf dist EBOOT.PBP PARAM.SFO
