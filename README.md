# Tilawah

Pembaca Al-Qur'an luring untuk **PSP** (semua model, termasuk PSP Go) dan **PS Vita**, dengan terjemahan Kemenag, warna dan penjelasan tajwid, pencarian, penanda, dan murotal.

![Tampilan](docs/tampilan.png)

Versi lain: [Nintendo DS](https://github.com/deavega/tilawah-ds) · [Nintendo 3DS](https://github.com/deavega/tilawah-3ds) · [Nintendo Switch](https://github.com/deavega/tilawah-switch)

## Fitur

- Teks Mushaf Standar Indonesia dengan huruf LPMQ Isep Misbah
- Terjemahan Kemenag Edisi Penyempurnaan 2019, catatan kaki, dan transliterasi
- Tajwid berwarna; tiap ayat bisa dibuka hukum bacaannya beserta alasannya
- 35 materi tajwid dan tanda waqaf dengan contoh ayat; 151 contoh bisa didengar langsung di kata yang dimaksud, tanpa perlu paket murotal (□)
- Cari `yasin`, `2:255`, `baqarah 255`, `juz 30`, atau kata terjemahan
- Posisi baca tersimpan otomatis, penanda, 4 tema, 3 ukuran huruf
- Murotal Syekh Mahmud Khalil Al-Husary per ayat, dengan pengulangan untuk hafalan

## Unduh

Ambil dari halaman [Releases](https://github.com/deavega/tilawah/releases/latest), tidak perlu git.

| Berkas | Untuk | Ukuran |
|---|---|---|
| [Tilawah-PSP-Go.zip](https://github.com/deavega/tilawah/releases/latest/download/Tilawah-PSP-Go.zip) | PSP semua model: 1000, 2000, 3000, Street (E1000), Go | 4 MB |
| [Tilawah.vpk](https://github.com/deavega/tilawah/releases/latest/download/Tilawah.vpk) | PS Vita | 5 MB |
| [murotal-juz30.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-juz30.zip) | suara Al-Fatihah + Juz 30 | 42 MB |
| [murotal-30juz.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-30juz.zip) | suara lengkap 114 surah | 1,2 GB |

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
            ├── contoh.mur        (suara contoh tajwid)
            ├── BACA_DULU.txt
            ├── save.dat          (dibuat otomatis: posisi baca, penanda)
            └── murotal/          (opsional)
                ├── 001.mur
                ├── ...
                └── 114.mur
```

**Kalau PSP mati atau macet di layar logo PSP** saat Tilawah dibuka, coba nonaktifkan plugin untuk game, terutama CWCheat: buka Recovery Menu → Plugins, atau ubah angka `1` menjadi `0` di ujung barisnya di `seplugins/game.txt`. Setelah itu mulai ulang PSP. Pernah terjadi di PSP Go, dan Tilawah jalan lagi setelah CWCheat dimatikan.

**Tombol ♪** dibaca lewat modul kecil `notekey.prx`, yang dibuat otomatis di folder `Tilawah` saat aplikasi dibuka. Kalau PSP mati ketika modul itu dimuat, Tilawah melewatinya pada pembukaan berikutnya (ditandai berkas `note.tmp`) dan fitur lain tetap jalan. Hapus `note.tmp` untuk mencoba lagi.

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

Pastikan tidak bertumpuk menjadi `murotal/murotal/001.mur`. Dengan paket Juz 30, isi foldernya hanya `001.mur` dan `078.mur` sampai `114.mur`.

`unduh_murotal.py` disediakan bagi yang ingin membuat berkas murotal sendiri dari everyayah.com.

## Tombol saat membaca

| Tombol | Fungsi |
|---|---|
| R / L | halaman berikut / sebelumnya; baris terbawah selalu utuh dan ikut terbawa ke halaman berikutnya |
| Atas / Bawah | pindah ayat |
| Kiri / Kanan | pindah surah |
| Analog | gulir bebas |
| □ | tajwid ayat ini |
| △ | simpan / hapus penanda |
| ♪ (PSP) | simpan penanda, tekan lagi untuk membatalkan; efek bisu bawaan tombol ini dikembalikan selama layar baca terbuka |
| X | menu |
| SELECT | putar / jeda murotal |
| START | pengaturan |
| O | kembali / hentikan murotal |

**Penguat suara** 0 sampai +9 dB untuk murotal dan contoh tajwid: X > Penguat suara saat membaca, △ di halaman materi tajwid, atau di Pengaturan. Ada pembatas supaya suara keras tidak pecah.

Di Vita juga bisa disentuh: geser untuk menggulir, ketuk ayat untuk memilih, ketuk lagi untuk tajwid, tahan untuk menu, ketuk judul atas untuk menampilkan tombol.

## Susunan kode

- `src/app.c`: inti aplikasi PSP dan Vita
- `src/main.c`: platform PSP; `vita/main.c`: platform Vita; `src/host.c`: simulator desktop
- `tools/build.py`: membuat `quran.dat` (`SCALE=2` untuk Vita); `tools/tajwid.py`: mesin tajwid; `tools/verify_tajwid.py`: uji silang; `tools/source.py`: daftar koreksi spasi

## Bangun sendiri

```bash
# PSP, dengan pspdev
make

# PS Vita, dengan VitaSDK dan libvita2d
cmake -S vita -B build && cmake --build build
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
| Waktu tiap kata untuk suara contoh tajwid | [cpfair/quran-align](https://github.com/cpfair/quran-align) (CC BY 4.0); potongan suara dari murotal Al-Husary, everyayah.com |
| Pemutar MP3 | [minimp3](https://github.com/lieff/minimp3) oleh lieff (CC0) |
| Grafis PS Vita | [libvita2d](https://github.com/xerpi/libvita2d) oleh xerpi |
| SDK | [pspdev](https://github.com/pspdev) dan [VitaSDK](https://vitasdk.org) |

Audio diambil apa adanya dari EveryAyah.com, lalu digabung per surah tanpa diubah atau dikompresi ulang. Hak atas teks, terjemahan, huruf, dan rekaman tetap pada pemiliknya masing-masing. Bila Anda pemilik hak dan berkeberatan, silakan buka [issue](https://github.com/deavega/tilawah/issues).

## Catatan

- Aplikasi ini **bukan produk resmi** Kementerian Agama dan **belum ditashih** LPMQ.
- Sebagian spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat; daftarnya ada di `tools/source.py`.
- Tajwid dihitung otomatis dan materinya ditulis sebagai ringkasan. Untuk belajar tajwid, talaqqi dengan guru tetap yang utama.
