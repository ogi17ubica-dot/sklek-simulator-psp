TARGET = EBOOT
OBJS = main.o

INCDIR =
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

BUILD_PRX = 1
PSP_FW_VERSION = 500
LIBS = -lpspdebug -lpspdisplay -lpspctrl
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Sklek Simulator Rebirth
PSP_EBOOT_ICON =

PSPSDK := $(shell psp-config --pspsdk-path 2>/dev/null)
ifeq ($(PSPSDK),)
  PSPSDK := /usr/local/pspdev/psp/sdk
endif

include $(PSPSDK)/lib/build.mak
