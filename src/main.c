/* Platform PSP: GU, tombol, berkas. Menggambar hanya saat ada perubahan supaya hemat baterai. */
#include "gfx.h"
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <psppower.h>
#include <pspaudio.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
PSP_MODULE_INFO("Tilawah", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static unsigned __attribute__((aligned(64))) list[1 << 18];
static u32 __attribute__((aligned(16))) clut[16];
static volatile int quit; static char dir[256];
typedef struct { u16 u, v; u32 c; s16 x, y, z, _; } VT;
#define MAXQ 512
static VT q[MAXQ * 2]; static int nq; static const u8 *cur, *bound;      /* cur = tekstur antrian, 0 = polos */
static int texon = -1;

static void flush_(void) {
    if (!nq) return;
    if (cur) {
        if (texon != 1) { sceGuEnable(GU_TEXTURE_2D); texon = 1; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    } else {
        if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    }
    nq = 0;
}
static void use(const Tex *t) {
    const u8 *p = t ? t->px : 0; if (nq && (cur != p || nq >= MAXQ)) flush_(); cur = p;
    if (t && bound != p) { sceGuTexImage(0, t->w, t->h, t->w, p); bound = p; }
}
static inline void quad(int u, int v, int w, int h, int x, int y, u32 c0, u32 c1) { VT *a = &q[nq++ * 2]; a[0] = (VT){u, v, c0, x, y, 0, 0}; a[1] = (VT){u + w, v + h, c1, x + w, y + h, 0, 0}; }
void px_rect(int x, int y, int w, int h, u32 c) { if (w <= 0 || h <= 0) return; use(0); quad(0, 0, 0, 0, x, y, c, c); q[nq * 2 - 1].x = x + w; q[nq * 2 - 1].y = y + h; }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) { if (x >= SW || y >= SH || x + w <= 0 || y + h <= 0) return; use(t); quad(u, v, w, h, x, y, c, c); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) {
    flush_(); cur = 0; if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
    VT *m = sceGuGetMemory(4 * sizeof(VT)); m[0] = (VT){0, 0, t, x, y, 0, 0}; m[1] = (VT){0, 0, t, x + w, y, 0, 0}; m[2] = (VT){0, 0, b, x, y + h, 0, 0}; m[3] = (VT){0, 0, b, x + w, y + h, 0, 0};
    sceGuShadeModel(GU_SMOOTH); sceGuDrawArray(GU_TRIANGLE_STRIP, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 4, 0, m); sceGuShadeModel(GU_FLAT);
}
void px_clip(int x, int y, int w, int h) {
    flush_(); if (!w) { sceGuScissor(0, 0, SW, SH); return; }
    int x1 = x + w, y1 = y + h; if (x < 0) x = 0; if (y < 0) y = 0; if (x1 > SW) x1 = SW; if (y1 > SH) y1 = SH; if (x1 <= x) x1 = x + 1; if (y1 <= y) y1 = y + 1;
    sceGuScissor(x, y, x1 - x, y1 - y);
}
/* simpan ke berkas sementara lalu ganti nama: posisi baca tidak rusak walau baterai habis */
void plat_save(const void *p, int n) {
    char a[300], b[300]; snprintf(a, 300, "%ssave.tmp", dir); snprintf(b, 300, "%ssave.dat", dir);
    SceUID f = sceIoOpen(a, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); if (f < 0) return;
    int ok = sceIoWrite(f, p, n) == n; sceIoClose(f); if (ok) { sceIoRemove(b); sceIoRename(a, b); }
}
static int rd(const char *n, void *p, int sz) { char a[300]; snprintf(a, 300, "%s%s", dir, n); SceUID f = sceIoOpen(a, PSP_O_RDONLY, 0); if (f < 0) return 0; int r = 0, k; while (r < sz && (k = sceIoRead(f, (char *)p + r, sz - r > 262144 ? 262144 : sz - r)) > 0) r += k; sceIoClose(f); return r; }
int plat_load(void *p, int n) { int r = rd("save.dat", p, n); return r == n ? r : rd("save.tmp", p, n); }

/* ================= murotal ================= */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#include "kuat.h"
static u32 aoff[300]; static int asur; static volatile int agen, abusy, apause, apm; static volatile u32 af, at;
static mp3dec_t dec; static u8 __attribute__((aligned(64))) ibuf[16384 + 64]; static s16 pcm[MINIMP3_MAX_SAMPLES_PER_FRAME], __attribute__((aligned(64))) obuf[2][1152 * 2];
static void apath(char *a, int s) { if (s < 0) snprintf(a, 300, "%scontoh.mur", dir); else snprintf(a, 300, "%smurotal/%03d.mur", dir, s + 1); }      /* -1: suara contoh tajwid */
int aud_open(int s, int n) {
    char a[300]; u32 h[2]; apath(a, s); SceUID f = sceIoOpen(a, PSP_O_RDONLY, 0); if (f < 0) return 0;
    static u32 o[300]; int z = (n + 2) * 4, ok = sceIoRead(f, h, 8) == 8 && !memcmp(h, "MUR1", 4) && h[1] == (u32)n && sceIoRead(f, o, z) == z && sceIoLseek32(f, 0, PSP_SEEK_END) == (int)o[n + 1]; sceIoClose(f);
    if (ok) { memcpy(aoff, o, z); asur = s; } return ok;
}
void aud_play(int k) { af = aoff[k]; at = aoff[k + 1]; apm = 0; agen++; abusy = 1; }
void aud_pause(int p) { apause = p; }
void aud_stop(void) { agen++; abusy = 0; }
int aud_busy(void) { if (!apause) scePowerTick(PSP_POWER_TICK_ALL); return abusy; }
int aud_pm(void) { return apm; }
#ifdef BENCH
void bench_mp3(void) { if (!aud_open(0, 7)) return; char fn[300], o[80]; apath(fn, 0); static u8 d[60000]; SceUID f = sceIoOpen(fn, PSP_O_RDONLY, 0); sceIoLseek32(f, aoff[1], 0); int n = sceIoRead(f, d, sizeof d), p = 0, c = 0; sceIoClose(f); mp3dec_init(&dec); u32 t = sceKernelGetSystemTimeLow();
    mp3dec_frame_info_t in; while (p < n) { int k = mp3dec_decode_frame(&dec, d + p, n - p, pcm, &in); if (!in.frame_bytes) break; p += in.frame_bytes; c += k; }
    t = sceKernelGetSystemTimeLow() - t; n = snprintf(o, 80, "decode %d ms audio dalam %u ms\n", c / 44, (unsigned)t / 1000); f = sceIoOpen("ms0:/PSP/GAME/Tilawah/mp3.txt", PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); sceIoWrite(f, o, n); sceIoClose(f); }
#endif
static int athread(SceSize z, void *p) {
    int hz = 0, ns = 0, w = 0;
    while (!quit) {
        if (!abusy) { if (hz && sceAudioSRCChRelease() >= 0) hz = 0; sceKernelDelayThread(10000); continue; }
        int g = agen, s = asur, fill = 0, pos = 0, err = 0; u32 a = af, b = at, rd_ = a; char fn[300]; apath(fn, s);
        SceUID f = -1; mp3dec_init(&dec); kuat_awal();
        while (g == agen && !quit) {
            if (apause) { sceKernelDelayThread(10000); continue; }
            if (fill - pos < 4096 && rd_ < b) {
                memmove(ibuf, ibuf + pos, fill - pos); fill -= pos; pos = 0; int n = 16384 - fill; if ((u32)n > b - rd_) n = b - rd_;
                if (f < 0) { f = sceIoOpen(fn, PSP_O_RDONLY, 0); if (f >= 0) sceIoLseek32(f, rd_, PSP_SEEK_SET); }
                int k = f < 0 ? -1 : sceIoRead(f, ibuf + fill, n);
                if (k <= 0) { if (f >= 0) sceIoClose(f); f = -1; if (++err > 20) break; sceKernelDelayThread(250000); continue; }   /* sesudah mode tidur: buka ulang */
                err = 0; fill += k; rd_ += k;
            }
            mp3dec_frame_info_t in; int n = mp3dec_decode_frame(&dec, ibuf + pos, fill - pos, pcm, &in); if (!in.frame_bytes) break; pos += in.frame_bytes;
            apm = (int)((unsigned long long)(rd_ - (fill - pos) - a) * 1000 / (b - a)); if (!n) continue; kuat(pcm, n, in.channels);
            if (hz != in.hz || ns != n) { while (hz && sceAudioSRCChRelease() < 0) sceKernelDelayThread(2000); hz = 0; if (sceAudioSRCChReserve(n, in.hz, 2) < 0) break; hz = in.hz; ns = n; }
            s16 *o = obuf[w]; if (in.channels == 1) for (int i = 0; i < n; i++) o[2 * i] = o[2 * i + 1] = pcm[i]; else memcpy(o, pcm, n * 4);
            sceKernelDcacheWritebackRange(o, n * 4); sceAudioSRCOutputBlocking(PSP_AUDIO_VOLUME_MAX, o); w ^= 1;
        }
        if (f >= 0) sceIoClose(f); if (g == agen) abusy = 0;
    }
    return 0;
}

/* ================= tombol not (♪) ================= */
#include "notekey_prx.h"
#include <pspsdk.h>
#include <kubridge.h>
int tlNote(int pakai);
static int ada(void *f) { volatile u32 *w = f; return w[0] != 0x03E00008 || ((w[1] & 0xFC00003F) == 0xC && w[1] != 0x54C); }      /* fungsi lemah ini tersambung? */
static int note_ok;
/* Modul ditulis di sebelah EBOOT lalu dimuat. note.tmp ada selama pemuatan: bila PSP mati di tengahnya, modul dilewati pada pembukaan berikutnya. */
static void note_init(void) {
    char a[300], g[300]; SceIoStat st; snprintf(a, 300, "%snotekey.prx", dir); snprintf(g, 300, "%snote.tmp", dir);
    if (sceIoGetstat(g, &st) >= 0) return;
    static u8 b[sizeof notekey_prx + 1];
    if (rd("notekey.prx", b, sizeof b) != sizeof notekey_prx || memcmp(b, notekey_prx, sizeof notekey_prx)) {
        SceUID f = sceIoOpen(a, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); if (f < 0) return;
        int ok = sceIoWrite(f, notekey_prx, sizeof notekey_prx) == sizeof notekey_prx; sceIoClose(f); if (!ok) return;
    }
    SceUID f = sceIoOpen(g, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); if (f < 0) return; sceIoClose(f);
    int m = ada(kuKernelLoadModule) ? kuKernelLoadModule(a, 0, 0) : -1, r; if (m >= 0) m = sceKernelStartModule(m, 0, 0, &r, 0); else m = pspSdkLoadStartModule(a, PSP_MEMORY_PARTITION_KERNEL);
    if (m >= 0 && ada(tlNote)) note_ok = tlNote(0) >= 0;
    sceIoRemove(g);
}

static int exit_cb(int a, int b, void *c) { quit = 1; return 0; }
static int cbth(SceSize a, void *b) { sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, 0)); sceKernelSleepThreadCB(); return 0; }

static void *fbp[2]; static int back = 1;
static void begin(void) {
    sceGuStart(GU_DIRECT, list); sceGuDrawBufferList(GU_PSM_8888, fbp[back], 512); texon = -1; cur = bound = 0; nq = 0;
    sceGuScissor(0, 0, SW, SH);
    sceGuTexMode(GU_PSM_T4, 0, 0, GU_TRUE); sceGuClutMode(GU_PSM_8888, 0, 0xff, 0); sceGuClutLoad(2, clut); sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA); sceGuTexFilter(GU_NEAREST, GU_NEAREST); sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_BLEND); sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0); sceGuShadeModel(GU_FLAT);
}
static void end(void) {
    flush_(); sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart();
    sceDisplaySetFrameBuf((void *)(0x44000000 + (u32)fbp[back]), 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); back ^= 1;
}
static void message(const char *s) { pspDebugScreenInit(); pspDebugScreenPrintf("\n\n  %s\n\n  Tekan HOME untuk keluar.", s); while (!quit) sceDisplayWaitVblankStart(); sceKernelExitGame(); }

int main(int argc, char **argv) {
    int t = sceKernelCreateThread("cb", cbth, 0x11, 0x1000, 0, 0); if (t >= 0) sceKernelStartThread(t, 0, 0);
    if (argc && argv[0]) { snprintf(dir, sizeof dir, "%s", argv[0]); char *s = strrchr(dir, '/'); if (s) s[1] = 0; else dir[0] = 0; }
    fbp[0] = (void *)0; fbp[1] = (void *)(512 * 272 * 4);
    { u32 *v = (u32 *)0x44000000; for (int i = 0; i < 512 * 272; i++) v[i] = HEX(0x0A443C); sceDisplaySetMode(0, SW, SH); sceDisplaySetFrameBuf(v, 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); }
    char a[300]; SceIoStat st; snprintf(a, 300, "%squran.dat", dir); memset(&st, 0, sizeof st);
    if (sceIoGetstat(a, &st) < 0 || st.st_size < 1000) message("quran.dat tidak ditemukan. Salin seluruh folder Tilawah.");
    int n = (int)st.st_size; u8 *d = memalign(64, (n + 63) & ~63); if (!d) message("Memori tidak cukup.");
    if (rd("quran.dat", d, n) != n) message("quran.dat tidak lengkap. Salin ulang berkasnya.");
    sceKernelDcacheWritebackAll();
    for (int i = 0; i < 16; i++) clut[i] = 0xffffffu | ((u32)(i * 17) << 24);
    sceKernelDcacheWritebackAll();
    sceGuInit(); sceGuStart(GU_DIRECT, list); sceGuDrawBuffer(GU_PSM_8888, fbp[1], 512); sceGuDispBuffer(SW, SH, fbp[0], 512); sceGuOffset(2048 - SW / 2, 2048 - SH / 2); sceGuViewport(2048, 2048, SW, SH);
    sceGuEnable(GU_SCISSOR_TEST); sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_CULL_FACE); sceGuDisable(GU_DITHER); sceGuFinish(); sceGuSync(0, 0); sceGuDisplay(GU_TRUE);
    if (!app_init(d, n)) message("quran.dat tidak cocok. Salin ulang EBOOT.PBP dan quran.dat.");
    int at_ = sceKernelCreateThread("murotal", athread, 0x18, 0x10000, PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU, 0); if (at_ >= 0) sceKernelStartThread(at_, 0, 0);
    sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    note_init();
    static const u32 M[12] = {PSP_CTRL_UP, PSP_CTRL_DOWN, PSP_CTRL_LEFT, PSP_CTRL_RIGHT, PSP_CTRL_CROSS, PSP_CTRL_CIRCLE, PSP_CTRL_SQUARE, PSP_CTRL_TRIANGLE, PSP_CTRL_LTRIGGER, PSP_CTRL_RTRIGGER, PSP_CTRL_START, PSP_CTRL_SELECT};
#ifdef BENCH
    extern void bench(void); bench(); bench_mp3();
#endif
    while (!quit) {
        SceCtrlData c; sceCtrlPeekBufferPositive(&c, 1); u32 k = 0; for (int i = 0; i < 12; i++) if (c.Buttons & M[i]) k |= 1u << i;
        if (note_ok && tlNote(app_note()) > 0) k |= K_NOTE;
        if (app_update(k, c.Lx - 128, c.Ly - 128)) { begin(); app_draw(); end(); } else sceDisplayWaitVblankStart();
    }
    app_flush(); sceGuTerm(); sceKernelExitGame(); return 0;
}
