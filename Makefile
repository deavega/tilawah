TARGET = Tilawah
OBJS = src/main.o src/app.o
CFLAGS = -O2 -G0 -Wall -Wno-misleading-indentation -Wno-format-truncation -Isrc $(EXTRA)
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpsppower -lpspaudio
BUILD_PRX = 1
PSP_LARGE_MEMORY = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Tilawah - Al-Quran dan Terjemahan
PSP_EBOOT_ICON = media/ICON0.PNG
PSP_EBOOT_PIC1 = media/PIC1.PNG
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
