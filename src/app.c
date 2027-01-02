/* Tilawah - pembaca Al-Qur'an ringan untuk PSP Go. Inti aplikasi (bebas platform). */
#include "gfx.h"
#include "gen.h"
#include "contoh.h"
#define VERSI "1.5.2"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* ================= data ================= */
#define NA 6236
typedef struct { u16 first, n; u32 name, mean, key; u16 run; u8 place, _; } Sura;
typedef struct { u32 tok, find, tr, lt, trf, ltf; u16 note, no, page, theme; u8 sura, juz; u16 _; } Aya;
typedef struct { u8 rule, w0, w1, kind, trig, tgt; } Find;
typedef struct { u32 n, text; } Note;
typedef struct { u32 name; u16 from, to; } Theme;
typedef struct { u8 group, rule; u16 run; u32 title, brief, body; u16 ex, nex; } Guide;
typedef struct { u16 aya; u8 w0, w1; } GEx;
#if SCALE > 1
typedef struct { u16 u, v, w, h; s16 l, t; u8 page, _; u16 _2; } AGl;
typedef struct { u16 g; s16 x, y; u8 c, _; } AEnt;
typedef struct { u16 u, v, w, h; s16 l, t; u16 adv; u8 page, _; } LGl;
#define APG 1024
#define ABYTES (1024 * 1024)
#define LPH 512
#define LBYTES (1024 * 512)
#define MAXPG 12
#else
typedef struct { u16 u, v; u8 w, h; s8 l, t; u8 page, _; } AGl;
typedef struct { u16 g; s16 x; s8 y; u8 c; } AEnt;
typedef struct { u16 u, v; u8 w, h; s8 l, t; u8 adv, page; u16 _; } LGl;
#define APG 512
#define ABYTES 131072
#define LPH 256
#define LBYTES 65536
#define MAXPG 4
#endif
typedef struct { u32 off; u16 w, n; } ARun;

static const Sura *SU; static const Aya *AY; static const Find *FI; static const Note *NO; static const Theme *TH;
static const Guide *GU; static const GEx *GE; static const u32 *GR; static const u16 *TK, *JZ, *LT, *NB; static const u8 *FO;
static const LGl *LG; static const char *ST;
static struct { const AGl *g; const ARun *r; const AEnt *e; Tex t[MAXPG]; } AR[3];
static Tex LX[4], TI, TP;
#define S_(o) (ST + (o))

static const u8 *sect(const u8 *d, const char *tag, u32 *len) {
    u32 n = *(const u32 *)(d + 4);
    for (u32 i = 0; i < n; i++) { const u8 *e = d + 16 + 16 * i; if (!memcmp(e, tag, 4)) { if (len) *len = *(const u32 *)(e + 8); return d + *(const u32 *)(e + 4); } }
    return 0;
}

/* ================= simpanan ================= */
#define MAXBM 199
typedef struct {
    u32 magic; u16 last, nbm; u8 theme, ar, tr, tajwid, showtr, showlt, shownote, started; u16 bm[MAXBM]; u8 rep, vol; u32 sum;      /* rep dan vol (dB) memakai slot penanda ke-200: simpanan versi 1.0 tetap terbaca */
} Save;
static Save sv; static int sv_dirty;
static u32 svsum(const Save *s) { u32 h = 2166136261u; const u8 *p = (const u8 *)s; for (u32 i = 0; i < sizeof(Save) - 4; i++) h = (h ^ p[i]) * 16777619u; return h; }
void app_flush(void) { if (sv_dirty) { sv.sum = svsum(&sv); plat_save(&sv, sizeof sv); sv_dirty = 0; } }
#define TOUCH() (sv_dirty = 1)
static int bm_find(int a) { for (int i = 0; i < sv.nbm; i++) if (sv.bm[i] == a) return i; return -1; }

/* ================= palet ================= */
typedef struct { const char *name; u32 bg, card, sel, line, ink, mute, acc, onacc, gold, h1, h2, hink, hmute; } Pal;
static const Pal PAL[4] = {
 {"Daun",   HEX(0xF3F6EC), HEX(0xFFFFFA), HEX(0xE3EEDD), HEX(0xD5DFCB), HEX(0x1D2B25), HEX(0x5F7067), HEX(0x0E6B57), HEX(0xFFFFFF), HEX(0x9A6B12), HEX(0x12705C), HEX(0x0A443C), HEX(0xF6F3E1), HEX(0xB5D6C6)},
 {"Kertas", HEX(0xF8F1E1), HEX(0xFFFBF1), HEX(0xF0E3C8), HEX(0xE4D6B9), HEX(0x2E261B), HEX(0x75664F), HEX(0x8A4B1F), HEX(0xFFFFFF), HEX(0x9A6B12), HEX(0x8A5226), HEX(0x4E2C17), HEX(0xFBF1DC), HEX(0xE5C9A4)},
 {"Malam",  HEX(0x0F181B), HEX(0x182428), HEX(0x1F3236), HEX(0x2A3B3F), HEX(0xF1EBDC), HEX(0x93A6A2), HEX(0x6FD0B4), HEX(0x0B2420), HEX(0xE4BE78), HEX(0x15463F), HEX(0x0C2527), HEX(0xF6F0DE), HEX(0x9CC7B8)},
 {"Nila",   HEX(0x10152B), HEX(0x1A2140), HEX(0x262F58), HEX(0x303A63), HEX(0xF0EEF8), HEX(0x9CA3C6), HEX(0x9DB4FF), HEX(0x10152B), HEX(0xEBC27A), HEX(0x2C3A7C), HEX(0x151B3D), HEX(0xF5F1E6), HEX(0xB3BFEC)},
};
#define P (&PAL[sv.theme])
#define DARK (sv.theme >= 2)
/* warna tajwid: terang, gelap */
static const u32 TJ[R_COUNT][2] = {
 [R_GHUNNAH] = {HEX(0xC45A00), HEX(0xFFA552)}, [R_IDGHAM_BIGHUNNAH] = {HEX(0xB0207E), HEX(0xFF8AD0)}, [R_IDGHAM_BILAGHUNNAH] = {HEX(0x6B4BC4), HEX(0xBBA4FF)},
 [R_IKHFA] = {HEX(0x15803D), HEX(0x74DD8C)}, [R_IQLAB] = {HEX(0x0079A8), HEX(0x5CCBF5)}, [R_IKHFA_SYAFAWI] = {HEX(0x6C7A00), HEX(0xCFDC5A)}, [R_IDGHAM_MIMI] = {HEX(0xC2457A), HEX(0xFFA3C4)},
 [R_QALQALAH_SUGRA] = {HEX(0x1F55D6), HEX(0x86B0FF)}, [R_QALQALAH_KUBRA] = {HEX(0x1F55D6), HEX(0x86B0FF)},
 [R_MAD_WAJIB] = {HEX(0xCF1F35), HEX(0xFF7F86)}, [R_MAD_JAIZ] = {HEX(0xA8571C), HEX(0xF0A878)}, [R_MAD_LAZIM] = {HEX(0x8A0F33), HEX(0xFF5C8D)},
 [R_MAD_ARID] = {HEX(0x927000), HEX(0xEBCB55)}, [R_MAD_LIN] = {HEX(0x927000), HEX(0xEBCB55)}, [R_MAD_IWAD] = {HEX(0x927000), HEX(0xEBCB55)},
 [R_IDGHAM_LAIN] = {HEX(0x7C3AA8), HEX(0xD9A0F5)}, [R_SYAMSIYAH] = {HEX(0x8D9A92), HEX(0x73847F)},
 [R_NUN_WIQAYAH] = {HEX(0x00807A), HEX(0x5FE0D2)}, [R_SAKTAH] = {HEX(0x00807A), HEX(0x5FE0D2)}, [R_IMALAH] = {HEX(0x00807A), HEX(0x5FE0D2)}, [R_ISYMAM] = {HEX(0x00807A), HEX(0x5FE0D2)},
 [R_TASHIL] = {HEX(0x00807A), HEX(0x5FE0D2)}, [R_SIN_KECIL] = {HEX(0x00807A), HEX(0x5FE0D2)}, [R_SAJDAH] = {HEX(0x9A6B12), HEX(0xE4BE78)},
};
static u32 rcol(int r) { u32 c = r < R_COUNT ? TJ[r][DARK] : 0; return c ? c : P->mute; }

/* ================= gambar dasar ================= */
enum { F11, F13, F14, F16, F19, F13B, F18B, F28B };
static int minv(int a, int b) { return a < b ? a : b; }
static int maxv(int a, int b) { return a > b ? a : b; }
static void icon(int id, int x, int y, u32 c) { const u8 *r = IC_RECT[id]; gfx_spr(&TI, r[0], r[1], r[2], r[3], x, y, c); }
static void rrect(int x, int y, int w, int h, int r, u32 c) {
    static const u8 R[] = {2, 3, 4, 6, 8, 10, 12, 14}; int k = 7;
    r = minv(r, minv(w, h) / 2); while (k && R[k] > r) k--;
    r = R[k]; if (w < 2 * r || h < 2 * r) { gfx_rect(x, y, w, h, c); return; }
    const u8 *q = IC_RECT[IC_DISC2 + k];
    gfx_spr(&TI, q[0], q[1], r, r, x, y, c); gfx_spr(&TI, q[0] + r, q[1], r, r, x + w - r, y, c);
    gfx_spr(&TI, q[0], q[1] + r, r, r, x, y + h - r, c); gfx_spr(&TI, q[0] + r, q[1] + r, r, r, x + w - r, y + h - r, c);
    gfx_rect(x + r, y, w - 2 * r, r, c); gfx_rect(x, y + r, w, h - 2 * r, c); gfx_rect(x + r, y + h - r, w - 2 * r, r, c);
}
static const LGl *lg(int f, u8 c) { return &LG[f * 256 + c]; }
#define UP(v) (((v) + SCALE - 1) / SCALE)                  /* piksel layar -> satuan tata letak, ke atas */
static int glyph(int f, u8 c, int x, int y, u32 col) {      /* x: piksel layar */
    const LGl *g = lg(f, c); if (g->w && y > -20 && y < SH + 30) px_spr(&LX[g->page], g->u, g->v, g->w, g->h, x + g->l, y * SCALE - g->t, col); return g->adv;
}
static int tw(int f, const char *s) { int w = 0; for (; *s; s++) w += lg(f, *s)->adv; return UP(w); }
static int txt(int f, int x, int y, const char *s, u32 c) { x *= SCALE; for (; *s; s++) x += glyph(f, *s, x, y, c); return UP(x); }
static void txtr(int f, int x, int y, const char *s, u32 c) { txt(f, x - tw(f, s), y, s, c); }
static void txtc(int f, int x, int y, const char *s, u32 c) { txt(f, x - tw(f, s) / 2, y, s, c); }
/* paragraf; \1n\2 = penanda catatan kaki; mask = sorotan hasil cari. Mengembalikan jumlah baris */
static int para(int f, int x, int y, int w, int lh, const char *s, u32 col, int draw, const u8 *mask, int maxl) {
    int lines = 0; const char *b = s;
    while (*b) {
        const char *p = b, *brk = 0; int cw = 0, sup = 0;
        for (; *p && *p != '\n'; p++) {
            if (*p == 1) { sup = 1; continue; } if (*p == 2) { sup = 0; continue; }
            int a = lg(sup ? F11 : f, *p)->adv;
            if (cw + a > w * SCALE && *p != ' ') break;
            cw += a; if (*p == ' ' || *p == '-') brk = p + 1;
        }
        const char *e = (!*p || *p == '\n') ? p : brk && brk > b ? brk : p > b ? p : p + 1;
        if (draw && y > -lh && y < SH + lh) {
            int cx = x * SCALE; sup = 0;
            for (const char *q = b; q < e; q++) {
                if (*q == 1) { sup = 1; continue; } if (*q == 2) { sup = 0; continue; }
                if (sup) { cx += glyph(F11, *q, cx, y - 5, P->gold); continue; }
                if (mask && mask[q - s]) px_rect(cx, (y - lh * 3 / 4 + 1) * SCALE, lg(f, *q)->adv, (lh - 3) * SCALE, ALPHA(P->gold, DARK ? 90 : 70));
                cx += glyph(f, *q, cx, y, col);
            }
        }
        y += lh; lines++; b = e; if (*b == '\n') b++;
        if (maxl && lines >= maxl) break;
    }
    return lines;
}
/* ---- Arab ---- */
static const int APX[3] = {26, 32, 40}, ALH[3] = {52, 62, 76}, ABASE[3] = {35, 42, 52};
static int aw(int z, int id) { return UP(AR[z].r[id].w); }
static void arun(int z, int id, int xr, int base, u32 force) {
    if (base < -60 || base > SH + 70) return;
    const ARun *r = &AR[z].r[id]; int x0 = xr * SCALE - r->w; const AEnt *e = AR[z].e + r->off;
    u32 ink = P->ink, sign = P->gold;
    for (int i = 0; i < r->n; i++, e++) {
        const AGl *g = &AR[z].g[e->g];
        u32 c = force ? force : e->c == SIGN_COLOR ? sign : e->c && sv.tajwid ? rcol(e->c) : ink;
        px_spr(&AR[z].t[g->page], g->u, g->v, g->w, g->h, x0 + e->x + g->l, base * SCALE - e->y - g->t, c);
    }
}
static int aspace(int z) { return APX[z] * 9 / 32; }
/* token a..b dibungkus dari kanan; endmark = nomor ayat (-1 tanpa) */
static int apara(int z, int a, int b, int xr, int y, int w, int endno, int draw, u32 force) {
    int x = 0, lines = 1, sp = aspace(z);
    for (int i = a; i < b + (endno >= 0); i++) {
        int id = i < b ? TK[i] : NB[endno], ww = aw(z, id);
        if (x && x + ww > w) { x = 0; lines++; }
        if (draw) arun(z, id, xr - x, y + (lines - 1) * ALH[z] + ABASE[z], i < b ? force : P->gold);
        x += ww + sp;
    }
    return lines;
}
static int arange_w(int z, int a, int b) { int w = 0; for (int i = a; i <= b; i++) w += aw(z, TK[i]) + (i < b ? aspace(z) : 0); return w; }
static void arange(int z, int a, int b, int xr, int base, u32 force) { for (int i = a; i <= b; i++) { arun(z, TK[i], xr, base, force); xr -= aw(z, TK[i]) + aspace(z); } }

/* ================= status ================= */
enum { HOME, SURAH, JUZ, SEARCH, MARKS, GUIDE, GDET, TAJ, SET, READER, ABOUT };
static int stack[16], sp_; static int fade, dirty, frame;
#define SCR (stack[sp_])
static u32 held, down, rep; static int rept, AX, AY_;
static char toast[64]; static int toast_t;
typedef struct { int sel; float sc; } List;
static List l_home, l_surah, l_juz, l_mark, l_guide, l_taj, l_set, l_res; static float gd_sc, ab_sc; static int gd_id, gd_ex, gd_h, ab_h;
static void push(int s) { if (sp_ < 15) stack[++sp_] = s; fade = 8; dirty = 1; }
static void pop(void) { if (sp_) sp_--; fade = 8; dirty = 1; }
static void say(const char *s) { snprintf(toast, sizeof toast, "%s", s); toast_t = 100; dirty = 1; }
static void volname(char *b) { sprintf(b, sv.vol ? "+%d dB" : "%d dB", sv.vol); }
static void setvol(int v) { v = v < 0 ? 0 : v > 9 ? 9 : v; if (v != sv.vol) { sv.vol = v; aud_vol(v); TOUCH(); } dirty = 1; }      /* penguat suara, 0..+9 dB */
static void ic_vol(int x, int y, u32 c) { for (int i = 0; i < 4; i++) gfx_rect(x + i * 4, y + 9 - i * 3, 3, 4 + i * 3, c); }

/* ================= pembaca ================= */
static struct { int on, paused, s, k, r, hold, away; } pl; static const u8 REPN[5] = {1, 2, 3, 5, 0};   /* murotal; 0 = terus */
static struct { int s, cur, total, track, moved; float sc, tg; int y[290]; int menu, msel, jump, jv, hint; } R;
static char q_fold[8][24]; static int q_n;             /* istilah untuk sorotan */
#define HDR 24
#define MX 20
#define CW (SW - 2 * MX - 4)
static const int TF[3] = {F14, F16, F19}, TL[3] = {20, 23, 27};
static u8 mask[4096];
static int in_reader_hl;
static const u8 *mkmask(const char *s, int n) {
    static char fb[4096]; static u16 ix[4096]; int k = 0, skip = 0, any = 0;
    if (n > 4095) n = 4095; memset(mask, 0, n + 1);
    for (int i = 0; i < n; i++) { u8 c = s[i]; if (c == 1) skip = 1; else if (c == 2) skip = 0; else if (!skip && FO[c]) { if (FO[c] == ' ' && k && fb[k - 1] == ' ') continue; fb[k] = FO[c]; ix[k++] = i; } }
    fb[k] = 0;
    for (int t = 0; t < q_n; t++) for (char *p = fb; (p = strstr(p, q_fold[t])); p += strlen(q_fold[t])) { any = 1; int a = ix[p - fb], b = ix[p - fb + strlen(q_fold[t]) - 1]; memset(mask + a, 1, b - a + 1); }
    return any ? mask : 0;
}
static int surah_head(int y, int draw) {               /* judul surah + basmalah */
    const Sura *s = &SU[R.s]; int h = 78;
    if (draw && y > -160) {
        rrect(MX, y + 8, CW, h - 14, 10, P->h1);
        gfx_clip(MX + 4, maxv(HDR, y + 8), CW - 8, maxv(1, minv(SH, y + h - 6) - maxv(HDR, y + 8)));
        if (y + h > HDR) for (int x = MX; x < MX + CW; x += 64) for (int k = 0; k < 2; k++) gfx_spr(&TP, 0, 0, 64, 64, x, y + 8 + k * 64, ALPHA(P->hink, 20));
        gfx_clip(0, HDR, SW, SH - HDR);
        char b[80]; snprintf(b, sizeof b, "%s " CH_DOT " %s " CH_DOT " %d ayat", S_(s->mean), s->place ? "Madaniyah" : "Makkiyah", s->n);
        txt(F18B, MX + 16, y + 38, S_(s->name), P->hink); txt(F13, MX + 16, y + 57, b, P->hmute);
        arun(1, s->run, MX + CW - 18, y + 46, P->hink);
    }
    if (R.s != 0 && R.s != 8) {
        int z = 1, w = arange_w(z, AY[0].tok, AY[1].tok - 1);
        if (draw) arange(z, AY[0].tok, AY[1].tok - 1, SW / 2 + w / 2, y + h + ABASE[z] - 2, P->acc);
        h += ALH[z];
    }
    return h;
}
/* baris yang tidak boleh terpotong saat ganti halaman */
static struct { int a, b; } rw[1200]; static int nrw, rec;
static void rows(int y, int n, int h) { if (rec) for (int i = 0; i < n && nrw < 1200; i++) { rw[nrw].a = y + i * h; rw[nrw++].b = y + (i + 1) * h; } }
static int aya_block(int i, int y, int draw) {         /* i: indeks global */
    const Aya *a = &AY[i]; int y0 = y, sel = i == R.cur && SCR == READER;
    if (a->theme) {
        const Theme *t = &TH[a->theme - 1]; const char *s = S_(t->name);
        int n = para(F13B, 0, 0, CW - 20, 18, s, 0, 0, 0, 0);
        if (draw) { gfx_rect(MX, y + 14, 3, n * 18 + 2, P->gold); para(F13B, MX + 12, y + 27, CW - 20, 18, s, P->gold, 1, 0, 0); }
        rows(y + 6, 1, n * 18 + 16 + 8 + ALH[sv.ar]);        /* judul tema menempel ke baris Arab pertama */
        y += n * 18 + 22;
    }
    int h = R.y[i - SU[R.s].first + 1] - R.y[i - SU[R.s].first] - (y - y0);
    if (draw && sel) { int a0 = maxv(y + 3, -40), b0 = minv(y + h - 3, SH + 40); if (b0 - a0 > 24) { rrect(MX - 12, a0, CW + 26, b0 - a0, 10, P->sel); } }
    else if (draw && y + h - 1 > 0 && y + h - 1 < SH) gfx_rect(MX, y + h - 1, CW, 1, P->line);
    y += 8;
    { int n = apara(sv.ar, a->tok, AY[i + 1].tok, MX + CW, y, CW, a->no, draw, 0), k = a->theme != 0; rows(y + k * ALH[sv.ar], n - k, ALH[sv.ar]); y += n * ALH[sv.ar] + 6; }
    int f = TF[sv.tr], lh = TL[sv.tr];
    if (sv.showlt) { int n = para(f, MX, y + lh * 3 / 4, CW, lh, S_(a->lt), P->acc, draw, 0, 0); rows(y, n, lh); y += n * lh + 5; }
    if (sv.showtr) {
        const char *s = S_(a->tr);
        int n = para(f, MX, y + lh * 3 / 4, CW, lh, s, P->ink, draw, draw && in_reader_hl && q_n ? mkmask(s, strlen(s)) : 0, 0); rows(y, n, lh); y += n * lh;
        if (sv.shownote) for (int k = a->note; k < AY[i + 1].note; k++) {
            char b[8]; snprintf(b, sizeof b, "%u", (unsigned)NO[k].n); int nw = tw(F11, b) + 6; y += 5;
            if (draw) txt(F11, MX, y + 11, b, P->gold);
            n = para(F13, MX + nw, y + 13, CW - nw, 18, S_(NO[k].text), P->mute, draw, 0, 0); rows(y, n, 18); y += n * 18;
        }
    }
    if (draw && bm_find(i) >= 0) icon(IC_MARKF, SW - 21, y0 + (a->theme ? y0 * 0 : 0) + 6, P->gold);
    return y + 12 - y0;
}
#define LOC(i) ((i) - SU[R.s].first)
static int maxsc(void) { return maxv(0, R.total - (SH - HDR) + 24); }
static float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static void layout(void) {
    int y = surah_head(0, 0); memset(R.y, 0, sizeof R.y);
    for (int k = 0; k < SU[R.s].n; k++) { R.y[k] = y; y += aya_block(SU[R.s].first + k, 0, 0); }
    R.y[SU[R.s].n] = R.total = y;
}
static void setlast(void) { if (R.track && (sv.last != R.cur || !sv.started)) { sv.last = R.cur; sv.started = 1; TOUCH(); } }
static void focus(int i, int snap) {
    R.cur = i; int k = LOC(i);
    R.tg = clampf(k ? R.y[k] - 4 : 0, 0, maxsc()); if (snap) R.sc = R.tg; setlast();
}
static void load_surah(int s, int aya, int snap) { R.s = s; layout(); focus(SU[s].first + aya, snap); fade = 8; }
static void open_reader(int i, int track, int hl) {
    R.track = track; R.moved = 0; R.menu = R.jump = 0; R.hint = 300; in_reader_hl = hl;
    push(READER); load_surah(AY[i].sura - 1, LOC(i) * 0 + i - SU[AY[i].sura - 1].first, 1);
}
static void toggle_bm(int i) {
    int k = bm_find(i);
    if (k >= 0) { memmove(sv.bm + k, sv.bm + k + 1, (sv.nbm - k - 1) * 2); sv.nbm--; say("Penanda dihapus"); }
    else if (sv.nbm >= MAXBM) { say("Penanda penuh (maksimal 199)"); return; }
    else { memmove(sv.bm + 1, sv.bm, sv.nbm * 2); sv.bm[0] = i; sv.nbm++; say("Penanda disimpan"); }
    TOUCH(); app_flush();
}
static void moved(void) { if (++R.moved >= 5) R.track = 1; setlast(); R.hint = 0; }
static void step(int d) {
    int k = LOC(R.cur), n = SU[R.s].n, vh = SH - HDR; float top = R.tg, bot = R.tg + vh;
    if (d > 0) {
        if (R.y[k + 1] > bot + 2 && R.y[k + 1] - R.y[k] > vh - 8) { R.tg = clampf(R.tg + 120, 0, minv(maxsc(), R.y[k + 1] - vh + 4)); return; }
        if (k + 1 < n) { focus(R.cur + 1, 0); moved(); }
        else if (R.tg < maxsc() - 1) R.tg = maxsc();
        else if (R.s < 113) { load_surah(R.s + 1, 0, 1); moved(); }
    } else {
        if (R.y[k] < top - 2 && R.y[k + 1] - R.y[k] > vh - 8) { R.tg = maxv(R.tg - 120, R.y[k] - 4); return; }
        if (k) { focus(R.cur - 1, 0); k--; if (R.y[k + 1] - R.y[k] > vh - 8) R.tg = clampf(R.y[k + 1] - vh + 4, 0, maxsc()); moved(); }
        else if (R.tg > 0) R.tg = 0;
    }
}
static void follow(void) {                             /* pilih ayat yang berada di garis baca */
    float at = R.tg + (R.tg >= maxsc() - 1 ? SH - HDR - 30 : 70); int k = 0, n = SU[R.s].n; while (k + 1 < n && R.y[k + 1] <= at) k++;
    if (SU[R.s].first + k != R.cur) { R.cur = SU[R.s].first + k; moved(); }
}

/* L/R = balik halaman; baris terakhir yang sudah terbaca ikut terbawa supaya bacaan tidak terputus */
static void page(int d) {
    int mk = -1;                                       /* baris pertama yang belum terbaca */
    int n = SU[R.s].n, f0 = SU[R.s].first, vh = SH - HDR - (pl.on || (R.hint > 0 && d > 0) ? 22 : 0), top = (int)R.tg, t = -1;
    nrw = 0; rec = 1; { int h = surah_head(0, 0); rows(0, 1, 78); if (h > 78) rows(78, 1, h - 78); }
    for (int k = 0; k < n; k++) if (R.y[k + 1] > top - vh - 200 && R.y[k] < top + 2 * vh) aya_block(f0 + k, R.y[k], 0);
    rec = 0;
    if (d > 0) {
        for (int i = 0; i < nrw && t < 0; i++) if (rw[i].b > top + vh && rw[i].a > top + 12) t = rw[i].a;
        if (t < 0) { if (R.s < 113) load_surah(R.s + 1, 0, 1); else { say("Akhir Al-Qur" CH_APOS "an"); return; } moved(); return; }
        int l = t, near = -1; for (int i = 0; i < nrw; i++) { int a = rw[i].a; if (a >= l || a <= top + 12) continue; if (l - a <= 56 && a < t) t = a; if (a > near) near = a; }      /* satu baris Arab atau dua baris terjemahan */
        if (t == l && near >= 0 && l - near <= vh * 45 / 100) t = near; if (t < l) mk = l;
    } else {
        if (top <= 4) {                                /* halaman terakhir surah sebelumnya */
            if (!R.s) return; load_surah(R.s - 1, 0, 1); R.tg = R.total; R.hint = 0; page(-1); R.sc = R.tg; return;
        }
        int rb = top + 20; for (int i = 0; i < nrw; i++) if (rw[i].a >= top - 2) { rb = minv(rw[i].b, top + vh * 45 / 100); break; }      /* baris teratas tetap tampak di bawah */
        for (int i = 0; i < nrw && t < 0; i++) if (rw[i].a >= rb - vh) t = rw[i].a;
        if (t < 0 || t >= top) t = maxv(0, top - vh);
    }
    int pad = 1; for (int i = 0; i < nrw; i++) if (rw[i].a == t && rw[i].b - t > 40) pad = 10;     /* ruang untuk tanda waqaf */
    int nt = maxv(0, t - pad), e = 0; vh = SH - HDR - (pl.on ? 22 : 0); for (int i = 0; i < nrw; i++) if (rw[i].b <= nt + vh && rw[i].b > e) e = rw[i].b;
    if (e) { e = maxv(0, e + 3 - vh); if (e < nt && nt - e < vh * 45 / 100 && (d < 0 || (e > top + 24 && (mk < 0 || mk - e <= vh * 7 / 10)))) nt = e; }      /* tepi bawah jatuh di akhir baris utuh */
    R.tg = nt; int k = 0; while (k + 1 < n && R.y[k + 1] <= R.tg + 12) k++;
    R.cur = f0 + k; moved();
}

/* ---- murotal ---- */
static void pl_stop(void) { if (pl.on) { aud_stop(); pl.on = 0; dirty = 1; } }
static void pl_play(int k) {                           /* k: ayat lokal, -1 = basmalah */
    if (!pl.on || pl.s != R.s) { if (!aud_open(R.s, SU[R.s].n)) { pl_stop(); say("Murotal surah ini belum disalin"); return; } }
    pl.on = 1; pl.s = R.s; pl.k = k; pl.r = pl.paused = pl.hold = pl.away = 0; aud_play(k + 1); aud_pause(0); dirty = 1;
}
static void pl_from(int k) { pl_play(k == 0 && R.s != 0 && R.s != 8 ? -1 : k); }
static void pl_toggle(void) {
    int k = LOC(R.cur);
    if (!pl.on || pl.s != R.s) pl_from(k); else if (pl.paused && pl.k >= 0 && pl.k != k) pl_play(k);
    else { pl.paused = !pl.paused; aud_pause(pl.paused); } dirty = 1;
}
static void pl_tick(void) {
    if (!pl.on) return;
    if (SCR != READER) { if (!pl.away) { pl.away = 1; aud_pause(1); } return; }
    if (pl.s != R.s) { pl_stop(); return; }
    if (pl.away) { pl.away = 0; aud_pause(pl.paused); }
    if (pl.paused) return;
    int f = SU[R.s].first, n = SU[R.s].n;
    if (!aud_busy()) {
        if (pl.k >= 0 && (!REPN[sv.rep] || ++pl.r < REPN[sv.rep])) { aud_play(pl.k + 1); return; }
        if (pl.k + 1 < n) { pl.k++; pl.r = pl.hold = 0; aud_play(pl.k + 1); if (R.cur != f + pl.k) { focus(f + pl.k, 0); moved(); } dirty = 1; }
        else if (R.s < 113 && aud_open(R.s + 1, SU[R.s + 1].n)) { load_surah(R.s + 1, 0, 1); moved(); pl.s = -1; pl_from(0); }
        else pl_stop();
        return;
    }
    if (!pl.hold && pl.k >= 0 && frame % 12 == 0) {    /* ayat panjang: halaman mengikuti perkiraan baris yang dibaca */
        const Aya *a = &AY[f + pl.k]; int y = R.y[pl.k] + 8; if (a->theme) y += para(F13B, 0, 0, CW - 20, 18, S_(TH[a->theme - 1].name), 0, 0, 0, 0) * 18 + 22;
        int nl = apara(sv.ar, a->tok, AY[f + pl.k + 1].tok, 0, 0, CW, a->no, 0, 0), l = minv(nl - 1, aud_pm() * nl / 1000); y += l * ALH[sv.ar];
        if (y + ALH[sv.ar] > R.tg + SH - HDR - 22) { R.tg = y - 10; dirty = 1; }
    }
}

/* ================= pencarian ================= */
typedef struct { u8 kind; u16 idx; } Hit;              /* 0 surah, 1 ayat, 2 juz, 3 ayat via Latin */
static Hit hits[NA + 200]; static int nhit, ntext; static char qs[40]; static int qlen, kx, ky = 1, res_focus, q_wait;
static const char *KB[4] = {"1234567890", "qwertyuiop", "asdfghjkl:", "zxcvbnm\x1e \x1f"};
static void loose(const char *s, char *o, int max) {   /* samakan ragam ejaan nama surah */
    int n = 0; char p = 0;
    for (; *s && n < max - 1; s++) {
        char c = *s, d = s[1];
        if (c == ' ') { p = 0; continue; }
        if (c == 'q') c = 'k'; if (c == 'v') c = 'f'; if (c == 'z') c = 's';
        if (c == 'd' && d == 'z') { c = 's'; s++; } else if ((c == 's' || c == 't') && (d == 'h' || d == 'y' || d == 's')) { c = c == 't' && d == 'h' ? 't' : 's'; s++; }
        else if ((c == 'k' || c == 'd' || c == 'g') && d == 'h') { s++; }
        if (c == 'o') c = 'u'; if (c == 'e') c = 'i';
        if (c != p) o[n++] = c; p = c;
    }
    o[n] = 0;
}
static int name_hit(int s, const char *lq, int pass) {
    char k[160]; const char *p = S_(SU[s].key), *m; loose(p, k, sizeof k); m = strstr(k, lq);
    int early = m && m - k <= 3; return pass == 0 ? early : m && !early;
}
static void addhit(int k, int i) { if (nhit < NA + 200) { hits[nhit].kind = k; hits[nhit++].idx = i; } }
static void search(void) {
    nhit = ntext = q_n = 0; l_res.sel = 0; l_res.sc = 0;
    char f[48], *tk[8], raw[48]; int n = 0, k = 0;
    for (int i = 0; i < qlen; i++) { u8 c = FO[(u8)qs[i]]; if (!c) continue; if (c == ' ' && (!k || f[k - 1] == ' ')) continue; f[k++] = c; }
    while (k && f[k - 1] == ' ') k--; f[k] = 0; strcpy(raw, f);
    if (!k) { static const u16 pop_[][2] = {{2, 255}, {36, 0}, {67, 0}, {18, 0}, {56, 0}, {55, 0}, {2, 286}, {59, 22}}; for (int i = 0; i < 8; i++) { int s = pop_[i][0] - 1; if (pop_[i][1]) addhit(1, SU[s].first + pop_[i][1] - 1); else addhit(0, s); } return; }
    for (char *p = strtok(raw, " "); p && n < 8; p = strtok(0, " ")) tk[n++] = p;
    int num = 0, isnum[8]; for (int i = 0; i < n; i++) { isnum[i] = strspn(tk[i], "0123456789") == strlen(tk[i]); num += isnum[i]; }
    if (n >= 1 && isnum[0]) {
        int a = atoi(tk[0]); if (a >= 1 && a <= 114) {
            if (n >= 2 && isnum[1]) { int b = atoi(tk[1]); if (b >= 1 && b <= SU[a - 1].n) addhit(1, SU[a - 1].first + b - 1); }
            else if (n == 1) { addhit(0, a - 1); if (a <= 30) addhit(2, a - 1); }
        }
    } else if (n == 2 && !strcmp(tk[0], "juz") && isnum[1]) { int a = atoi(tk[1]); if (a >= 1 && a <= 30) addhit(2, a - 1); }
    else {
        char nm[48] = "", lq[48]; int nn = num && isnum[n - 1] ? n - 1 : n, s0 = nn > 1 && (!strcmp(tk[0], "surat") || !strcmp(tk[0], "surah") || !strcmp(tk[0], "qs"));
        for (int i = s0; i < nn; i++) { strcat(nm, tk[i]); }
        loose(nm, lq, sizeof lq);
        if (strlen(lq) >= 2) for (int p = 0, c = 0; p < 2; p++) for (int s = 0; s < 114 && c < 8; s++) if (name_hit(s, lq, p)) {
            if (nn < n) { int b = atoi(tk[n - 1]); if (b >= 1 && b <= SU[s].n) { addhit(1, SU[s].first + b - 1); c++; } } else { addhit(0, s); c++; }
        }
    }
    if (k >= 3 && num < n) {
        for (int i = 0; i < n; i++) if (strlen(tk[i]) >= 2 || n == 1) snprintf(q_fold[q_n++], 24, "%s", tk[i]);
        int nav = nhit;
        static char lf[48], lb[4096]; loose(f, lf, sizeof lf);
        for (int lat = 0; lat < 2 && nhit == nav; lat++) {
            static u8 st[NA];
            if (lat) q_n = 0;
            for (int i = 0; i < NA; i++) {
                if (lat) { loose(S_(AY[i].ltf), lb, sizeof lb); st[i] = strstr(lb, lf) ? 2 : 0; continue; }     /* transliterasi: abaikan spasi */
                const char *t = S_(AY[i].trf); int ok = 1; for (int j = 0; j < q_n && ok; j++) ok = strstr(t, q_fold[j]) != 0;
                st[i] = 0; if (ok) { const char *m = strstr(t, f); st[i] = m && (m == t || m[-1] == ' ') ? 2 : 1; }
            }
            for (int w = 2; w; w--) for (int i = 0; i < NA; i++) if (st[i] == w) addhit(lat ? 3 : 1, i);
        }
        ntext = nhit - nav;
    }
}

/* ================= daftar umum ================= */
static int listnav(List *l, int n, int page) {
    int o = l->sel; if (!n) { l->sel = 0; return 0; }
    if (rep & K_DOWN) l->sel = l->sel + 1 < n ? l->sel + 1 : (down & K_DOWN) ? 0 : l->sel;
    if (rep & K_UP) l->sel = l->sel ? l->sel - 1 : (down & K_UP) ? n - 1 : 0;
    if (rep & (K_R | K_RIGHT)) l->sel = minv(n - 1, l->sel + page);
    if (rep & (K_L | K_LEFT)) l->sel = maxv(0, l->sel - page);
    static int ac; if (AY_) { ac += AY_; if (ac > 500 || ac < -500) { l->sel = (int)clampf(l->sel + (ac > 0 ? 1 : -1), 0, n - 1); ac = 0; } } else ac = 0;
    return o != l->sel;
}
static void ease(float *v, float t) { float d = t - *v; if (d < .5f && d > -.5f) { if (*v != t) { *v = t; dirty = 1; } } else { *v += d * .28f; dirty = 1; } }
static int t_free;                                     /* digulir jari: jangan tarik balik ke pilihan */
static void listscroll(List *l, int n, int rh, int vh) {
    if (t_free) return;
    float t = clampf(l->sel * rh - (vh - rh) / 2, 0, maxv(0, n * rh - vh)); ease(&l->sc, t);
}
static void bar(int y, int vh, float sc, int total) {
    if (total <= vh) return; int h = maxv(18, vh * vh / total), p = (int)((vh - h) * clampf(sc / (total - vh), 0, 1)); rrect(SW - 5, y + p, 3, h, 2, ALPHA(P->acc, 130));
}
static void header(const char *t, const char *r) {
    gfx_rect(0, 0, SW, 30, P->bg); txt(F18B, 16, 22, t, P->ink); if (r) txtr(F13, SW - 16, 21, r, P->mute); gfx_rect(16, 30, SW - 32, 1, P->line);
}
typedef struct { int ic; const char *t; } Hint;
static struct { int x0, x1; u32 k; } hz[8]; static int nhz, touched;      /* petunjuk di bilah bawah juga berfungsi sebagai tombol sentuh */
static u32 hkey(int ic) { return ic == IC_BX ? K_X : ic == IC_BO ? K_O : ic == IC_BS ? K_S : ic == IC_BT ? K_T : ic == -1 ? K_R : ic == -2 ? K_START : ic == -3 ? K_SELECT : ic == IC_LR ? K_RIGHT : 0; }
static void zone(int x0, int x1, u32 k) { if (nhz < 8) { hz[nhz].x0 = x0; hz[nhz].x1 = x1; hz[nhz++].k = k; } }
static void hints(const Hint *h, int n) {
    gfx_rect(0, SH - 22, SW, 22, P->bg); int x = 14; nhz = 0;
    for (int i = 0; i < n; i++) { int zx = x; if (h[i].ic >= 0) { icon(h[i].ic, x, SH - 18, P->acc); x += 18; } else { const char *l = h[i].ic == -1 ? "L/R" : h[i].ic == -3 ? "SELECT" : "START"; int w = tw(F11, l) + 8; rrect(x, SH - 18, w, 14, 4, P->line); txt(F11, x + 4, SH - 7, l, P->acc); x += w + 4; } x = txt(F11, x, SH - 7, h[i].t, P->mute) + 13; zone(zx - 6, x - 7, hkey(h[i].ic)); }
}
#define HINTS(...) do { static const Hint h_[] = {__VA_ARGS__}; hints(h_, sizeof h_ / sizeof *h_); } while (0)
#define LTOP 32
#define LVH (SH - LTOP - 22)
static void ref(char *b, int n, int i) { snprintf(b, n, "%s : %d", S_(SU[AY[i].sura - 1].name), AY[i].no); }

/* ---- beranda ---- */
static const struct { int ic; const char *t, *d; int scr; } HM[6] = {
    {IC_SURAH, "Surah", "114 surah", SURAH}, {IC_JUZ, "Juz", "30 juz", JUZ}, {IC_SEARCH, "Cari", "surah, ayat, atau kata terjemahan", SEARCH},
    {IC_MARK, "Penanda", 0, MARKS}, {IC_TAJ, "Belajar tajwid", "hukum bacaan dan tanda waqaf", GUIDE}, {IC_GEAR, "Pengaturan", "tema, huruf, tampilan", SET}};
static void draw_home(void) {
    const int W = 214; int i = sv.started ? sv.last : 0; const Aya *a = &AY[i]; const Sura *s = &SU[a->sura - 1]; char b[64];
    gfx_grad(0, 0, W, SH, P->h1, P->h2);
    gfx_clip(0, 0, W, SH); for (int y = 0; y < SH; y += 64) for (int x = 0; x < W; x += 64) gfx_spr(&TP, 0, 0, 64, 64, x, y, ALPHA(P->hink, 16)); gfx_clip(0, 0, 0, 0);
    txt(F18B, 18, 34, "Tilawah", P->hink); txt(F11, W - 18 - tw(F11, VERSI), 34, VERSI, P->hmute); txt(F11, 18, 50, "Al-Qur" CH_APOS "an & terjemahan Kemenag", P->hmute);
    arun(2, s->run, W - 18, 122, P->hink);
    txt(F13, 18, 160, sv.started ? "Lanjutkan membaca" : "Mulai membaca", P->hmute);
    txt(F18B, 18, 181, S_(s->name), P->hink);
    snprintf(b, sizeof b, "Ayat %d dari %d " CH_DOT " Juz %d", a->no, s->n, a->juz); txt(F13, 18, 199, b, P->hmute);
    rrect(18, 209, W - 36, 4, 2, ALPHA(P->hink, 50)); rrect(18, 209, maxv(4, (W - 36) * a->no / s->n), 4, 2, HEX(0xE9C46A));
    int on = l_home.sel == 0; if (on) { rrect(18, 225, W - 36, 30, 8, P->hink); } else { rrect(18, 225, W - 36, 30, 8, ALPHA(P->hink, 45)); }
    u32 c = on ? P->h2 : P->hink; const char *t = sv.started ? "Lanjut baca" : "Buka Al-F" CH_AA "ti" CH_HH "ah"; int w = tw(F13B, t); txt(F13B, W / 2 - w / 2 - 9, 245, t, c); icon(IC_BX, W / 2 + w / 2 - 3, 233, c);
    for (int k = 0; k < 6; k++) {
        int y = 13 + k * 41, se = l_home.sel == k + 1; if (se) rrect(W + 12, y, SW - W - 24, 40, 10, P->sel);
        icon(HM[k].ic, W + 24, y + 9, se ? P->acc : P->mute); txt(F16, W + 58, y + 18, HM[k].t, P->ink);
        if (HM[k].d) txt(F11, W + 58, y + 32, HM[k].d, P->mute); else { snprintf(b, sizeof b, sv.nbm ? "%d ayat tersimpan" : "belum ada", sv.nbm); txt(F11, W + 58, y + 32, b, P->mute); }
        if (se) icon(IC_RIGHT, SW - 32, y + 13, P->acc);
    }
}
static void upd_home(void) {
    int o = l_home.sel;
    if (rep & K_DOWN) l_home.sel = l_home.sel == 0 ? 1 : l_home.sel % 6 + 1;
    if (rep & K_UP) l_home.sel = l_home.sel == 0 ? 6 : l_home.sel == 1 ? 6 : l_home.sel - 1;
    if (down & K_LEFT) l_home.sel = 0;
    if (down & K_RIGHT && !l_home.sel) l_home.sel = 1;
    if (o != l_home.sel) dirty = 1;
    if (down & K_X) { if (!l_home.sel) open_reader(sv.started ? sv.last : 0, 1, 0); else { int s = HM[l_home.sel - 1].scr; if (s == SEARCH) { res_focus = 0; search(); } if (s == SURAH && sv.started) l_surah.sel = AY[sv.last].sura - 1; push(s); } }
    if (down & K_S) push(SEARCH), res_focus = 0, search();
}
/* ---- surah, juz, penanda ---- */
static int rowvis(int y, int rh) { return y + rh > LTOP && y < SH - 22; }
static void badge(int x, int y, int n, int se) { char b[8]; snprintf(b, sizeof b, "%d", n); icon(IC_STAR, x, y, se ? P->acc : ALPHA(P->gold, 170)); txtc(F11, x + 15, y + 19, b, P->ink); }
static void draw_surah(void) {
    const int rh = 44; gfx_clip(0, LTOP, SW, LVH);
    for (int i = 0; i < 114; i++) {
        int y = LTOP + i * rh - (int)l_surah.sc; if (!rowvis(y, rh)) continue; const Sura *s = &SU[i]; int se = i == l_surah.sel; char b[80];
        if (se) rrect(10, y + 2, SW - 24, rh - 4, 10, P->sel);
        badge(20, y + 7, i + 1, se); txt(F16, 62, y + 20, S_(s->name), P->ink);
        snprintf(b, sizeof b, "%s " CH_DOT " %s " CH_DOT " %d ayat", S_(s->mean), s->place ? "Madaniyah" : "Makkiyah", s->n); txt(F11, 62, y + 35, b, P->mute);
        arun(0, s->run, SW - 28, y + 28, se ? P->acc : P->ink);
    }
    gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, l_surah.sc, 114 * rh); header("Surah", 0); HINTS({IC_BX, "Buka"}, {-1, "Loncat"}, {IC_BS, "Cari"}, {IC_BO, "Kembali"});
}
static void draw_juz(void) {
    const int rh = 44; gfx_clip(0, LTOP, SW, LVH);
    for (int i = 0; i < 30; i++) {
        int y = LTOP + i * rh - (int)l_juz.sc; if (!rowvis(y, rh)) continue; int se = i == l_juz.sel, a = JZ[i], e = i < 29 ? JZ[i + 1] - 1 : NA - 1; char b[80], c[40], d[40];
        if (se) rrect(10, y + 2, SW - 24, rh - 4, 10, P->sel);
        badge(20, y + 7, i + 1, se); snprintf(b, sizeof b, "Juz %d", i + 1); txt(F16, 62, y + 20, b, P->ink);
        ref(c, sizeof c, a); ref(d, sizeof d, e); snprintf(b, sizeof b, "%s " CH_DASH " %s", c, d); txt(F11, 62, y + 35, b, P->mute);
        int t0 = AY[a].tok, t1 = t0; while (t1 + 1 < (int)AY[a + 1].tok && arange_w(0, t0, t1 + 1) < 170) t1++; arange(0, t0, t1, SW - 28, y + 28, se ? P->acc : P->ink);
    }
    gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, l_juz.sc, 30 * rh); header("Juz", 0); HINTS({IC_BX, "Buka"}, {-1, "Loncat"}, {IC_BO, "Kembali"});
}
static void aya_row(int i, int y, int rh, int se, int lat) {     /* baris ayat dengan cuplikan */
    char b[48]; ref(b, sizeof b, i); if (se) rrect(10, y + 2, SW - 24, rh - 4, 10, P->sel);
    txt(F13B, 22, y + 18, b, P->acc); const char *s = S_(lat ? AY[i].lt : AY[i].tr); int n = strlen(s), st = 0; const u8 *m = q_n ? mkmask(s, n) : 0;
    if (m) { while (!m[st]) st++; if (st < 50 || n < 110) st = 0; else { st -= 28; while (st && s[st - 1] != ' ') st--; } }
    int x = 22; if (st) x = txt(F13, x, y + 35, CH_ELL, P->mute);
    para(F13, x, y + 35, SW - 50 - (x - 22), 17, s + st, P->ink, 1, m ? m + st : 0, rh > 50 ? 2 : 1);
}
static void draw_marks(void) {
    const int rh = 62; int q = q_n; q_n = 0; gfx_clip(0, LTOP, SW, LVH);
    for (int i = 0; i < sv.nbm; i++) { int y = LTOP + i * rh - (int)l_mark.sc; if (rowvis(y, rh)) aya_row(sv.bm[i], y, rh, i == l_mark.sel, 0); }
    gfx_clip(0, 0, 0, 0); q_n = q;
    if (!sv.nbm) { icon(IC_MARK, SW / 2 - 11, 96, P->mute); txtc(F16, SW / 2, 142, "Belum ada penanda", P->ink); txtc(F13, SW / 2, 162, "Saat membaca, tekan segitiga untuk menyimpan ayat.", P->mute); }
    bar(LTOP + 4, LVH - 8, l_mark.sc, sv.nbm * rh); char b[24]; snprintf(b, sizeof b, "%d ayat", sv.nbm); header("Penanda", b);
    if (sv.nbm) HINTS({IC_BX, "Buka"}, {IC_BT, "Hapus"}, {IC_BO, "Kembali"}); else HINTS({IC_BO, "Kembali"});
}
/* ---- cari ---- */
static void draw_hit(int i, int y, int rh, int se) {
    const Hit *h = &hits[i]; char b[64]; int k = h->idx;
    if (h->kind == 1 || h->kind == 3) { aya_row(k, y, rh, se, h->kind == 3); return; }
    if (se) rrect(10, y + 2, SW - 24, rh - 4, 10, P->sel);
    icon(h->kind == 0 ? IC_SURAH : IC_JUZ, 22, y + rh / 2 - 11, P->acc);
    if (h->kind == 0) { snprintf(b, sizeof b, "%s " CH_DOT " %d ayat", S_(SU[k].mean), SU[k].n); txt(F16, 56, y + rh / 2 - 1, S_(SU[k].name), P->ink); txt(F11, 56, y + rh / 2 + 14, b, P->mute); arun(0, SU[k].run, SW - 28, y + rh / 2 + 6, P->ink); }
    else { snprintf(b, sizeof b, "Juz %d", k + 1); txt(F16, 56, y + rh / 2 - 1, b, P->ink); ref(b, sizeof b, JZ[k]); txt(F11, 56, y + rh / 2 + 14, b, P->mute); }
}
#define KTOP 160
static void draw_search(void) {
    int top = 42, bot = res_focus ? SH - 22 : KTOP - 6, rh = 44; char b[64];
    gfx_clip(0, top, SW, bot - top);
    for (int i = 0; i < nhit; i++) { int y = top + i * rh - (int)(res_focus ? l_res.sc : 0); if (y + rh > top && y < bot) draw_hit(i, y, rh, res_focus && i == l_res.sel); }
    if (!nhit) { txtc(F16, SW / 2, 92, qlen < 3 ? "Lanjutkan mengetik" CH_ELL : "Tidak ditemukan", P->ink); txtc(F13, SW / 2, 112, "Coba kata dasar, misalnya \"sabar\", atau rujukan \"2:255\".", P->mute); }
    gfx_clip(0, 0, 0, 0);
    rrect(12, 8, SW - 24, 28, 8, P->card); gfx_rect(20, 35, SW - 40, 1, P->line); icon(IC_SEARCH, 18, 11, P->acc);
    if (qlen) { int x = txt(F16, 48, 28, qs, P->ink); if (!res_focus) gfx_rect(x + 1, 14, 2, 17, P->acc); } else { txt(F14, 48, 27, "Nama surah, 2:255, juz 30, atau kata terjemahan", P->mute); }
    if (qlen) { snprintf(b, sizeof b, nhit ? "%d hasil" : "", nhit); txtr(F13, SW - 24, 27, b, P->mute); }
    if (res_focus) { bar(top + 2, bot - top - 4, l_res.sc, nhit * rh); HINTS({IC_BX, "Buka"}, {-1, "Loncat"}, {IC_BO, "Ubah kata"}); return; }
    gfx_rect(0, KTOP - 6, SW, SH - KTOP + 6, P->card); gfx_rect(0, KTOP - 6, SW, 1, P->line);
    for (int r = 0; r < 4; r++) for (int c = 0; c < 10; c++) {
        u8 ch = KB[r][c]; if (r == 3 && c == 8) continue; int x = 15 + c * 45, y = KTOP + r * 22 - 1, w = 43, se;
        if (r == 3 && c >= 7) { x = c == 7 ? 15 + 7 * 45 : 15 + 7 * 45 + 68; w = 66; }
        se = ky == r && (r == 3 && c >= 7 ? (c == 7 ? kx == 7 : kx >= 8) : kx == c);
        rrect(x, y, w, 20, 5, se ? P->acc : P->sel); u32 k = se ? P->onacc : P->ink;
        if (ch == 0x1e) txtc(F13, x + w / 2, y + 14, "Spasi", k); else if (ch == 0x1f) txtc(F13, x + w / 2, y + 14, "Hapus", k); else { char t[2] = {ch, 0}; txtc(F14, x + w / 2, y + 15, t, k); }
    }
    { int x = 15; static const Hint h[] = {{IC_BX, "Ketik"}, {IC_BS, "Hapus"}, {IC_BT, "Spasi"}, {-2, "Lihat hasil"}, {IC_BO, "Kembali"}};
      nhz = 0; for (int i = 0; i < 5; i++) { int zx = x; if (h[i].ic >= 0) { icon(h[i].ic, x, SH - 17, P->acc); x += 18; } else { int w = tw(F11, "START") + 8; rrect(x, SH - 17, w, 14, 4, P->line); txt(F11, x + 4, SH - 6, "START", P->acc); x += w + 4; } x = txt(F11, x, SH - 6, h[i].t, P->mute) + 13; zone(zx - 6, x - 7, hkey(h[i].ic)); } }
}
static void typed(void) { q_wait = 9; dirty = 1; }
static void upd_search(void) {
    if (q_wait && !--q_wait) { search(); dirty = 1; }
    if (res_focus) {
        int o = l_res.sel; if (down & K_O || (down & K_UP && l_res.sel == 0)) { res_focus = 0; dirty = 1; return; }
        if (listnav(&l_res, nhit, 5)) dirty = 1; if (o == l_res.sel) {} listscroll(&l_res, nhit, 44, SH - 22 - 42);
        if (down & K_X && nhit) { Hit h = hits[l_res.sel]; if (h.kind == 0) open_reader(SU[h.idx].first, 0, 0); else if (h.kind == 2) open_reader(JZ[h.idx], 0, 0); else open_reader(h.idx, 0, 1); }
        return;
    }
    if (rep) dirty = 1;
    int wide = ky == 3 && kx >= 7;
    if (rep & K_LEFT) kx = ky == 3 && kx >= 8 ? 7 : kx ? kx - 1 : 9;
    if (rep & K_RIGHT) kx = ky == 3 && kx >= 8 ? 0 : kx < 9 ? kx + 1 : 0;
    if (rep & K_DOWN) ky = (ky + 1) % 4;
    if (rep & K_UP) { if (ky) ky--; else if (down & K_UP && nhit) { if (q_wait) { q_wait = 0; search(); } if (nhit) res_focus = 1; dirty = 1; return; } }
    (void)wide; int ch = 0;
    if (rep & K_X) { ch = KB[ky][kx]; if (ky == 3) ch = kx == 7 ? ' ' : kx >= 8 ? 8 : ch; }
    if (rep & K_T) ch = ' '; if (rep & K_S) ch = 8;
    if (ch == 8) { if (qlen) { qs[--qlen] = 0; typed(); } } else if (ch && qlen < 30 && !(ch == ' ' && (!qlen || qs[qlen - 1] == ' '))) { qs[qlen++] = ch; qs[qlen] = 0; typed(); }
    if (down & (K_START | K_R)) { if (q_wait) { q_wait = 0; search(); } if (nhit) res_focus = 1; dirty = 1; }
    if (down & K_O) pop();
}
/* ---- tajwid per ayat ---- */
static const char *LN[] = {"", "alif", "ba", "ta", CH_TS "a", "jim", CH_HH "a", "kha", "dal", CH_ZH "al", "ra", "zai", "sin", "syin", CH_SS "ad", CH_DD "ad", CH_TT "a", CH_ZZ "a", CH_AIN "ain", "gain", "fa", "qaf", "kaf", "lam", "mim", "nun", "ha", "wau", "ya", "hamzah", "ta marbu" CH_TT "ah"};
static void reason(const Find *f, char *b, int n) {
    const char *t = f->tgt < 31 ? LN[f->tgt] : "", *g = f->trig < 31 ? LN[f->trig] : "", *k = f->kind ? "Tanwin" : "Nun sukun";
    switch (f->rule) {
    case R_IZHAR: case R_IDGHAM_BIGHUNNAH: case R_IDGHAM_BILAGHUNNAH: case R_IQLAB: case R_IKHFA: snprintf(b, n, "%s bertemu %s", k, t); break;
    case R_IKHFA_SYAFAWI: case R_IDGHAM_MIMI: case R_IZHAR_SYAFAWI: snprintf(b, n, "Mim sukun bertemu %s", t); break;
    case R_GHUNNAH: snprintf(b, n, "%s bertasydid", f->tgt == 25 ? "Nun" : "Mim"); break;
    case R_QALQALAH_SUGRA: snprintf(b, n, "Huruf %s sukun", g); break;
    case R_QALQALAH_KUBRA: snprintf(b, n, "Huruf %s di akhir ayat, saat berhenti", g); break;
    case R_MAD_WAJIB: snprintf(b, n, "Mad bertemu hamzah dalam satu kata"); break;
    case R_MAD_JAIZ: snprintf(b, n, "Mad bertemu hamzah di kata berikutnya"); break;
    case R_MAD_LAZIM: snprintf(b, n, f->tgt == 99 ? "Huruf pembuka surah, 6 harakat" : "Mad bertemu huruf bertasydid atau sukun"); break;
    case R_MAD_ARID: snprintf(b, n, "Mad sebelum huruf %s yang diwaqafkan", t); break;
    case R_MAD_LIN: snprintf(b, n, "%s sukun sesudah fathah, saat berhenti", f->trig == 27 ? "Wau" : "Ya"); break;
    case R_MAD_IWAD: snprintf(b, n, "Tanwin fathah di akhir ayat, saat berhenti"); break;
    case R_IDGHAM_LAIN: snprintf(b, n, "%s: %s bertemu %s", f->trig == f->tgt ? "Mutama" CH_TS "ilain" : (f->trig == 23 && f->tgt == 10) || f->trig == 21 ? "Mutaqaribain" : "Mutajanisain", g, t); break;
    case R_SYAMSIYAH: case R_QAMARIYAH: snprintf(b, n, "Alif lam bertemu %s", t); break;
    case R_NUN_WIQAYAH: snprintf(b, n, "Tanwin bertemu alif wasal"); break;
    case R_SAJDAH: snprintf(b, n, "Ayat sajdah"); break;
    default: snprintf(b, n, "Bacaan khusus riwayat Hafs");
    }
}
static int guide_of(int rule) { for (int i = 0; i < N_GUIDE; i++) if (GU[i].rule == rule) return i; return 0; }
static void draw_taj(void) {
    const int rh = 50; const Aya *a = &AY[R.cur]; int n = AY[R.cur + 1].find - a->find; char b[64]; gfx_clip(0, LTOP, SW, LVH);
    for (int i = 0; i < n; i++) {
        int y = LTOP + i * rh - (int)l_taj.sc; if (!rowvis(y, rh)) continue; const Find *f = &FI[a->find + i]; int se = i == l_taj.sel, g = guide_of(f->rule), w1 = f->w1;
        if (se) rrect(10, y + 2, SW - 24, rh - 4, 10, P->sel);
        u32 c = rcol(f->rule); if (TJ[f->rule][0]) rrect(22, y + 12, 5, rh - 24, 2, c); else rrect(22, y + 12, 5, rh - 24, 2, P->line);
        while (w1 > f->w0 && arange_w(0, a->tok + f->w0, a->tok + w1) > 200) w1--;
        arange(0, a->tok + f->w0, a->tok + w1, SW - 28, y + 32, 0);
        txt(F16, 38, y + 21, S_(GU[g].title), P->ink); reason(f, b, sizeof b); txt(F13, 38, y + 39, b, P->mute);
    }
    if (!n) txtc(F16, SW / 2, 130, "Tidak ada hukum khusus di ayat ini.", P->mute);
    gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, l_taj.sc, n * rh); ref(b, sizeof b, R.cur); header("Tajwid ayat", b); HINTS({IC_BX, "Penjelasan"}, {-1, "Loncat"}, {IC_BO, "Kembali"});
}
/* ---- panduan ---- */
static int guide_y[N_GUIDE + 1], guide_tot;
static void guide_layout(void) { int y = 0; for (int i = 0; i < N_GUIDE; i++) { if (!i || GU[i].group != GU[i - 1].group) y += 28; guide_y[i] = y; y += 42; } guide_tot = guide_y[N_GUIDE] = y; }
static void draw_guide(void) {
    gfx_clip(0, LTOP, SW, LVH);
    for (int i = 0; i < N_GUIDE; i++) {
        int y = LTOP + guide_y[i] - (int)l_guide.sc; const Guide *g = &GU[i]; int se = i == l_guide.sel;
        if ((!i || g->group != GU[i - 1].group) && rowvis(y - 28, 28)) txt(F13B, 22, y - 7, S_(GR[g->group]), P->gold);
        if (!rowvis(y, 42)) continue; if (se) rrect(10, y + 1, SW - 24, 40, 10, P->sel);
        rrect(22, y + 11, 5, 20, 2, g->rule && TJ[g->rule][0] ? rcol(g->rule) : P->line);
        txt(F16, 38, y + 19, S_(g->title), P->ink); int x = txt(F11, 38, y + 34, S_(g->brief), P->mute);
        if (g->run != 0xffff && aw(0, g->run) < SW - 40 - x) arun(0, g->run, SW - 28, y + 26, se ? P->acc : P->mute);
    }
    gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, l_guide.sc, guide_tot); header("Belajar tajwid", "Riwayat Hafs dari " CH_AIN "A" CH_SS "im"); HINTS({IC_BX, "Pelajari"}, {-1, "Loncat"}, {IC_BO, "Kembali"});
}
static int body(const char *s, int y, int draw) {      /* baris '#' = subjudul */
    char ln[1200];
    while (*s) {
        int n = strcspn(s, "\n"); n = minv(n, 1199); memcpy(ln, s, n); ln[n] = 0; s += n; if (*s == '\n') s++;
        if (*ln == '#') { y += 9; if (draw) txt(F13B, 24, y + 13, ln + 1, P->acc); y += 19; } else y += para(F14, 24, y + 15, SW - 52, 20, ln, P->ink, draw, 0, 0) * 20;
    }
    return y;
}
static int ex_on;                                      /* suara contoh tajwid sedang diputar */
static void ex_stop(void) { if (ex_on) { aud_stop(); ex_on = 0; dirty = 1; } }
static int ex_ada(void) { const Guide *g = &GU[gd_id]; return g->nex && ADA_CTH(g->ex + gd_ex); }
static void ex_play(void) { if (ex_on) { ex_stop(); return; } if (!ex_ada()) return; pl_stop(); if (!aud_open(-1, N_CONTOH)) { say("Salin contoh.mur ke folder Tilawah"); return; } aud_play(GU[gd_id].ex + gd_ex + 1); aud_pause(0); ex_on = 1; dirty = 1; }
static int gd_sat(const Guide *g) { return tw(F13B, S_(g->brief)) + aw(0, g->run) < SW - 100; }      /* label dan deretan huruf muat sebaris? */
static int gd_top(const Guide *g) { return g->run == 0xffff ? 42 : gd_sat(g) ? 54 : 94; }              /* tinggi bagian di atas kotak contoh */
static int gdet(int y, int draw) {
    const Guide *g = &GU[gd_id]; int y0 = y; u32 c = g->rule == R_SYAMSIYAH ? P->mute : g->rule && TJ[g->rule][0] ? rcol(g->rule) : P->acc; char b[80];
    if (draw) { rrect(16, y + 10, tw(F13B, S_(g->brief)) + 20, 24, 8, ALPHA(c, DARK ? 50 : 32)); txt(F13B, 26, y + 26, S_(g->brief), c); }
    if (draw && g->run != 0xffff) arun(0, g->run, SW - 28, y + (gd_sat(g) ? 31 : 71), c);
    y += gd_top(g);
    if (g->nex) {
        const GEx *e = &GE[g->ex + gd_ex % g->nex]; const Aya *a = &AY[e->aya];
        if (draw) {
            rrect(16, y, SW - 38, 82, 10, P->card); int w = arange_w(1, a->tok + e->w0, a->tok + e->w1); arange(1, a->tok + e->w0, a->tok + e->w1, SW - 40 - maxv(0, (190 - w) / 2) * 0, y + 54, 0);
            snprintf(b, sizeof b, "Contoh %d dari %d", gd_ex % g->nex + 1, g->nex); txt(F11, 30, y + 19, b, P->mute); ref(b, sizeof b, e->aya); txt(F16, 30, y + 39, b, P->ink);
int x = 30;
            if (ex_ada()) { rrect(x, y + 49, 92, 24, 8, ex_on ? P->gold : P->acc); icon(ex_on ? IC_PAUSE : IC_PLAY, x + 6, y + 54, P->onacc); txt(F13B, x + 23, y + 65, ex_on ? "Berhenti" : "Dengar", P->onacc); if (!ex_on) icon(IC_BS, x + 73, y + 54, P->onacc); x += 102; }
            icon(IC_LR, x, y + 54, P->acc); txt(F11, x + 17, y + 65, "ganti", P->mute); icon(IC_BX, x + 52, y + 54, P->acc); txt(F11, x + 69, y + 65, "buka", P->mute);
        }
        y += 90;
    }
    return body(S_(g->body), y, draw) + 16 - y0;
}
static void draw_gdet(void) { gfx_clip(0, LTOP, SW, LVH); gdet(LTOP - (int)gd_sc, 1); gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, gd_sc, gd_h); header(S_(GU[gd_id].title), S_(GR[GU[gd_id].group])); if (ex_ada()) HINTS({IC_BS, "Dengar"}, {IC_BT, "Volume"}, {IC_LR, "Contoh"}, {IC_BX, "Buka ayat"}, {-1, "Materi"}, {IC_BO, "Kembali"}); else HINTS({IC_UD, "Gulir"}, {IC_LR, "Contoh"}, {IC_BX, "Buka ayat"}, {-1, "Materi lain"}, {IC_BO, "Kembali"}); }
static float gd_tg, ab_tg; static void open_g(int i, int p) { ex_stop(); gd_id = i; gd_ex = 0; for (int k = 0; k < GU[i].nex; k++) if (ADA_CTH(GU[i].ex + k)) { gd_ex = k; break; } gd_sc = gd_tg = 0; gd_h = gdet(0, 0); if (p) push(GDET); else { fade = 8; dirty = 1; } l_guide.sel = i; }
/* ---- pengaturan ---- */
static const char *SN[9] = {"Tema", "Huruf Arab", "Huruf terjemahan", "Warna tajwid", "Terjemahan", "Transliterasi Latin", "Catatan kaki", "Penguat suara", "Tentang & sumber"};
static const char *SZ[3] = {"Kecil", "Sedang", "Besar"};
static u8 *SVAL(int i) { u8 *v[] = {&sv.theme, &sv.ar, &sv.tr, &sv.tajwid, &sv.showtr, &sv.showlt, &sv.shownote}; return v[i]; }
static void draw_set(void) {
    for (int i = 0; i < 9; i++) {
        int y = 35 + i * 23, se = i == l_set.sel; if (se) rrect(10, y, 260, 23, 8, P->sel); txt(F14, 22, y + 16, SN[i], P->ink);
        if (i == 7) { char b[16]; volname(b); txt(F13B, 204 + (48 - tw(F13B, b)) / 2, y + 16, b, P->acc); if (se) { icon(IC_LEFT, 188, y + 4, P->acc); icon(IC_RIGHT, 258, y + 4, P->acc); } continue; }
        if (i == 8) { icon(IC_RIGHT, 248, y + 4, P->acc); continue; }
        int v = *SVAL(i);
        if (i < 3) { const char *t = i ? SZ[v] : PAL[v].name; int w = tw(F13B, t); txt(F13B, 204 + (48 - w) / 2, y + 16, t, P->acc); if (se) { icon(IC_LEFT, 188, y + 4, P->acc); icon(IC_RIGHT, 258, y + 4, P->acc); } }
        else { rrect(224, y + 4, 30, 15, 6, v ? P->acc : P->line); rrect(v ? 241 : 226, y + 6, 11, 11, 6, v ? P->onacc : P->mute); }
    }
    rrect(282, 38, 186, 206, 12, P->card); gfx_clip(282, 40, 186, 202); int a = 5, y = 42;   /* pratinjau: Al-Fatihah 6 */
    y += apara(sv.ar, AY[a].tok, AY[a + 1].tok, 456, y, 162, 6, 1, 0) * ALH[sv.ar] + 4; int lh = TL[sv.tr];
    if (sv.showlt) y += para(TF[sv.tr], 294, y + lh * 3 / 4, 164, lh, S_(AY[a].lt), P->acc, 1, 0, 0) * lh + 4;
    if (sv.showtr) para(TF[sv.tr], 294, y + lh * 3 / 4, 164, lh, S_(AY[a].tr), P->ink, 1, 0, 0);
    gfx_clip(0, 0, 0, 0); header("Pengaturan", 0); HINTS({IC_UD, "Pilih"}, {IC_LR, "Ubah"}, {IC_BO, "Kembali"});
}
static void upd_set(void) {
    if (rep & K_DOWN) l_set.sel = (l_set.sel + 1) % 9, dirty = 1;
    if (rep & K_UP) l_set.sel = (l_set.sel + 8) % 9, dirty = 1;
    int i = l_set.sel, d = down & (K_RIGHT | K_X) ? 1 : down & K_LEFT ? -1 : 0;
    if (i == 7) { if (rep & (K_LEFT | K_RIGHT)) setvol(sv.vol + (rep & K_RIGHT ? 1 : -1)); else if (down & K_X) setvol((sv.vol + 1) % 10); }
    else if (d && i == 8) { if (d > 0) { ab_sc = ab_tg = 0; push(ABOUT); } }
    else if (d) { u8 *v = SVAL(i); int n = i == 0 ? 4 : i < 3 ? 3 : 2; *v = (*v + d + n) % n; TOUCH(); dirty = 1; }
    if (down & (K_O | K_START)) { app_flush(); pop(); if (SCR == READER) { layout(); focus(R.cur, 1); } }
}
static const char ABT[] =
 "Teks Arab, terjemahan, transliterasi, dan catatan kaki: Al-Qur" CH_APOS "an dan Terjemahannya, Kementerian Agama RI, Edisi Penyempurnaan 2019 (quran.kemenag.go.id).\n"
 "#Dataset\nDihimpun dan diverifikasi silang oleh proyek haidarhafiz21/alquran-terjemahan.\n"
 "#Huruf\nLPMQ Isep Misbah, " CH_COPY " Lajnah Pentashihan Mushaf Al-Qur" CH_APOS "an. Huruf Latin: Inter (SIL OFL).\n"
 "#Murotal\nSyekh Mahmud Khalil Al-Husary, rekaman per ayat dari everyayah.com. Pemutar MP3: minimp3 (CC0).\n"
 "#Tajwid\nDihitung otomatis dari harakat Mushaf Standar Indonesia, lalu dibandingkan dengan data cpfair/quran-tajweed (CC BY 4.0). Pakailah sebagai alat bantu; talaqqi dengan guru tetap yang utama.\n"
 "#Catatan\nAplikasi ini bukan produk resmi Kementerian Agama dan belum melalui tashih LPMQ. Beberapa spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat.";
static void draw_about(void) { gfx_clip(0, LTOP, SW, LVH); body(ABT, LTOP + 6 - (int)ab_sc, 1); gfx_clip(0, 0, 0, 0); bar(LTOP + 4, LVH - 8, ab_sc, ab_h); header("Tentang & sumber", "Tilawah " VERSI); HINTS({IC_UD, "Gulir"}, {IC_BO, "Kembali"}); }
/* ---- layar baca ---- */
static const char *MN[8] = {"Tajwid ayat ini", "Putar murotal dari sini", "Ulang tiap ayat", "Penguat suara", "Simpan penanda", "Lompat ke ayat", "Pengaturan tampilan", "Cari"};
static void repname(char *b) { if (REPN[sv.rep]) sprintf(b, "%d" CH_TIMES, REPN[sv.rep]); else strcpy(b, "terus"); }
static void draw_reader(void) {
    const Sura *s = &SU[R.s]; char b[64]; int o = HDR - (int)R.sc; gfx_clip(0, HDR, SW, SH - HDR);
    if (o + R.y[0] > HDR - 10) surah_head(o, 1);
    for (int k = 0; k < s->n; k++) { if (R.y[k + 1] + o < HDR - 20) continue; if (R.y[k] + o > SH + 12) break; aya_block(s->first + k, R.y[k] + o, 1); }
    bar(HDR + 4, SH - HDR - 8, R.sc, R.total + 24); gfx_clip(0, 0, 0, 0);
    gfx_rect(0, 0, SW, HDR, P->bg); gfx_rect(0, HDR - 1, SW, 1, P->line);
    int x = txt(F13B, MX, 16, S_(s->name), P->acc); snprintf(b, sizeof b, "%d / %d", AY[R.cur].no, s->n); txt(F13, x + 10, 16, b, P->mute);
    snprintf(b, sizeof b, "Juz %d " CH_DOT " Hal %d", AY[R.cur].juz, AY[R.cur].page); txtr(F13, SW - MX, 16, b, P->mute);
    gfx_rect(0, HDR - 2, SW * AY[R.cur].no / s->n, 2, P->gold);
    if (pl.on) {
        int y = SH - 22; gfx_rect(0, y, SW, 22, P->card); gfx_rect(0, y, SW, 1, P->line); icon(pl.paused ? IC_PLAY : IC_PAUSE, MX, y + 4, P->acc);
        if (pl.k < 0) snprintf(b, sizeof b, "Al-Husary " CH_DOT " Basmalah"); else snprintf(b, sizeof b, "Al-Husary " CH_DOT " Ayat %d", pl.k + 1);
        int q = txt(F13B, MX + 21, y + 15, b, P->ink) + 14; icon(IC_REP, q, y + 4, P->mute); repname(b); txt(F13, q + 18, y + 15, b, P->mute);
        nhz = 0; zone(0, 290, K_SELECT); zone(290, 392, K_SELECT); zone(392, SW, K_O);
        q = 296; int w = tw(F11, "SELECT") + 8; rrect(q, y + 4, w, 14, 4, P->line); txt(F11, q + 4, y + 15, "SELECT", P->acc); q = txt(F11, q + w + 4, y + 15, pl.paused ? "Lanjut" : "Jeda", P->mute) + 13; icon(IC_BO, q, y + 4, P->acc); txt(F11, q + 18, y + 15, "Berhenti", P->mute);
    } else if (R.hint > 0 && !R.menu && !R.jump && touched) HINTS({IC_BO, "Kembali"}, {IC_BX, "Menu"}, {IC_BS, "Tajwid"}, {IC_BT, "Penanda"}, {-3, "Putar murotal"});
    else if (R.hint > 0 && !R.menu && !R.jump) HINTS({-1, "Halaman"}, {IC_BX, "Menu"}, {IC_BS, "Tajwid"}, {IC_BT, "Penanda"}, {-3, "Putar murotal"});
    if (R.menu || R.jump) gfx_rect(0, 0, SW, SH, ALPHA(0, 120));
    if (R.menu) {
        int w = 262, h = 8 * 27 + 38, X = (SW - w) / 2, Y = (SH - h) / 2; rrect(X, Y, w, h, 12, P->card); ref(b, sizeof b, R.cur); txt(F13B, X + 18, Y + 21, b, P->gold);
        for (int i = 0; i < 8; i++) {
            static const int ic[8] = {IC_TAJ, IC_PLAY, IC_REP, IC_LR, IC_MARK, IC_LR, IC_GEAR, IC_SEARCH}; int y = Y + 30 + i * 27, se = i == R.msel, bmk = i == 4 && bm_find(R.cur) >= 0, sm = IC_RECT[ic[i]][2] < 20 ? 4 : 0; if (se) rrect(X + 8, y, w - 16, 27, 8, P->sel);
            if (i == 3) ic_vol(X + 22, y + 7, se ? P->acc : P->mute); else icon(bmk ? IC_MARKF : ic[i], X + 18 + sm, y + 2 + sm, se ? P->acc : P->mute);
            txt(F16, X + 52, y + 19, bmk ? "Hapus penanda" : MN[i], P->ink);
            if (i == 2 || i == 3) { if (i == 2) repname(b); else volname(b); txtr(F13B, X + w - 32, y + 18, b, P->acc); if (se) icon(IC_RIGHT, X + w - 26, y + 6, P->acc); }
        }
    }
    if (R.jump) {
        int w = 260, h = 150, X = (SW - w) / 2, Y = (SH - h) / 2; rrect(X, Y, w, h, 12, P->card); txtc(F13B, SW / 2, Y + 26, "Lompat ke ayat", P->gold);
        snprintf(b, sizeof b, "%d", R.jv); txtc(F28B, SW / 2, Y + 70, b, P->ink); snprintf(b, sizeof b, "dari %d ayat " CH_DOT " %s", s->n, S_(s->name)); txtc(F13, SW / 2, Y + 90, b, P->mute);
        icon(IC_UD, X + 24, Y + 104, P->acc); txt(F11, X + 42, Y + 115, "1", P->mute); icon(IC_LR, X + 92, Y + 104, P->acc); txt(F11, X + 110, Y + 115, "10", P->mute); txt(F11, X + 160, Y + 115, "L/R", P->acc); txt(F11, X + 182, Y + 115, "50", P->mute);
        icon(IC_BX, X + 24, Y + 125, P->acc); txt(F11, X + 42, Y + 136, "Buka", P->mute); icon(IC_BO, X + 92, Y + 125, P->acc); txt(F11, X + 110, Y + 136, "Batal", P->mute);
    }
}
static void to_taj(void) { l_taj.sel = 0; l_taj.sc = 0; push(TAJ); }
static void upd_reader(void) {
    int n = SU[R.s].n;
    if (down & K_NOTE) { toggle_bm(R.cur); dirty = 1; }
    if (R.menu) {
        if (rep & K_DOWN) R.msel = (R.msel + 1) % 8; if (rep & K_UP) R.msel = (R.msel + 7) % 8; if (rep) dirty = 1;
        if (down & K_O) R.menu = 0;
        if (R.msel == 2 && down & (K_X | K_LEFT | K_RIGHT)) { sv.rep = (sv.rep + (down & K_LEFT ? 4 : 1)) % 5; pl.r = 0; TOUCH(); return; }
        if (R.msel == 3) { if (rep & (K_LEFT | K_RIGHT)) setvol(sv.vol + (rep & K_RIGHT ? 1 : -1)); else if (down & K_X) setvol((sv.vol + 1) % 10); return; }
        if (down & K_X) { R.menu = 0; switch (R.msel) { case 0: to_taj(); break; case 1: pl_from(LOC(R.cur)); break; case 4: toggle_bm(R.cur); break; case 5: R.jump = 1; R.jv = AY[R.cur].no; break; case 6: push(SET); break; case 7: res_focus = 0; if (!nhit) search(); push(SEARCH); } }
        return;
    }
    if (R.jump) {
        int d = (rep & K_UP ? 1 : 0) - (rep & K_DOWN ? 1 : 0) + (rep & K_RIGHT ? 10 : 0) - (rep & K_LEFT ? 10 : 0) + (rep & K_R ? 50 : 0) - (rep & K_L ? 50 : 0);
        if (d) R.jv = abs(d) == 1 ? (R.jv + d < 1 ? n : R.jv + d > n ? 1 : R.jv + d) : maxv(1, minv(n, R.jv + d)); if (rep) dirty = 1;
        if (down & K_O) R.jump = 0; if (down & K_X) { R.jump = 0; focus(SU[R.s].first + R.jv - 1, 1); moved(); fade = 8; }
        return;
    }
    if (R.hint > 0 && !--R.hint) dirty = 1;
    if (rep & (K_UP | K_DOWN)) { int c0 = R.cur, s0 = R.s; step(rep & K_DOWN ? 1 : -1); dirty = 1; if (pl.on && R.s == s0) { if (R.cur == c0) pl.hold = 1; else if (!pl.paused) pl_play(LOC(R.cur)); } }
    if (rep & (K_L | K_R)) page(rep & K_R ? 1 : -1), pl.hold = 1, dirty = 1;
    if (down & K_RIGHT && R.s < 113) load_surah(R.s + 1, 0, 1), moved(); if (down & K_LEFT && R.s) load_surah(R.s - 1, 0, 1), moved();
    if (AY_) { R.tg = clampf(R.tg + AY_ * AY_ * (AY_ > 0 ? 1 : -1) / 1000.f, 0, maxsc()); R.sc = R.tg; follow(); pl.hold = 1; dirty = 1; }
    ease(&R.sc, R.tg);
    if (down & K_X) R.menu = 1, R.msel = 0, dirty = 1; if (down & K_S) to_taj(); if (down & K_T) toggle_bm(R.cur);
    if (down & K_START) push(SET); if (down & K_SELECT) { pl_toggle(); return; }
    if (down & K_O && pl.on) { pl_stop(); return; }
    if (down & K_O) { app_flush(); pop(); if (SCR == HOME) l_home.sel = 0; }
}

/* ================= siklus ================= */
int app_init(const u8 *d, u32 size) {
    if (size < 1000 || memcmp(d, DATA_MAGIC, 4)) return 0; u32 n = 0;
#define G(v, t) v = (const void *)sect(d, t, 0)
    G(SU, "SURA"); G(AY, "AYAT"); G(FI, "FIND"); G(NO, "NOTE"); G(TH, "THEM"); G(GU, "GUID"); G(GE, "GEXA"); G(GR, "GRUP"); G(TK, "TOKS"); G(JZ, "JUZ_"); G(LT, "LETT"); G(NB, "NUMB"); G(FO, "FOLD"); G(LG, "LGL_"); G(ST, "STRS");
    for (int i = 0; i < 3; i++) { char t[5]; snprintf(t, 5, "AGL%d", i); G(AR[i].g, t); snprintf(t, 5, "ARU%d", i); G(AR[i].r, t); snprintf(t, 5, "ARG%d", i); G(AR[i].e, t); snprintf(t, 5, "ATX%d", i); const u8 *p = sect(d, t, &n); for (u32 k = 0; k < n / ABYTES && k < MAXPG; k++) AR[i].t[k] = (Tex){p + k * ABYTES, APG, APG}; }
    const u8 *p = sect(d, "LTX_", &n); for (u32 k = 0; k < n / LBYTES && k < 4; k++) LX[k] = (Tex){p + k * LBYTES, APG, LPH};
    TI = (Tex){sect(d, "ICON", 0), 256 * SCALE, 128 * SCALE}; TP = (Tex){sect(d, "PATT", 0), 64 * SCALE, 64 * SCALE};
    int got = plat_load(&sv, sizeof sv);
    if (got != sizeof sv || sv.magic != 0x31304c54 || sv.sum != svsum(&sv) || sv.last >= NA || sv.nbm > MAXBM || sv.theme > 3 || sv.ar > 2 || sv.tr > 2) { memset(&sv, 0, sizeof sv); sv.magic = 0x31304c54; sv.ar = 1; sv.tr = 1; sv.tajwid = sv.showtr = sv.shownote = 1; }
    if (sv.rep > 4) sv.rep = 0; if (sv.vol > 9) sv.vol = 0; aud_vol(sv.vol);
    guide_layout(); ab_h = body(ABT, 0, 0) + 24; stack[0] = HOME; sp_ = 0; dirty = 1; search(); return 1;
}
/* ================= sentuhan ================= */
static struct { int on, x0, y0, x, y, t, drag; float v; } T_; static u32 inj;   /* inj: tombol yang ditekan lewat layar */
static float *t_scroll(float *max) {                   /* apa yang digulir di layar ini */
    #define LS(l, tot, vh) do { *max = maxv(0, (tot) - (vh)); return &(l).sc; } while (0)
    switch (SCR) {
    case SURAH: LS(l_surah, 114 * 44, LVH); case JUZ: LS(l_juz, 30 * 44, LVH); case MARKS: LS(l_mark, sv.nbm * 62, LVH); case GUIDE: LS(l_guide, guide_tot, LVH);
    case TAJ: LS(l_taj, (int)(AY[R.cur + 1].find - AY[R.cur].find) * 50, LVH); case SEARCH: if (res_focus) LS(l_res, nhit * 44, SH - 22 - 42); return 0;
    case GDET: *max = maxv(0, gd_h - LVH); return &gd_tg; case ABOUT: *max = maxv(0, ab_h - LVH); return &ab_tg; case READER: if (R.menu || R.jump) return 0; *max = maxsc(); return &R.tg;
    } return 0;
}
static void t_move(float d) {
    float m, *s = t_scroll(&m); if (!s) return; float o = *s; *s = clampf(o + d, 0, m); if (*s == o) { T_.v = 0; return; } dirty = 1; t_free = 1;
    if (SCR == READER) { R.sc = R.tg; pl.hold = 1; follow(); } else if (SCR == GDET) gd_sc = gd_tg; else if (SCR == ABOUT) ab_sc = ab_tg;
}
static int t_row(List *l, int n, int top, int rh, int y) { int i = (y - top + (int)l->sc) / rh; if (y < top || i < 0 || i >= n) return 0; l->sel = i; inj = K_X; return 1; }
static int t_aya(int y) { float at = y - HDR + R.sc; int n = SU[R.s].n; if (at < R.y[0]) return -1; for (int k = 0; k < n; k++) if (R.y[k + 1] > at) return SU[R.s].first + k; return -1; }
static void t_tap(int x, int y, int lng) {
    if (SCR == READER && R.menu) { int X = (SW - 262) / 2, Y = (SH - 254) / 2, i = (y - Y - 30) / 27; if (x < X || x >= X + 262 || y < Y || y >= Y + 254) R.menu = 0; else if (y >= Y + 30 && i < 8) { R.msel = i; inj = K_X; } return; }
    if (SCR == READER && R.jump) { int X = (SW - 260) / 2, Y = (SH - 150) / 2; if (x < X || x >= X + 260 || y < Y || y >= Y + 150) R.jump = 0; else if (y < Y + 98) inj = x < SW / 2 - 40 ? K_DOWN : x > SW / 2 + 40 ? K_UP : 0; else inj = x < SW / 2 ? K_X : K_O; return; }
    if (y >= SH - 24 && SCR != HOME && (SCR != READER || pl.on || R.hint > 0)) { for (int i = 0; i < nhz; i++) if (x >= hz[i].x0 && x < hz[i].x1) inj = hz[i].k; return; }
    switch (SCR) {
    case HOME: if (x < 214) l_home.sel = 0; else if (y >= 13 && y < 13 + 6 * 41) l_home.sel = (y - 13) / 41 + 1; else return; inj = K_X; break;
    case SURAH: t_row(&l_surah, 114, LTOP, 44, y); break; case JUZ: t_row(&l_juz, 30, LTOP, 44, y); break; case MARKS: t_row(&l_mark, sv.nbm, LTOP, 62, y); break;
    case TAJ: t_row(&l_taj, AY[R.cur + 1].find - AY[R.cur].find, LTOP, 50, y); break;
    case GUIDE: { int at = y - LTOP + (int)l_guide.sc; if (y >= LTOP) for (int i = 0; i < N_GUIDE; i++) if (at >= guide_y[i] && at < guide_y[i] + 42) { l_guide.sel = i; inj = K_X; } break; }
    case SEARCH:
        if (y < 40) { res_focus = 0; break; } if (res_focus) { t_row(&l_res, nhit, 42, 44, y); break; }
        if (y < KTOP - 6) { int i = (y - 42) / 44; if (q_wait) { q_wait = 0; search(); } if (y >= 42 && i < nhit) { res_focus = 1; l_res.sel = i; l_res.sc = 0; inj = K_X; } break; }
        { int r = (y - KTOP + 1) / 22, c = (x - 15) / 45; if (x < 15 || r < 0 || r > 3 || c > 9) break; if (r == 3 && c >= 7) c = x < 15 + 7 * 45 + 67 ? 7 : 8; ky = r; kx = c; inj = K_X; } break;
    case GDET: { const Guide *g = &GU[gd_id]; int t = LTOP + gd_top(g) - (int)gd_sc; if (g->nex && y >= t && y < t + 82) { int q = ex_ada() ? 126 : 24; inj = x < q && ex_ada() ? K_S : x < q + 52 ? K_RIGHT : K_X; } break; }
    case SET: { int i = (y - 35) / 23; if (x > 275 || y < 35 || i > 8) break; l_set.sel = i; inj = (i < 3 || i == 7) && x > 175 && x < 215 ? K_LEFT : K_RIGHT; break; }
    case READER: { if (y < HDR) { R.hint = R.hint > 0 ? 0 : 600; break; } int i = t_aya(y); if (i < 0) break; int same = i == R.cur; R.cur = i; setlast(); if (lng) { R.menu = 1; R.msel = 0; } else if (same) to_taj(); else if (pl.on && !pl.paused) pl_play(LOC(i)); break; }
    } dirty = 1;
}
void app_touch(int on, int x, int y) {
    if (on && !T_.on) { T_.on = 1; T_.x0 = T_.x = x; T_.y0 = T_.y = y; T_.t = T_.drag = 0; T_.v = 0; if (!touched) { touched = 1; dirty = 1; } return; }
    if (on) {
        T_.t++; if (!T_.drag && (abs(x - T_.x0) > 8 || abs(y - T_.y0) > 8)) { T_.drag = 1; T_.y = y; }
        if (T_.drag == 1) {
            if (SCR == READER && R.jump) { int d = (T_.y - y) / 5; if (d) { R.jv = maxv(1, minv(SU[R.s].n, R.jv + d)); T_.y -= d * 5; dirty = 1; } return; }
            if (SCR == SEARCH && !res_focus && T_.y0 < KTOP - 6 && T_.y0 >= 42 && nhit && T_.y0 - y > 12) { if (q_wait) { q_wait = 0; search(); } res_focus = nhit > 0; dirty = 1; }
            float d = T_.y - y; T_.v = T_.v * .4f + d * .6f; if (d) t_move(d); T_.y = y;
        } else if (!T_.drag && T_.t == 32) { T_.drag = 2; t_tap(T_.x0, T_.y0, 1); }      /* tahan */
        return;
    }
    if (T_.on) { T_.on = 0; if (!T_.drag) { T_.v = 0; t_tap(T_.x0, T_.y0, 0); } else if (T_.drag == 2) T_.v = 0; return; }
    if (T_.v > .4f || T_.v < -.4f) { t_move(T_.v); T_.v *= .94f; } else T_.v = 0;                      /* laju sisa */
}
int app_note(void) { return SCR == READER; }
int app_update(u32 h, int ax, int ay) {
    if (h || abs(ay) > 30) { t_free = 0; T_.v = 0; if (touched) { touched = 0; dirty = 1; } }
    down = h & ~held; rep = down; if (h && h == held) { if (++rept > 20 && rept % 5 == 0) rep = h & (K_UP | K_DOWN | K_LEFT | K_RIGHT | K_L | K_R | K_X | K_S); } else rept = 0;
    if (rept && SCR != SEARCH) rep &= ~(K_X | K_S);
    held = h; if (inj) { down = rep = inj; inj = 0; } AX = ax; AY_ = abs(ay) > 30 ? ay - (ay > 0 ? 30 : -30) : 0; frame++;
    if (fade) { fade--; dirty = 1; } if (toast_t && !--toast_t) dirty = 1;
    static int svt; if (sv_dirty) { if (++svt > 240) { app_flush(); svt = 0; } } else svt = 0;
    if (ex_on && (SCR != GDET || !aud_busy())) ex_stop();
    int s = SCR;
    switch (s) {
    case HOME: upd_home(); break;
    case SURAH: if (listnav(&l_surah, 114, 10)) dirty = 1; listscroll(&l_surah, 114, 44, LVH); if (down & K_X) open_reader(SU[l_surah.sel].first, 1, 0); if (down & K_S) { res_focus = 0; push(SEARCH); } if (down & K_O) pop(); break;
    case JUZ: if (listnav(&l_juz, 30, 5)) dirty = 1; listscroll(&l_juz, 30, 44, LVH); if (down & K_X) open_reader(JZ[l_juz.sel], 1, 0); if (down & K_O) pop(); break;
    case SEARCH: upd_search(); break;
    case MARKS: if (listnav(&l_mark, sv.nbm, 3)) dirty = 1; listscroll(&l_mark, sv.nbm, 62, LVH);
        if (down & K_X && sv.nbm) open_reader(sv.bm[l_mark.sel], 1, 0); if (down & K_T && sv.nbm) { toggle_bm(sv.bm[l_mark.sel]); if (l_mark.sel >= sv.nbm) l_mark.sel = maxv(0, sv.nbm - 1); } if (down & K_O) pop(); break;
    case GUIDE: if (listnav(&l_guide, N_GUIDE, 5)) dirty = 1; if (!t_free) ease(&l_guide.sc, clampf(guide_y[l_guide.sel] - LVH / 2 + 20, 0, guide_tot - LVH)); if (down & K_X) open_g(l_guide.sel, 1); if (down & K_O) pop(); break;
    case GDET: { const Guide *g = &GU[gd_id]; float m = maxv(0, gd_h - LVH);
        if (rep & K_DOWN) gd_tg += 60; if (rep & K_UP) gd_tg -= 60; gd_tg += AY_ / 14.f; gd_tg = clampf(gd_tg, 0, m); ease(&gd_sc, gd_tg);
        if (g->nex) { if (down & K_RIGHT) ex_stop(), gd_ex = (gd_ex + 1) % g->nex, dirty = 1; if (down & K_LEFT) ex_stop(), gd_ex = (gd_ex + g->nex - 1) % g->nex, dirty = 1; if (down & (K_S | K_SELECT)) ex_play(); if (down & K_T && ex_ada()) { char b[16], t[40]; setvol((sv.vol + 1) % 10); volname(b); snprintf(t, sizeof t, "Penguat suara %s", b); say(t); } if (down & K_X) ex_stop(), open_reader(GE[g->ex + gd_ex].aya, 0, 0); }
        if (down & K_R) open_g((gd_id + 1) % N_GUIDE, 0); if (down & K_L) open_g((gd_id + N_GUIDE - 1) % N_GUIDE, 0); if (down & K_O) pop(); break; }
    case TAJ: { int n = AY[R.cur + 1].find - AY[R.cur].find; if (listnav(&l_taj, n, 4)) dirty = 1; listscroll(&l_taj, n, 50, LVH); if (down & K_X && n) open_g(guide_of(FI[AY[R.cur].find + l_taj.sel].rule), 1); if (down & (K_O | K_S)) pop(); break; }
    case SET: upd_set(); break;
    case ABOUT: { if (rep & K_DOWN) ab_tg += 60; if (rep & K_UP) ab_tg -= 60; ab_tg = clampf(ab_tg + AY_ / 14.f, 0, maxv(0, ab_h - LVH)); if (down & K_O) pop(); ease(&ab_sc, ab_tg); break; }
    case READER: upd_reader(); break;
    }
    pl_tick(); int r = dirty; dirty = 0; return r;
}
void app_draw(void) {
    gfx_rect(0, 0, SW, SH, P->bg);
    switch (SCR) {
    case HOME: draw_home(); break; case SURAH: draw_surah(); break; case JUZ: draw_juz(); break; case SEARCH: draw_search(); break; case MARKS: draw_marks(); break;
    case GUIDE: draw_guide(); break; case GDET: draw_gdet(); break; case TAJ: draw_taj(); break; case SET: draw_set(); break; case ABOUT: draw_about(); break; case READER: draw_reader(); break;
    }
    if (toast_t) { int w = tw(F13B, toast) + 28; rrect((SW - w) / 2, SH - 58, w, 28, 10, P->ink); txtc(F13B, SW / 2, SH - 39, toast, P->bg); }
    if (fade > 1) gfx_rect(0, 0, SW, SH, ALPHA(P->bg, (fade - 1) * 26));
}
#ifdef HOST
void host_type(const char *s) { qlen = 0; for (; *s && qlen < 30; s++) qs[qlen++] = *s == 0x5f ? 0x20 : *s; qs[qlen] = 0; search(); }
#endif
#ifdef HOST
void host_pages(void) {
    int bad = 0, pages = 0, back = 0; static int st[4000];
    for (int z = 0; z < 3; z++) for (int l = 0; l < 2; l++) for (int s = 0; s < 114; s++) {
        sv.ar = sv.tr = z; sv.showlt = l; R.track = 0; R.s = s; layout(); focus(SU[s].first, 1); R.hint = 0; int np = 0, end = 0, vh = SH - HDR;
        while (R.s == s && np < 3999) { st[np++] = (int)R.tg; int o = (int)R.tg; page(1); if (s == 113 && R.tg == o) break; if (R.s == s && R.tg <= o) { printf("MACET surah %d\n", s + 1); return; } if (s == 113 && R.tg == o) break; if (R.s != s) break; }
        pages += np; R.s = s; layout(); nrw = 0; rec = 1; for (int k = 0; k < SU[s].n; k++) { nrw = 0; aya_block(SU[s].first + k, R.y[k], 0); for (int i = 0; i < nrw; i++) { int ok = 0; for (int p = 0; p < np; p++) if (rw[i].a >= st[p] && rw[i].b <= st[p] + vh) ok = 1; if (!ok) bad++; } } rec = 0; (void)end;
        R.tg = st[np - 1]; while (R.s == s && R.tg > 4) { float o = R.tg; page(-1); if (R.tg >= o) { back++; break; } }
    }
    printf("halaman %d, baris terpotong %d, mundur macet %d\n", pages, bad, back);
}
void host_dump(void) { char b[80]; for (int i = 0; i < NA; i++) for (u32 f = AY[i].find; f < AY[i + 1].find; f++) { reason(&FI[f], b, 80); printf("DUMP %d %d %d %d %s\n", i, FI[f].rule, FI[f].w0, FI[f].w1, b); } }
#endif
#ifdef BENCH
#include <pspkernel.h>
void bench(void) {
    char o[600]; int n = 0; u32 t; u64 z = 0; (void)z;
#define T(name, x) t = sceKernelGetSystemTimeLow(); x; n += snprintf(o + n, sizeof o - n, "%s %u us\n", name, (unsigned)(sceKernelGetSystemTimeLow() - t))
    R.s = 1; T("layout Al-Baqarah", layout());
    sv.showlt = 1; sv.ar = 2; sv.tr = 2; T("layout Al-Baqarah besar+latin", layout()); sv.showlt = 0; sv.ar = sv.tr = 1;
    strcpy(qs, "allah"); qlen = 5; T("cari allah", search()); strcpy(qs, "orang tua sabar"); qlen = 15; T("cari 3 kata", search()); strcpy(qs, "alhamdulillah"); qlen = 13; T("cari latin", search()); qlen = 0; search();
    n += snprintf(o + n, sizeof o - n, "memori bebas %d KB\n", (int)sceKernelTotalFreeMemSize() / 1024);
    SceUID f = sceIoOpen("ms0:/PSP/GAME/Tilawah/bench.txt", PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); sceIoWrite(f, o, n); sceIoClose(f);
}
#endif
