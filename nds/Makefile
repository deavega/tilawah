# Perlu BlocksDS. Data: cd ../tools && DS=1 python3 build.py
NAME := Tilawah
GAME_TITLE := Tilawah
GAME_SUBTITLE := Al-Qur'an dan terjemahan
GAME_AUTHOR := deavega
GAME_ICON := icon.gif
SOURCES_C := main.c app.c gambar.c $(wildcard helix/*.c)
SOURCES_S := helix/asmpoly.s
SOURCEDIRS := src_kosong
NITROFSDIR := nitro
DEFINES := -DARM $(EXTRA)
CFLAGS := -Wno-misleading-indentation -Wno-format-truncation -Wno-unused-function
include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
$(BUILDDIR)/helix/%.c.o: CFLAGS := $(subst -mthumb,-marm,$(CFLAGS)) -w
$(BUILDDIR)/gambar.c.o: CFLAGS := $(subst -mthumb,-marm,$(CFLAGS)) -O3
$(BUILDDIR)/helix/%.s.o: ASFLAGS := $(subst -mthumb,-marm,$(ASFLAGS))
