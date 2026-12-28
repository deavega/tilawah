# Tilawah

Pembaca Al-Qur'an luring untuk **PSP Go** dan **PS Vita**, dengan terjemahan Kemenag, warna dan penjelasan tajwid, pencarian, penanda, dan murotal.

![Tampilan](docs/tampilan.png)

## Fitur

- Teks Mushaf Standar Indonesia dengan huruf LPMQ Isep Misbah
- Terjemahan Kemenag Edisi Penyempurnaan 2019, catatan kaki, dan transliterasi
- Tajwid berwarna; tiap ayat bisa dibuka hukum bacaannya beserta alasannya
- 35 materi tajwid dan tanda waqaf dengan contoh ayat
- Cari `yasin`, `2:255`, `baqarah 255`, `juz 30`, atau kata terjemahan
- Posisi baca tersimpan otomatis, penanda, 4 tema, 3 ukuran huruf
- Murotal Syekh Mahmud Khalil Al-Husary per ayat, dengan pengulangan untuk hafalan

## Pasang

### PSP Go (custom firmware)
Ekstrak `rilis/Tilawah-PSP-Go.zip`, salin folder `Tilawah` ke `PSP/GAME/`.

### PS Vita (HENkaku/Ensō atau h-encore)
Salin `rilis/Tilawah.vpk` ke Vita, lalu pasang lewat VitaShell.

### Murotal
```bash
python3 unduh_murotal.py          # Al-Fatihah + Juz 30
python3 unduh_murotal.py semua    # 30 juz
```
Salin folder `murotal` yang dihasilkan ke `PSP/GAME/Tilawah/` (PSP) atau `ux0:data/Tilawah/` (Vita).

## Tombol saat membaca

| Tombol | Fungsi |
|---|---|
| R / L | halaman berikut / sebelumnya |
| Atas / Bawah | pindah ayat |
| Kiri / Kanan | pindah surah |
| Analog | gulir bebas |
| □ | tajwid ayat ini |
| △ | simpan / hapus penanda |
| X | menu |
| SELECT | putar / jeda murotal |
| START | pengaturan |
| O | kembali / hentikan murotal |

Di Vita juga bisa disentuh: geser untuk menggulir, ketuk ayat untuk memilih, ketuk lagi untuk tajwid, tahan untuk menu, ketuk judul atas untuk menampilkan tombol.

## Susunan kode

- `src/app.c`: inti aplikasi, dipakai kedua perangkat
- `src/main.c`: platform PSP; `vita/main.c`: platform Vita; `src/host.c`: simulator desktop
- `tools/build.py`: membuat `quran.dat` (`SCALE=2` untuk Vita); `tools/tajwid.py`: mesin tajwid; `tools/verify_tajwid.py`: uji silang; `tools/source.py`: daftar koreksi spasi

## Bangun sendiri

```bash
# PSP, dengan pspdev
make

# PS Vita, dengan VitaSDK dan libvita2d
cmake -S vita -B build && cmake --build build
```

## Sumber dan hak cipta

- Teks, terjemahan, transliterasi, catatan kaki: Kementerian Agama RI, lewat [haidarhafiz21/alquran-terjemahan](https://github.com/haidarhafiz21/alquran-terjemahan)
- Huruf LPMQ Isep Misbah © Lajnah Pentashihan Mushaf Al-Qur'an; Inter (SIL OFL)
- Pembanding tajwid: [cpfair/quran-tajweed](https://github.com/cpfair/quran-tajweed) (CC BY 4.0)
- Murotal: everyayah.com; pemutar MP3: [minimp3](https://github.com/lieff/minimp3) (CC0); grafis Vita: libvita2d

Aplikasi ini bukan produk resmi Kementerian Agama dan **belum ditashih** LPMQ. Sebagian spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat; daftarnya ada di `tools/source.py`. Untuk belajar tajwid, talaqqi dengan guru tetap yang utama.
