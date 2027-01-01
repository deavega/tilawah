/* Modul kernel kecil: membaca tombol not (♪), yang disembunyikan sistem dari program biasa. Perlu custom firmware.
   EBOOT membawa modul ini dan menuliskannya sebagai notekey.prx di foldernya sendiri. */
#include <pspkernel.h>
#include <pspsdk.h>
#include <pspctrl.h>
PSP_MODULE_INFO("TilawahNote", 0x1000, 1, 0);
PSP_NO_CREATE_MAIN_THREAD();
int sceImposeGetParam(int p); int sceImposeSetParam(int p, int v);

/* yang diubah sistem saat tombol not ditekan: mode suara (4) dan bisu (8) */
static struct { int p, saved; } st[2] = {{4, -1}, {8, -1}};
static int changed, idle;

/* fungsi tersambung? stub kosong tetap "jr $ra" diikuti nop atau syscall 0x15 */
static int ada(void *f) { volatile unsigned *w = f; return w[0] != 0x03E00008 || ((w[1] & 0xFC00003F) == 0xC && w[1] != 0x54C); }

/* 1 = sedang ditekan, 0 = tidak, -1 = tak terbaca. pakai = tombol dipakai aplikasi, jadi efek bawaannya dikembalikan */
int tlNote(int pakai) {
    SceCtrlData c; int k = 0, i, k1 = pspSdkSetK1(0);
    if (!ada(sceCtrlPeekBufferPositive)) { pspSdkSetK1(k1); return -1; }
    if (sceCtrlPeekBufferPositive(&c, 1) > 0) k = (c.Buttons & PSP_CTRL_NOTE) != 0;
    if (ada(sceImposeGetParam) && ada(sceImposeSetParam)) {
        if (k) { if (st[1].saved >= 0) changed = 1; idle = 0; }
        else if (changed) { if (++idle >= 8) { for (i = 0; i < 2; i++) if (st[i].saved >= 0 && sceImposeGetParam(st[i].p) != st[i].saved) sceImposeSetParam(st[i].p, st[i].saved); changed = 0; } }
        else for (i = 0; i < 2; i++) st[i].saved = pakai ? sceImposeGetParam(st[i].p) : -1;
    }
    pspSdkSetK1(k1); return k;
}
int module_start(SceSize a, void *p) { return 0; }
int module_stop(SceSize a, void *p) { return 0; }
