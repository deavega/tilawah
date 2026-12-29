# Tilawah

Pembaca Al-Qur'an luring untuk **PSP** (semua model, termasuk PSP Go), **PS Vita**, dan **Nintendo DS**, dengan terjemahan Kemenag, warna dan penjelasan tajwid, pencarian, penanda, dan murotal.

![Tampilan](docs/tampilan.png)

Versi Nintendo DS: mushaf di layar atas, terjemahan di layar sentuh.

![Tampilan Nintendo DS](docs/tampilan-ds.png)

## Fitur

- Teks Mushaf Standar Indonesia dengan huruf LPMQ Isep Misbah
- Terjemahan Kemenag Edisi Penyempurnaan 2019, catatan kaki, dan transliterasi
- Tajwid berwarna; tiap ayat bisa dibuka hukum bacaannya beserta alasannya
- 35 materi tajwid dan tanda waqaf dengan contoh ayat
- Cari `yasin`, `2:255`, `baqarah 255`, `juz 30`, atau kata terjemahan
- Posisi baca tersimpan otomatis, penanda, 4 tema, 3 ukuran huruf
- Murotal Syekh Mahmud Khalil Al-Husary per ayat, dengan pengulangan untuk hafalan

## Unduh

Ambil dari halaman [Releases](https://github.com/deavega/tilawah/releases/latest), tidak perlu git.

| Berkas | Untuk | Ukuran |
|---|---|---|
| [Tilawah-PSP-Go.zip](https://github.com/deavega/tilawah/releases/latest/download/Tilawah-PSP-Go.zip) | PSP semua model: 1000, 2000, 3000, Street (E1000), Go | 4 MB |
| [Tilawah.vpk](https://github.com/deavega/tilawah/releases/latest/download/Tilawah.vpk) | PS Vita | 5 MB |
| [Tilawah-DS.zip](https://github.com/deavega/tilawah/raw/main/rilis/Tilawah-DS.zip) | Nintendo DS, DS Lite, DSi, DSi XL (flashcart); **uji coba**, belum dicoba di konsol asli | 4 MB |
| [murotal-juz30.zip](https://github.com/deavega/tilawah/releases/latest/download/murotal-juz30.zip) | suara Al-Fatihah + Juz 30 | 42 MB |
| [murotal-30juz.zip](https://github.com/deavega/tilawah/releases/latest/download/murotal-30juz.zip) | suara lengkap 114 surah | 1,2 GB |

Pilih satu aplikasi sesuai perangkat. Murotal opsional; pilih salah satu, isinya sama untuk PSP, Vita, dan DS.

## Pasang

### PSP semua model (custom firmware)
1. Ekstrak `Tilawah-PSP-Go.zip`, salin folder `Tilawah` ke `PSP/GAME/` di Memory Stick (PSP Go: memori internal atau M2).
2. Untuk suara: ekstrak zip murotal, salin folder `murotal` ke dalam folder `Tilawah` tadi.

```text
Memory Stick (PSP Go: memori internal atau M2)
└── PSP/
    └── GAME/
        └── Tilawah/
            ├── EBOOT.PBP
            ├── quran.dat
            ├── BACA_DULU.txt
            ├── save.dat          (dibuat otomatis: posisi baca, penanda)
            └── murotal/          (opsional)
                ├── 001.mur
                ├── ...
                └── 114.mur
```

### PS Vita (HENkaku/Ensō atau h-encore)
1. Salin `Tilawah.vpk` ke Vita, pasang lewat VitaShell. Setelah terpasang, berkas `.vpk` boleh dihapus.
2. Untuk suara: ekstrak zip murotal, salin folder `murotal` ke `ux0:data/Tilawah/`. Folder ini dibuat otomatis saat aplikasi pertama kali dibuka.

```text
ux0:
├── Tilawah.vpk                   (hanya untuk memasang)
└── data/
    └── Tilawah/
        ├── save.dat              (dibuat otomatis: posisi baca, penanda)
        └── murotal/              (opsional)
            ├── 001.mur
            ├── ...
            └── 114.mur
```

### Nintendo DS, DS Lite, DSi, DSi XL (flashcart)
1. Ekstrak `Tilawah-DS.zip`, salin folder `Tilawah` ke akar kartu SD flashcart, lalu buka `Tilawah.nds` dari menu flashcart.
2. Untuk suara: ekstrak zip murotal, salin folder `murotal` ke dalam folder `Tilawah` tadi.

```text
Kartu SD flashcart
└── Tilawah/
    ├── Tilawah.nds
    ├── BACA_DULU.txt
    ├── LISENSI-Helix.txt
    ├── save.dat                  (dibuat otomatis: posisi baca, penanda)
    └── murotal/                  (opsional)
        ├── 001.mur
        ├── ...
        └── 114.mur
```

Pastikan tidak bertumpuk menjadi `murotal/murotal/001.mur`. Dengan paket Juz 30, isi foldernya hanya `001.mur` dan `078.mur` sampai `114.mur`.

`unduh_murotal.py` disediakan bagi yang ingin membuat berkas murotal sendiri dari everyayah.com.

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

Di Nintendo DS: A = menu, B = kembali, X = tajwid, Y = penanda; tombol lain sama, dan layar bawah bisa disentuh.

Di Vita juga bisa disentuh: geser untuk menggulir, ketuk ayat untuk memilih, ketuk lagi untuk tajwid, tahan untuk menu, ketuk judul atas untuk menampilkan tombol.

## Susunan kode

- `src/app.c`: inti aplikasi PSP dan Vita
- `src/main.c`: platform PSP; `vita/main.c`: platform Vita; `src/host.c`: simulator desktop
- `nds/`: versi Nintendo DS (`app.c` aplikasi, `main.c` platform, `gambar.c` perender, `host.c` simulator)
- `tools/build.py`: membuat `quran.dat` (`SCALE=2` untuk Vita, `DS=1` untuk Nintendo DS); `tools/tajwid.py`: mesin tajwid; `tools/verify_tajwid.py`: uji silang; `tools/source.py`: daftar koreksi spasi

## Bangun sendiri

```bash
# PSP, dengan pspdev
make

# PS Vita, dengan VitaSDK dan libvita2d
cmake -S vita -B build && cmake --build build

# Nintendo DS, dengan BlocksDS
make -C nds
```

## Kredit dan sumber data

Terima kasih kepada semua pihak yang karyanya dipakai di sini.

| Bagian | Sumber |
|---|---|
| Teks Arab, terjemahan, transliterasi, catatan kaki | Kementerian Agama RI, *Al-Qur'an dan Terjemahannya*, Edisi Penyempurnaan 2019 ([quran.kemenag.go.id](https://quran.kemenag.go.id)) |
| Dataset JSON | [haidarhafiz21/alquran-terjemahan](https://github.com/haidarhafiz21/alquran-terjemahan) |
| Murotal | Syekh Mahmud Khalil Al-Husary, rekaman per ayat dari [EveryAyah.com](https://everyayah.com) |
| Huruf Arab | LPMQ Isep Misbah, © Lajnah Pentashihan Mushaf Al-Qur'an, Kementerian Agama RI |
| Huruf Latin | [Inter](https://github.com/rsms/inter) oleh Rasmus Andersson (SIL OFL 1.1) |
| Data pembanding tajwid | [cpfair/quran-tajweed](https://github.com/cpfair/quran-tajweed) (CC BY 4.0) |
| Pemutar MP3 (PSP, Vita) | [minimp3](https://github.com/lieff/minimp3) oleh lieff (CC0) |
| Pemutar MP3 (DS) | Helix MP3 Decoder, RealNetworks ([RPSL](nds/helix/RPSL.txt)), lewat [ultraembedded/libhelix-mp3](https://github.com/ultraembedded/libhelix-mp3) |
| Grafis PS Vita | [libvita2d](https://github.com/xerpi/libvita2d) oleh xerpi |
| SDK | [pspdev](https://github.com/pspdev), [VitaSDK](https://vitasdk.org), dan [BlocksDS](https://github.com/blocksds/sdk) |

Audio diambil apa adanya dari EveryAyah.com, lalu digabung per surah tanpa diubah atau dikompresi ulang. Hak atas teks, terjemahan, huruf, dan rekaman tetap pada pemiliknya masing-masing. Bila Anda pemilik hak dan berkeberatan, silakan buka [issue](https://github.com/deavega/tilawah/issues).

## Catatan

- Aplikasi ini **bukan produk resmi** Kementerian Agama dan **belum ditashih** LPMQ.
- Sebagian spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat; daftarnya ada di `tools/source.py`.
- Tajwid dihitung otomatis dan materinya ditulis sebagai ringkasan. Untuk belajar tajwid, talaqqi dengan guru tetap yang utama.
