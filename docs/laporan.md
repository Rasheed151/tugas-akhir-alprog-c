# Laporan Akhir Proyek: Sistem Manajemen Risiko Peminjaman Inventaris UKM

* **Nama:** Muhammad Rasheed Muhyiddien
* **Program Studi:** Mekatronika dan Kecerdasan Buatan
* **Kelas:** 1A

---

## 1. Analisis Masalah dan Bukti Tahap Empathize
* **Konteks dan Pengguna:** Orang yang ingin memonitoring pola makan mereka secara sederhana, Khususnya para anak kost yang baru pertama kali merantau.
* **Masalah dan Cara Penanganan Saat Ini:** Dengan adanya pencatatan pola makan, maka kita dapat setidaknya tau pola makan kita dan memperbaikinya dengan segera. sehingga dapat mencegah kondisi tubuh menjadi lebih buruk
* **Bukti Tahap Empathize:** Dari beberapa survei yang saya lakukan secara langsung, banyak anak kost yang pertama kali merantau disekitar kampus yang belakangan merasa gampang lelah dikarenakan kondisi kesehatan yang kurang fit tidak terkecuali saya sendiri. dan kemungkinan besar ini disebabkan oleh pola tidur dan pola makan yang buruk, sehingga saya membuat program ini untuk membantu saya dan yang membutuhkan untuk memonitoring pola makan mereka dan memperbaikinya.

## 2. Solusi, Kriteria Risiko, dan Batasan Program
Program berbasis terminal dalam bahasa C ini membantu mencatat pola makan dan memberikan hasil setiap minggu dengan alur seperti ini:
* **Status:**
  * `Sudah sehat`: Jika pada setiap aspek, minimal dikonsumsi 4 kali seminggu.
  * `Belum sehat`: Jika dalam 1 minggu mengomsumsi kurang dari 4 kali pada setiap aspek yang harus diinput.
* **Batasan Program:** Supaya program dapat tetap realistis dan bisa digunakan oleh orang awam, makan kriteria pola makan sehat disederhanakan pada bare minimum.

## 3. Rancangan Data dan Pembagian 14 Fungsi
Data monitoring pola makan disimpan menggunakan array of struct `polaMakan data[100]` yang memuat tanggal (`tanggal tgl`) serta 4 atribut gizi boolean (`karbohidrat`, `protein`, `serat`, `vitamin`), ditambah struct `ringkasan` untuk merekap total mingguan.

Program dibagi menjadi **14 fungsi** di luar `main`:
1. `hariIni()`: Mengambil tanggal hari ini dari sistem.
2. `inputTanggalValid()`: Memvalidasi input tanggal manual agar sesuai kalender.
3. `cariTanggal()`: Mencari indeks tanggal tertentu di dalam array data.
4. `cariTanggalPertama()`: Mengonversi tanggal menjadi nomor urut hari untuk hitungan selisih.
5. `sisaHari()`: Menghitung tanggal `n` hari ke depan secara otomatis.
6. `inputPolaMakan()`: Meminta dan memvalidasi input 4 nutrisi harian (`1`/`0`).
7. `tampilkanDetail()`: Menampilkan status 4 nutrisi harian dalam satu baris.
8. `hasil()`: Mengevaluasi total konsumsi nutrisi terhadap batas sehat (minimal 4 hari).
9. `simpanData()`: Menyimpan nama dan seluruh data dari memori ke file teks.
10. `muatData()`: Membaca nama dan riwayat data dari file teks saat program mulai.
11. `inputData()`: Menambahkan catatan pola makan baru (hari ini atau tanggal lain).
12. `editData()`: Mengubah catatan nutrisi pada tanggal yang sudah tersimpan.
13. `tampilPerMinggu()`: Mengelompokkan dan mengevaluasi riwayat data per 7 hari.
14. `detailPerMinggu()`: Menampilkan rincian harian selama 7 hari dari tanggal awal pilihan pengguna.


## 4. Alasan Pemilihan Algoritma Searching dan Pengelompokan
- **Algoritma Pencarian (`cariTanggal`):** Untuk mencari data berdasarkan tanggal, saya menggunakan **Linear Search** karena jumlah maksimal data hanya 100 (`polaMakan data[100]`). Dengan kapasitas segini, pengecekan satu per satu dari awal sudah cukup cepat dan memungkinkan program langsung mencari tanggal saat input maupun edit tanpa perlu mengurutkan data terlebih dahulu.
- **Alasan Tidak Menggunakan Sorting (`tampilPerMinggu`):** Pada program ini saya tidak memakai algoritma pengurutan khusus karena pengguna bisa saja menginput data tanggal lampau secara acak dan urutan penyimpanan di file tidak perlu diubah. Sebagai gantinya, tanggal diubah menjadi nomor urut hari menggunakan `cariTanggalPertama` lalu dikelompokkan per 7 hari dengan rumus `(n - awal) / 7`.
- **Alur Kerja Pencarian:** Program akan memeriksa setiap baris catatan mulai dari indeks ke-0 hingga data terakhir (`jumlah - 1`). Jika komponen hari, bulan, dan tahun sama dengan tanggal yang dicari, program langsung mengembalikan nomor indeksnya, atau mengembalikan `-1` jika tanggal tersebut belum pernah diisi.

## 5. Keterbatasan dan Rencana Pengembangan
Keterbatasaan yang saya hadapi ada pada kurang pemahaman cara menentukan pola makan sehat secara menyeluruh serta beberapa fungsi yang tidak saya gunakan dengan alasan skill saya yang kurang memadai, seperti salah satu contohnya daya tidak terlalu memahi konsep buffer dan tidak dapat mengimplementasikannya secara menyeluruh pada program ini.