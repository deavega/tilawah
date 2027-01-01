TARGET = Tilawah
OBJS = src/main.o src/app.o notekey/stub.o
CFLAGS = -O2 -G0 -Wall -Wno-misleading-indentation -Wno-format-truncation -Isrc $(EXTRA)
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpsppower -lpspaudio -lpspkubridge
BUILD_PRX = 1
PSP_LARGE_MEMORY = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Tilawah - Al-Quran dan Terjemahan
PSP_EBOOT_ICON = media/ICON0.PNG
PSP_EBOOT_PIC1 = media/PIC1.PNG
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

src/main.o: src/notekey_prx.h
src/notekey_prx.h: notekey/main.c notekey/impose.S notekey/exports.exp
	$(MAKE) -C notekey
	python3 -c "d=open('notekey/notekey.prx','rb').read();print('/* hasil bangun notekey/ */\nstatic const unsigned char notekey_prx[%d] = {%s};'%(len(d),','.join(map(str,d))))" > $@.baru && mv $@.baru $@
