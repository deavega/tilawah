TARGET = notekey
OBJS = main.o impose.o
BUILD_PRX = 1
PRX_EXPORTS = exports.exp
USE_KERNEL_LIBC = 1
USE_KERNEL_LIBS = 1
CFLAGS = -Os -G0 -Wall
ASFLAGS = $(CFLAGS)
LDFLAGS = -nostartfiles
LIBS = -lpspctrl_driver
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
