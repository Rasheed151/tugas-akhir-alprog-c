# Rancangan Program dan Flowchart

## 1. Diagram Alir (Flowchart)

### 1.1 Alur Utama Program
![Flowchart Alur Utama](images\mulai.jpg)

### 1.2 Input data
![Flowchart input data](images\fungsi1.jpg)

### 1.3 Edit data
![Flowchart Edit data](images\fungsi2.jpg)

### 1.4 Pengelompokan, Pengurutan dan laporan mingguan
![Flowchart Pengelompokan, Pengurutan dan laporan mingguan](images\fungsi3.jpg)

### 1.5 Laporan mingguan dengan tanggal custom
![Flowchart Laporan mingguan dengan tanggal custom](images\fungsi5.jpg)

### 1.6 Alur Penentuan Status Risiko dan Pencarian (Linear Search)
* **Status Hasil laporan minmgguan (`hasil`):** Menghitung nilai/point pada setiap aspek dengan minimal point 4 pada setiap minggu maka pola makan akan dianggap sehat, tetapi jika tidak terpenuhi maka pola makan masih belum sehat.
* **laporan mingguan custom (`cariTanggalPertama`):** Fungsi akan memcocokan data tanggal yang ingin dicari dengan data tanggal yang disimpan jika ada dan tanggal valid, maka program akan berlanjut ke _cariTanggalPertama()_ untuk mencari data 6 hari kedepan agar bisa direkap dan dibuat laporan .

---

## 2. Rancangan Struktur Data (`tanggal`, `polaMakan`, `ringkasan`)

Program menggunakan 3 tipe data bentukan (`typedef struct`), dengan data utama `polaMakan` disimpan dalam array statis berkapasitas `100` (`polaMakan data[100];`) serta disimpan secara persisten ke berkas teks (`FILE_DATA`):

### A. `struct tanggal`
Menyimpan komponen tanggal pencatatan harian:

| Nama Atribut | Tipe Data | Ukuran / Keterangan |
| :--- | :--- | :--- |
| `hari` | `int` | Tanggal dalam bulan (`1`–`31`). |
| `bulan` | `int` | Bulan dalam tahun (`1`–`12`). |
| `tahun` | `int` | Tahun 4 digit (contoh: `2026`). |

### B. `struct polaMakan`
Menyimpan catatan asupan gizi harian pada tanggal tertentu:

| Nama Atribut | Tipe Data | Ukuran / Keterangan |
| :--- | :--- | :--- |
| `tgl` | `tanggal` | Struct tanggal pencatatan (`DD/MM/YYYY`). |
| `karbohidrat` | `bool` | Status konsumsi karbohidrat (`true` = Iya / `1`, `false` = Tidak / `0`). |
| `protein` | `bool` | Status konsumsi protein (`true` = Iya / `1`, `false` = Tidak / `0`). |
| `serat` | `bool` | Status konsumsi serat (`true` = Iya / `1`, `false` = Tidak / `0`). |
| `vitamin` | `bool` | Status konsumsi buah/susu (`true` = Iya / `1`, `false` = Tidak / `0`). |

### C. `struct ringkasan`
Menyimpan akumulasi jumlah hari dan total pemenuhan masing-masing komponen gizi dalam rentang mingguan (7 hari):

| Nama Atribut | Tipe Data | Ukuran / Keterangan |
| :--- | :--- | :--- |
| `hari` | `int` | Jumlah hari yang datanya sudah terisi dalam 1 minggu (`0`–`7`). |
| `karbohidrat` | `int` | Total hari mengonsumsi karbohidrat dalam 1 minggu (`0`–`7`). |
| `protein` | `int` | Total hari mengonsumsi protein dalam 1 minggu (`0`–`7`). |
| `serat` | `int` | Total hari mengonsumsi serat dalam 1 minggu (`0`–`7`). |
| `vitamin` | `int` | Total hari mengonsumsi buah/susu dalam 1 minggu (`0`–`7`). |

---

## 3. Daftar dan Pembagian Tugas Fungsi (14 Fungsi di Luar `main`)

1. `hariIni()` : Mengambil tanggal sistem saat ini secara otomatis menggunakan pustaka `<time.h>` dan mengembalikannya dalam tipe `tanggal`.
2. `inputTanggalValid(tanggal *tanggalInputan)` : Membaca input tanggal manual (`DD/MM/YYYY`) serta memvalidasi keabsahan kalender (seperti jumlah hari per bulan/tahun kabisat) dan memastikan tanggal tidak melebihi hari ini.
3. `cariTanggal(polaMakan data[], int jumlah, tanggal tanggalInputan)` : Mencari indeks data pada array `data` yang cocok dengan `tanggalInputan` menggunakan *Linear Search* (mengembalikan `-1` jika tidak ditemukan).
4. `cariTanggalPertama(tanggal tanggalInputan)` : Mengonversi struktur `tanggal` menjadi jumlah hari relatif (epoch days) untuk menghitung selisih hari dan pengelompokan minggu.
5. `sisaHari(tanggal tanggalInputan, int n)` : Menghitung tanggal `n` hari ke depan dari `tanggalInputan` secara otomatis menangani pergantian bulan maupun tahun.
6. `inputPolaMakan(polaMakan *x)` : Membaca dan memvalidasi input biner (`1` = Iya, `0` = Tidak) untuk 4 indikator gizi harian (`karbohidrat`, `protein`, `serat`, dan `vitamin`).
7. `tampilkanDetail(polaMakan d)` : Menampilkan rincian status konsumsi keempat komponen gizi dalam format teks terbaca (`Iya` atau `Tidak`).
8. `hasil(ringkasan r)` : Menampilkan total skor mingguan tiap komponen gizi dan mengevaluasi status kesehatan berdasarkan ambang batas minimal 4 hari untuk setiap indikator.
9. `simpanData(char nama[], polaMakan data[], int jumlah)` : Menyimpan nama pengguna dan seluruh isi array `polaMakan` ke dalam file eksternal (`FILE_DATA`).
10. `muatData(char nama[], polaMakan data[])` : Membaca data tersimpan dari file eksternal saat program dimulai, atau meminta input nama pengguna baru jika file belum tersedia.
11. `inputData(char nama[], polaMakan data[], int *jumlah)` : Mengelola menu penambahan data harian baru (hari ini atau tanggal lain), mencegah duplikasi tanggal, menambah jumlah data, dan menyimpannya ke file.
12. `editData(char nama[], polaMakan data[], int jumlah)` : Mencari catatan pola makan berdasarkan tanggal tertentu, menampilkan data lama, memperbaruinya dengan input baru, lalu menyimpan perubahan ke file.
13. `tampilPerMinggu(char nama[], polaMakan data[], int jumlah)` : Mengelompokkan seluruh catatan berdasarkan rentang 7 hari sejak tanggal paling awal, memeriksa kelengkapan 7 hari, dan menampilkan evaluasi pola makan sehat per minggu.
14. `detailPerMinggu(char nama[], polaMakan data[], int jumlah)` : Menampilkan rincian catatan harian selama 7 hari berturut-turut mulai dari tanggal awal yang dimasukkan pengguna beserta rekap evaluasi status sehatnya.

---

## 4. Gambaran Kode (Non-Final)
```c
int muatData(char nama[], polaMakan data[])
{
    FILE *file = fopen(FILE_DATA, "r");

    // ini nama, emang disini
    if (file == NULL || fgets(nama, 50, file) == NULL)
    {
        if (file != NULL)
            fclose(file);

        printf("Masukan nama anda: ");
        scanf(" %49[^\n]", nama);
        simpanData(nama, data, 0);
        return 0;
    }

    nama[strcspn(nama, "\n")] = '\0';

    int jumlah = 0, k, p, s, v;
    while (jumlah < 100 &&
           fscanf(file, "%d/%d/%d %d %d %d %d",
                  &data[jumlah].tgl.hari, &data[jumlah].tgl.bulan, &data[jumlah].tgl.tahun,
                  &k, &p, &s, &v) == 7)
    {
        data[jumlah].karbohidrat = k;
        data[jumlah].protein = p;
        data[jumlah].serat = s;
        data[jumlah].vitamin = v;
        jumlah++;
    }

    fclose(file);
    return jumlah;
}
```

## 5. Kendala Perancangan dan Upaya Perbaikan

* **Kendala:** Jika input angka diisi huruf, program jadi *infinite loop* karena huruf tadi masih tertinggal di *input buffer*. Input string pakai `%s` polos juga bisa melebihi ukuran array.
* **Upaya Perbaikan:** Bisa menggunakan buffer tapi saya masih belum terlalu menguasai buffer dan memilih tidak menggunakanya terlebih dahulu