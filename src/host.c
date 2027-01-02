/* Simulator desktop: menjalankan skrip tombol, menyimpan PPM. host quran.dat save.bin outdir < skrip */
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define PW (SW * SCALE)
#define PH (SH * SCALE)
static u32 fb[PW * PH]; static int c0, c1 = PH, l0, l1 = PW; static const char *svp; long nspr, npx;
static void put(int x, int y, u32 c, int a) { if (x < l0 || x >= l1 || y < c0 || y >= c1) return; u32 *d = &fb[y * PW + x], o = 0; for (int s = 0; s < 24; s += 8) { int q = (*d >> s) & 255, p = (c >> s) & 255; o |= (u32)((q * (255 - a) + p * a + 127) / 255) << s; } *d = o; npx++; }
void px_clip(int x, int y, int w, int h) { if (!w) { l0 = c0 = 0; l1 = PW; c1 = PH; return; } l0 = x < 0 ? 0 : x; c0 = y < 0 ? 0 : y; l1 = x + w > PW ? PW : x + w; c1 = y + h > PH ? PH : y + h; }
void px_rect(int x, int y, int w, int h, u32 c) { for (int j = y < 0 ? 0 : y; j < y + h && j < PH; j++) for (int i = x < 0 ? 0 : x; i < x + w && i < PW; i++) put(i, j, c, c >> 24); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) { for (int j = 0; j < h; j++) { u32 c = 0xff000000; for (int s = 0; s < 24; s += 8) c |= (u32)(((t >> s & 255) * (h - j) + (b >> s & 255) * j) / h) << s; px_rect(x, y + j, w, 1, c); } }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    if (!t->px || u + w > t->w || v + h > t->h) { printf("SPRITE SALAH %d %d %d %d\n", u, v, w, h); abort(); } nspr++;
#if SCALE > 1
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int a = t->px[(v + j) * t->w + u + i]; if (a) put(x + i, y + j, c, a * (int)(c >> 24) / 255); }
#else
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int X = (u + i) >> 1, Y = v + j, bw = t->w >> 1; int off = (Y / 8) * bw * 8 + (X / 16) * 128 + (Y % 8) * 16 + X % 16; int a = t->px[off] >> (((u + i) & 1) * 4) & 15; if (a) put(x + i, y + j, c, a * 17 * (int)(c >> 24) / 255); }
#endif
}
void plat_save(const void *p, int n) { FILE *f = fopen(svp, "wb"); fwrite(p, 1, n, f); fclose(f); }
int plat_load(void *p, int n) { FILE *f = fopen(svp, "rb"); if (!f) return 0; n = fread(p, 1, n, f); fclose(f); return n; }
/* tiruan pemutar: 8000 byte per detik, seperti MP3 64 kbps */
static u32 ao[300]; static double ap; static int ak = -1, apz;
int aud_open(int s, int n) { char b[300]; if (s < 0) strcpy(b, "contoh.mur"); else snprintf(b, 300, "%s/%03d.mur", getenv("MUR") ? getenv("MUR") : "/tmp", s + 1); FILE *f = fopen(b, "rb"); if (!f) return 0; u32 h[2]; int ok = fread(h, 4, 2, f) == 2 && h[1] == (u32)n && fread(ao, 4, n + 2, f) == (size_t)n + 2; fclose(f); return ok; }
void aud_vol(int db) {} void aud_play(int k) { ak = k; ap = 0; } void aud_pause(int p) { apz = p; } void aud_stop(void) { ak = -1; }
int aud_busy(void) { if (ak < 0) return 0; if (!apz) ap += 8000 / 60.; return ap < ao[ak + 1] - ao[ak]; }
int aud_pm(void) { u32 z = ao[ak + 1] - ao[ak]; return z ? (int)(ap * 1000 / z) : 1000; }
static void shot(const char *d, const char *n) { char b[300]; snprintf(b, 300, "%s/%s.ppm", d, n); FILE *f = fopen(b, "wb"); fprintf(f, "P6 %d %d 255\n", PW, PH); for (int i = 0; i < PW * PH; i++) { u8 q[3] = {fb[i], fb[i] >> 8, fb[i] >> 16}; fwrite(q, 1, 3, f); } fclose(f); }
int main(int c, char **v) {
    FILE *f = fopen(v[1], "rb"); fseek(f, 0, 2); long n = ftell(f); rewind(f); u8 *d = aligned_alloc(64, (n + 63) & ~63); if (fread(d, 1, n, f) != (size_t)n) return 1; fclose(f); svp = v[2];
    if (!app_init(d, n)) return puts("data rusak"), 1;
    char w[64]; const char *K = "udlrxostLRPEN"; int ay = 0;
    while (scanf("%63s", w) == 1) {
        if (*w == '@') { app_draw(); nspr = npx = 0; app_draw(); shot(v[3], w + 1); printf("%s sprite=%ld piksel=%ldK\n", w + 1, nspr, npx / 1000); continue; }
        if (*w == '.') { int k = atoi(w + 1); while (k--) if (app_update(0, 0, ay)) app_draw(); continue; }
        if (*w == '+' || *w == '>' || *w == 'h') { int x, y, X, Y; char m0 = *w; if (m0 == '>') sscanf(w + 1, "%d,%d,%d,%d", &x, &y, &X, &Y); else { sscanf(w + 1, "%d,%d", &x, &y); X = x; Y = y; }   /* +x,y ketuk  hx,y tahan  >x,y,X,Y geser */
            int nf = m0 == '+' ? 4 : m0 == 'h' ? 50 : 12; for (int i = 0; i <= nf; i++) { app_touch(1, x + (X - x) * i / nf, y + (Y - y) * i / nf); if (app_update(0, 0, 0)) app_draw(); } for (int i = 0; i < 40; i++) { app_touch(0, X, Y); if (app_update(0, 0, 0)) app_draw(); } continue; }
        if (!strcmp(w, "TRAND")) { srand(11); int x = 0, y = 0, on = 0; for (int i = 0; i < 400000; i++) { if (rand() % 9 == 0) { on = !on; if (on) x = rand() % SW, y = rand() % SH; } if (on && rand() % 2) x += rand() % 31 - 15, y += rand() % 41 - 20; if (x < 0) x = 0; if (y < 0) y = 0; if (x >= SW) x = SW - 1; if (y >= SH) y = SH - 1; app_touch(on, x, y); u32 k = rand() % 60 ? 0 : 1u << (rand() % 12); if (app_update(k, 0, 0) && rand() % 12 == 0) app_draw(); } continue; }
        if (*w == 'a') { ay = atoi(w + 1); continue; }
        if (!strcmp(w, "RAND")) { srand(7); for (int i = 0; i < 60000; i++) { u32 k = rand() % 3 ? 0 : 1u << (rand() % 12); int h = rand() % 4 ? 1 : 40; while (h--) if (app_update(k, 0, rand() % 40 ? 0 : 127 - rand() % 255)) if (rand() % 6 == 0) app_draw(); } continue; }
        extern void host_dump(void), host_pages(void); if (!strcmp(w, "PAGES")) { host_pages(); continue; } if (!strcmp(w, "DUMP")) { host_dump(); continue; }
        if (*w == 0x3d) { const char *rows[4] = {"1234567890", "qwertyuiop", "asdfghjkl:", "zxcvbnm"}; extern void host_type(const char *); (void)rows; host_type(w + 1); continue; }
        int m = 1; char *p = w; if (*p >= '0' && *p <= '9') m = strtol(p, &p, 10);
        while (m--) { u32 b = 1u << (strchr(K, *p) - K); app_update(b, 0, 0); app_update(0, 0, 0); } for (int i = 0; i < 12; i++) if (app_update(0, 0, 0)) app_draw();
    }
    app_flush(); return 0;
}
