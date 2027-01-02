/* Penguat suara 0..+9 dB dengan pembatas: gain turun sebelum puncak datang (tunda 64 sampel), jadi keluaran tidak pernah terpotong. */
#define KB 64
static const float KG[10] = {1.f, 1.1220f, 1.2589f, 1.4125f, 1.5849f, 1.7783f, 1.9953f, 2.2387f, 2.5119f, 2.8184f};
static volatile int aud_db; void aud_vol(int db) { aud_db = db < 0 ? 0 : db > 9 ? 9 : db; }
static struct { float g, a; s16 b[KB * 2]; } kt;
static void kuat_awal(void) { memset(&kt, 0, sizeof kt); kt.g = kt.a = KG[aud_db]; }
static void kuat(s16 *p, int n, int ch) {      /* n kelipatan 64 (576 atau 1152), di tempat */
    float G = KG[aud_db];
    for (int i = 0; i + KB <= n; i += KB, p += KB * ch) {
        int z = KB * ch, pk = 1; for (int k = 0; k < z; k++) { int v = p[k] < 0 ? -p[k] : p[k]; if (v > pk) pk = v; }
        float a = 31000.f / pk, e = kt.g * 1.006f; if (a > G) a = G;
        if (e > a) e = a; if (e > kt.a) e = kt.a;                    /* ujung blok lama: aman untuk blok lama dan blok baru */
        float g = kt.g, d = (e - g) / KB;
        for (int k = 0; k < KB; k++, g += d) for (int c = 0; c < ch; c++) { int j = k * ch + c; s16 in = p[j]; p[j] = (s16)(kt.b[j] * g); kt.b[j] = in; }
        kt.g = e; kt.a = a;
    }
}
