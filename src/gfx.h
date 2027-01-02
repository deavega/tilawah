#pragma once
#include <stdint.h>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef int8_t s8; typedef int16_t s16;
#define SW 480
#define SH 272
/* warna: 0xAABBGGRR (urutan PSP) */
#define HEX(h) (0xff000000u | (((h) & 0xff) << 16) | ((h) & 0xff00) | (((h) >> 16) & 0xff))
#define ALPHA(c, a) (((c) & 0xffffffu) | ((u32)(a) << 24))
/* SCALE: piksel layar per satuan tata letak. PSP = 1 (480x272), Vita = 2 (960x544) */
#ifndef SCALE
#define SCALE 1
#endif
#if SCALE > 1
typedef struct { const u8 *px; u16 w, h; void *gpu; } Tex; /* A8 lurus */
#define DATA_MAGIC "QRV2"
#else
typedef struct { const u8 *px; u16 w, h; } Tex;            /* T4 swizzled */
#define DATA_MAGIC "QRN2"
#endif
/* disediakan platform, satuan piksel layar */
void px_rect(int x, int y, int w, int h, u32 c);
void px_grad(int x, int y, int w, int h, u32 top, u32 bot);
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c);
void px_clip(int x, int y, int w, int h);                  /* w = 0: seluruh layar */
/* dipakai aplikasi, satuan tata letak */
#define gfx_rect(x, y, w, h, c) px_rect((x) * SCALE, (y) * SCALE, (w) * SCALE, (h) * SCALE, c)
#define gfx_grad(x, y, w, h, a, b) px_grad((x) * SCALE, (y) * SCALE, (w) * SCALE, (h) * SCALE, a, b)
#define gfx_spr(t, u, v, w, h, x, y, c) px_spr(t, (u) * SCALE, (v) * SCALE, (w) * SCALE, (h) * SCALE, (x) * SCALE, (y) * SCALE, c)
#define gfx_clip(x, y, w, h) px_clip((x) * SCALE, (y) * SCALE, (w) * SCALE, (h) * SCALE)
/* tombol */
enum { K_UP = 1, K_DOWN = 2, K_LEFT = 4, K_RIGHT = 8, K_X = 16, K_O = 32, K_S = 64, K_T = 128, K_L = 256, K_R = 512, K_START = 1024, K_SELECT = 2048, K_NOTE = 4096 };   /* K_NOTE: tombol not, hanya PSP */
/* disediakan platform */
void plat_save(const void *p, int n);
int plat_load(void *p, int n);
/* murotal: potongan 0 = basmalah, 1..n = ayat */
int aud_open(int surah, int n);                            /* 1 bila berkas surah ada dan utuh */
void aud_play(int k);
void aud_pause(int p);
void aud_stop(void);
int aud_busy(void);                                        /* 0 = potongan selesai */
void aud_vol(int db);                                      /* penguat 0..9 dB */
int aud_pm(void);                                          /* kemajuan, per seribu */
/* inti aplikasi */
int app_init(const u8 *data, u32 size);
void app_touch(int on, int x, int y);                      /* tiap bingkai, sebelum app_update; satuan tata letak */
int app_update(u32 held, int ax, int ay);                  /* 60x/detik; 1 = gambar ulang */
void app_draw(void);
int app_note(void);                                        /* 1 = tombol not sedang dipakai aplikasi */
void app_flush(void);                                      /* simpan bila ada perubahan */
