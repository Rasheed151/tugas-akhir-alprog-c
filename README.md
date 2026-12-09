# Progam Monitoring Pola Makan Anak Kost
+ **Nama**  : Muhammad Rasheed Muhyiddien 
+ **Kelas** : MKB_1A 
+ **Mata Kuliah** : Algoritma dan Pemrograman 
+ **Progam Studi** : Mekatronika dan Kecerdasan Buatan

---

## Ringkasan masalah, calon pengguna, solusi, dan batasan

+  **Masalah :** Banyak anak kos yang baru pertama kali merantau, dan banyak dari mereka yang belum terbiasa untuk mengatur pola makan mereka sendiri. Pola makan yang tidak seimbang dapat menurunkan daya tahan tumbuh hingga menyebabkan jatuh sakit.
+  **Calon Pengguna :**  Anak Kost dan orang-orang yang ingin mengatur pola makan secara sederhana.
+  **Solusi :** Program ini hadir untuk membantu melakukan monitoring pola makan dengan cara mencatat asupan makan harian serta memberikan hasil rekap setiap minggu.
+  **Batasan :** Program ini hanya mencatat pola makan secara sederhana seperti karbohidrat, protein, serat, kalsium/vitamin .Hal ini bertujuan untuk menjaga program tetap realistis serta dapat digunakan semua orang yang awam atau baru memulai mengatur pola makan mereka.

---

## Daftar fitur dan pemetaan konsep

Seluruh implementasi program berada di file utama (`main.c`):

| Konsep / Fitur | Implementasi | Menu di Program | Lokasi di Kode |
| :--- | :--- | :--- | :--- |
| **Struct & Array** | `struct polaMakan` (`tgl`, `karbohidrat`, `protein`, `serat`, `vitamin`) dengan array `data[100]` berkapasitas maksimal 100 item, serta `struct tanggal` untuk validasi tanggal dengan bantuan pustaka `<time.h>` dan `struct ringkasan` untuk akumulasi evaluasi mingguan. | — *(Struktur Dasar)* | `tanggal`, `polaMakan`, `ringkasan`, & `main()` |
| **Data Contoh & Inisialisasi** | Menggunakan file eksternal terpisah (`data/contoh-data`) untuk menyimpan data secara permanen tanpa perlu fungsi data dummy. Jika file belum tersedia atau masih kosong (pengguna baru), program otomatis meminta pengguna memasukkan nama terlebih dahulu. | — *(Otomatis membaca data saat mulai)* | `muatData()`, `simpanData()`, & `main()` |
| **Tambah Data & Validasi** | Menambahkan catatan gizi harian (otomatis tanggal hari ini atau input manual `DD/MM/YYYY`), validasi kalender agar tidak melebihi hari ini, pencegahan duplikasi tanggal, serta validasi input biner (`1` = Iya, `0` = Tidak) untuk 4 indikator gizi lalu menyimpannya ke file. | **Menu 1:** `Input data monitoring` | `inputData()`, `hariIni()`, `inputTanggalValid()`, & `inputPolaMakan()` |
| **Edit Data & Searching (*Linear Search*)** | Mencari posisi indeks catatan berdasarkan input tanggal (`DD/MM/YYYY`) menggunakan metode *Linear Search*, menampilkan rincian data lama, memperbarui 4 komponen gizi, lalu menyimpan perubahan ke file. | **Menu 2:** `Edit data monitoring` | `editData()`, `cariTanggal()`, & `tampilkanDetail()` |
| **Pengolahan Data Bermakna (Rekap Mingguan)** | Mengelompokkan data berdasarkan rentang 7 hari sejak tanggal paling awal, mengecek kelengkapan hari (`7/7 hari`), serta menentukan status kesehatan (`sudah makan sehat` jika tiap indikator terpenuhi minimal 4 hari dalam seminggu). | **Menu 3:** `Tampilkan data per minggu` | `tampilPerMinggu()` & `cariTanggalPertama()` |
| **Laporan Detail & Kalkulasi Rentang Tanggal** | Menampilkan rincian status konsumsi harian selama 7 hari berturut-turut mulai dari tanggal pertama yang dimasukkan pengguna beserta total pemenuhan tiap gizi dan status makan sehatnya. | **Menu 4:** `Detail data per minggu` | `detailPerMinggu()`, `sisaHari()`, & `tampilkanDetail()` |
| **Kontrol Alur Menu** | Perulangan `do-while` dengan percabangan `switch-case` untuk mengelola navigasi menu utama (`1–5`) hingga pengguna memilih keluar. | **Semua Menu (1–5)** | `main()` |

---

## Lingkungan Pengujian, Proses Kompilasi, dan Panduan Penggunaan

### 1. Spesifikasi Lingkungan & Kompilasi
Program **Monitoring Pola Makan Mingguan** dikompilasi dan diuji pada lingkungan pengembangan berikut:
+ **Perangkat & Editor:** Sistem Operasi Windows menggunakan editor **Visual Studio Code** (terminal PowerShell) dengan compiler **MinGW / MSYS2 GCC** (`gcc.exe`).
+ **Lokasi File & Struktur Proyek:** Kode sumber utama disimpan di dalam direktori `src/main.c`, berdampingan dengan folder penyimpanan data (`data/contoh-data`).
+ **Perintah Kompilasi:** Masuk ke direktori `src/` melalui terminal, lalu jalankan perintah kompilasi berikut:
  ```powershell
  gcc main.c -o main
  ```
+ **Cara Menjalankan Aplikasi:** Setelah proses kompilasi menghasilkan file `main.exe`, jalankan program di terminal menggunakan tombol **Run** pada pojok kanan atas VS Code atau melalui perintah berikut:
  ```powershell
  .\main
  ```
## Lingkungan Pengujian, Proses Kompilasi, dan Panduan Penggunaan

### 2. Alur Penggunaan Program
Saat pertama kali dijalankan, program otomatis membaca file `data/contoh-data` untuk memuat nama user dan data riwayat pola makan yang sudah ada (jika file masih kosong karena user baru, program otomatis meminta user memasukkan namanya terlebih dahulu), lalu menampilkan sapaan serta daftar menu utama (`Halo <Nama>! Apa yang kamu butuhkan?`):
1. Input data monitoring (`Pilih: 1`): Memasukkan catatan pola makan harian dengan memilih input otomatis untuk tanggal hari ini (`1`) atau memasukkan tanggal lain secara manual dalam format `DD/MM/YYYY` (`2`), lalu menjawab 4 pertanyaan gizi (`1` untuk Iya, `0` untuk Tidak) sebelum otomatis tersimpan ke file.
2. Edit data monitoring (`Pilih: 2`): Memasukkan tanggal catatan yang ingin diubah (`DD/MM/YYYY`). Jika tanggalnya ditemukan, program menampilkan data lama lalu meminta input baru untuk keempat komponen gizi (karbohidrat, protein, serat, vitamin) dan menyimpannya kembali ke file.
3. Tampilkan data per minggu (`Pilih: 3`): Menampilkan rekap evaluasi pola makan yang dikelompokkan otomatis per 7 hari dari tanggal paling awal hingga terbaru, lengkap dengan info jika data minggunya belum penuh (`< 7/7 hari`) atau status sudah/belum makan sehat jika sudah lengkap.
4. Detail data per minggu (`Pilih: 4`): Memasukkan tanggal pada hari pertama (`DD/MM/YYYY`) untuk melihat rincian catatan pola makan selama 7 hari berturut-turut ke depan, total hari terisi, perolehan masing-masing gizi, serta status makan sehatnya.
5. Keluar (`Pilih: 5`): Menghentikan perulangan menu utama dan menutup program monitoring pola makan.
---

## Tautan Dokumen Repositori

+ [Usulan masalah](docs/usulan-masalah.md)
+ [Rancangan Program](docs/rancangan.md)
+ [Laporan Projek](docs/laporan.md)
+ [Alur/catatan Proses Pengerjaan ](docs/pengujian.md)
+ [Pernyataan Penggunaan AI ](docs/penggunaan-ai.md)
---

## Video Presentasi

+ Link Vidio penjelasan (Max.3 menit ) : [Youtube penjelsan]([https://youtu.be/hSH4oLGHqhY?si=vX9nFGIlJE6HlylD](https://youtu.be/dV1LUBGkFuM))

---

## Keterbatasan program dan sumber pustaka/kode yang digunakan.

+ **Keterbatasan :** Program ini hanya untuk memonitor pola makan secara sederhana, belum secara menyuluruh hingga ke tipe-tipe portein dan lain sebagainya guna mudah digunakan oleh orang awam. serta masih banyak beberap ke-efektifan seperti buffer yang masih nyangkut jika salah input belum bisa terselesaikan karena saya masih belum memahami konsep tersebut secara menyeluruh

+ **Sumber Pustaka :** **(`<stdio.h>`, `<string.h>`, `<time.h>`, `<stdbool.h>`):** Digunakan untuk fungsi input/output terminal (`printf`, `scanf`, `getchar`), fungsi manipulasi string (`strcpy`) pada pengisian data awal, fungsi  validasi tanggal serta pemformatan struktur data, serta tipe data boolean untuk menyimpan data setiap aspek monitoring.
