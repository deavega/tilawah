/* Platform PS Vita: vita2d, sentuhan, murotal. Tata letak sama dengan PSP, digambar 2x di 960x544. */
#include "gfx.h"
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/display.h>
#include <psp2/audioout.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/power.h>
#include <vita2d.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#define DIR "ux0:data/Tilawah/"
#define PW 960
#define PH 544

/* ================= gambar ================= */
static int cx0, cy0, cx1 = PW, cy1 = PH;               /* bidang potong dihitung di CPU: tepat per piksel */
void px_clip(int x, int y, int w, int h) {
    if (!w) { cx0 = cy0 = 0; cx1 = PW; cy1 = PH; return; }
    cx0 = x < 0 ? 0 : x; cy0 = y < 0 ? 0 : y; cx1 = x + w > PW ? PW : x + w; cy1 = y + h > PH ? PH : y + h;
}
void px_rect(int x, int y, int w, int h, u32 c) {
    if (x < 0) w += x, x = 0; if (y < 0) h += y, y = 0; if (x < cx0) w -= cx0 - x, x = cx0; if (y < cy0) h -= cy0 - y, y = cy0;
    if (x + w > cx1) w = cx1 - x; if (y + h > cy1) h = cy1 - y; if (w > 0 && h > 0) vita2d_draw_rectangle(x, y, w, h, c);
}
void px_grad(int x, int y, int w, int h, u32 t, u32 b) {
    vita2d_color_vertex *v = vita2d_pool_memalign(4 * sizeof *v, sizeof *v); if (!v) return;
    for (int i = 0; i < 4; i++) { v[i].x = x + (i & 1 ? w : 0); v[i].y = y + (i & 2 ? h : 0); v[i].z = .5f; v[i].color = i & 2 ? b : t; }
    vita2d_draw_array(SCE_GXM_PRIMITIVE_TRIANGLE_STRIP, v, 4);
}
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    int d; if ((d = cx0 - x) > 0) u += d, w -= d, x = cx0; if ((d = cy0 - y) > 0) v += d, h -= d, y = cy0;
    if (x + w > cx1) w = cx1 - x; if (y + h > cy1) h = cy1 - y; if (w <= 0 || h <= 0) return;
    Tex *m = (Tex *)t;
    if (!m->gpu) {                                     /* unggah saat pertama dipakai */
        vita2d_texture *g = vita2d_create_empty_texture_format(t->w, t->h, SCE_GXM_TEXTURE_FORMAT_U8_R111); if (!g) return;
        u8 *p = vita2d_texture_get_datap(g); int s = vita2d_texture_get_stride(g); for (int i = 0; i < t->h; i++) memcpy(p + i * s, t->px + i * t->w, t->w);
        vita2d_texture_set_filters(g, SCE_GXM_TEXTURE_FILTER_POINT, SCE_GXM_TEXTURE_FILTER_POINT); m->gpu = g;
    }
    vita2d_draw_texture_tint_part(m->gpu, x, y, u, v, w, h, c);
}

/* ================= berkas ================= */
void plat_save(const void *p, int n) {
    SceUID f = sceIoOpen(DIR "save.tmp", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777); if (f < 0) return;
    int ok = sceIoWrite(f, p, n) == n; sceIoClose(f); if (ok) { sceIoRemove(DIR "save.dat"); sceIoRename(DIR "save.tmp", DIR "save.dat"); }
}
static int rd(const char *a, void *p, int sz) { SceUID f = sceIoOpen(a, SCE_O_RDONLY, 0); if (f < 0) return 0; int r = 0, k; while (r < sz && (k = sceIoRead(f, (char *)p + r, sz - r)) > 0) r += k; sceIoClose(f); return r; }
int plat_load(void *p, int n) { int r = rd(DIR "save.dat", p, n); return r == n ? r : rd(DIR "save.tmp", p, n); }

/* ================= murotal ================= */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#include "kuat.h"
static u32 aoff[300]; static int asur; static volatile int agen, abusy, apause_, apm; static volatile u32 af, at;
static mp3dec_t dec; static u8 ibuf[16384 + 64]; static s16 pcm[MINIMP3_MAX_SAMPLES_PER_FRAME], obuf[2][1152 * 2] __attribute__((aligned(64)));
static void apath(char *a, int s) { if (s < 0) strcpy(a, "app0:contoh.mur"); else snprintf(a, 100, DIR "murotal/%03d.mur", s + 1); }      /* -1: suara contoh tajwid */
int aud_open(int s, int n) {
    char a[100]; u32 h[2]; apath(a, s); SceUID f = sceIoOpen(a, SCE_O_RDONLY, 0); if (f < 0) return 0;
    static u32 o[300]; int z = (n + 2) * 4, ok = sceIoRead(f, h, 8) == 8 && !memcmp(h, "MUR1", 4) && h[1] == (u32)n && sceIoRead(f, o, z) == z && sceIoLseek32(f, 0, SCE_SEEK_END) == (int)o[n + 1]; sceIoClose(f);
    if (ok) { memcpy(aoff, o, z); asur = s; } return ok;
}
void aud_play(int k) { af = aoff[k]; at = aoff[k + 1]; apm = 0; agen++; abusy = 1; }
void aud_pause(int p) { apause_ = p; }
void aud_stop(void) { agen++; abusy = 0; }
int aud_busy(void) { if (!apause_) sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT); return abusy; }
int aud_pm(void) { return apm; }
static int athread(SceSize z, void *p) {
    int port = -1, hz = 0, ns = 0, w = 0;
    for (;;) {
        if (!abusy) { sceKernelDelayThread(10000); continue; }
        int g = agen, s = asur, fill = 0, pos = 0, err = 0; u32 a = af, b = at, r = a; char fn[100]; apath(fn, s); SceUID f = -1; mp3dec_init(&dec); kuat_awal();
        while (g == agen) {
            if (apause_) { sceKernelDelayThread(10000); continue; }
            if (fill - pos < 4096 && r < b) {
                memmove(ibuf, ibuf + pos, fill - pos); fill -= pos; pos = 0; int n = 16384 - fill; if ((u32)n > b - r) n = b - r;
                if (f < 0) { f = sceIoOpen(fn, SCE_O_RDONLY, 0); if (f >= 0) sceIoLseek32(f, r, SCE_SEEK_SET); }
                int k = f < 0 ? -1 : sceIoRead(f, ibuf + fill, n);
                if (k <= 0) { if (f >= 0) sceIoClose(f); f = -1; if (++err > 20) break; sceKernelDelayThread(250000); continue; }
                err = 0; fill += k; r += k;
            }
            mp3dec_frame_info_t in; int n = mp3dec_decode_frame(&dec, ibuf + pos, fill - pos, pcm, &in); if (!in.frame_bytes) break; pos += in.frame_bytes;
            apm = (int)((unsigned long long)(r - (fill - pos) - a) * 1000 / (b - a)); if (!n) continue; kuat(pcm, n, in.channels);
            if (port < 0 || hz != in.hz || ns != n) {
                if (port >= 0) { sceAudioOutOutput(port, NULL); sceAudioOutReleasePort(port); }      /* BGM: semua laju 8-48 kHz, termasuk 22050 */
                port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM, n, in.hz, SCE_AUDIO_OUT_MODE_STEREO); if (port < 0) break; hz = in.hz; ns = n;
                int vol[2] = {SCE_AUDIO_OUT_MAX_VOL, SCE_AUDIO_OUT_MAX_VOL}; sceAudioOutSetVolume(port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vol);
            }
            s16 *o = obuf[w]; if (in.channels == 1) for (int i = 0; i < n; i++) o[2 * i] = o[2 * i + 1] = pcm[i]; else memcpy(o, pcm, n * 4);
            sceAudioOutOutput(port, o); w ^= 1;
        }
        if (f >= 0) sceIoClose(f); if (g == agen) abusy = 0;
    }
    return 0;
}

int main(void) {
    sceIoMkdir("ux0:data", 0777); sceIoMkdir("ux0:data/Tilawah", 0777); sceIoMkdir(DIR "murotal", 0777);
    vita2d_init(); vita2d_set_clear_color(HEX(0x0A443C)); vita2d_set_vblank_wait(1);
    vita2d_start_drawing(); vita2d_clear_screen(); vita2d_end_drawing(); vita2d_swap_buffers();
    SceIoStat st; memset(&st, 0, sizeof st); u8 *d = 0; int n = 0;
    if (sceIoGetstat("app0:quran.dat", &st) >= 0) { n = (int)st.st_size; d = memalign(64, n + 64); }
    if (!d || rd("app0:quran.dat", d, n) != n || !app_init(d, n)) { sceKernelDelayThread(2000000); sceKernelExitProcess(1); }
    SceUID t = sceKernelCreateThread("murotal", athread, 0x40, 0x20000, 0, 0, NULL); if (t >= 0) sceKernelStartThread(t, 0, NULL);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG); sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START);
    static const u32 M[12] = {SCE_CTRL_UP, SCE_CTRL_DOWN, SCE_CTRL_LEFT, SCE_CTRL_RIGHT, SCE_CTRL_CROSS, SCE_CTRL_CIRCLE, SCE_CTRL_SQUARE, SCE_CTRL_TRIANGLE, SCE_CTRL_LTRIGGER, SCE_CTRL_RTRIGGER, SCE_CTRL_START, SCE_CTRL_SELECT};
    int idle = 0;
    for (;;) {
        SceCtrlData c; memset(&c, 0, sizeof c); c.lx = c.ly = c.rx = c.ry = 128; sceCtrlPeekBufferPositive(0, &c, 1); u32 k = 0; for (int i = 0; i < 12; i++) if (c.buttons & M[i]) k |= 1u << i;
        SceTouchData m; memset(&m, 0, sizeof m); sceTouchPeek(SCE_TOUCH_PORT_FRONT, &m, 1); static int tx, ty; if (m.reportNum) tx = m.report[0].x / 4, ty = m.report[0].y / 4;     /* panel 1920x1088 */
        app_touch(m.reportNum > 0, tx, ty);
        int ay = c.ly - 128, ry = c.ry - 128; if (ry * ry > ay * ay) ay = ry;
        /* dua kali gambar sesudah perubahan terakhir, lalu diam: hemat baterai */
        if (app_update(k, c.lx - 128, ay)) idle = 0; else idle++;
        if (idle < 2 || idle % 60 == 0) { vita2d_wait_rendering_done(); vita2d_start_drawing(); app_draw();      /* tunggu GPU: buffer verteks dipakai ulang tiap bingkai */
            vita2d_end_drawing(); vita2d_swap_buffers(); } else sceDisplayWaitVblankStart();
    }
}
