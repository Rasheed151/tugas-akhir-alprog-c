## Judul : Progam Monitoring Bahan Pokok Anak Kost

## **A. Ringkasan Masalah**
Sering terjadi pada anak kost, khususnya yang baru pertama kali merantau dan tinggal sediri yang dimana mereka biasanya masih belum terbiasa memiliki pola makan yang bagus. tanpa adanya monitoring, biasanya kita baru sadar ketika badan mulai terasa kurang fit. 

## **B. Pengguna**
Program ini sangat cocok untuk memonitoring pola makan anak kost yang sering makan seadanya hingga lupa terhadap kesehatan pola makan

## **C.Bukti Konteks**
Saya dan beberapa teman-teman saya sering makan seadanya dan terkadang lupa memperhatikan kesehatan. bahkan beberapa teman saya ada yang baru sadar memiliki pola makan buruk ketika sudah jatuh sakit, beberapa teman saya selaku narasumber juga menyampaikan:
>“kadang suka nyepelein pola makan, dan baru sadar pas badan udah kurang sehat. tapi kadang beberapa minggu kemudian udah 
>lupa lagi buat ngejaga pola makan yang sehat

Itulah butki, mengapa saya mengusung ide ini.

## **D. Solusi**
Dari masalah tersebut saya membuat program C yang bertujuan mencatat/memonitor pola makan, dan memberikan hasil rekapan pola makan perminggu sekaligus menjadi pengingat untuk selalu menjaga pola makan supaya tidak terjadi lagi kasus sakit mendadak karena pola makan yang buruk

## **E. Batasan**
Batasan pada sisten ini, agar tetap realistis dan sesuai cakupan tugas, sebagai berikut :
1. tidak dapat mencatat pola makan secara terperinci dan menyeluruh
2. hanya dapat menampung 100 data
3. masih tidak bisa menangani error ketika user melakuakn kesalahan input dari yang seharusnya angka menggunakan huruf 
4. `Tidak bisa` data yang sudah masuk.
5. sistem pencarian yang masih terlalu kaku

## **F. Rancangan Data**
Pada rancangan data saya akan menggunakan :
1. nama **char**            | penggunaan untuk menyimpan nama pengguna di baris pertama file database (misal : `"Rasheed"`).
2. tgl **tanggal (struct)** | penggunaan untuk menyimpan tanggal pencatatan yang terdiri dari `hari`, `bulan`, dan `tahun` bertipe **int** (misal : `09/12/2026`).
3. karbohidrat **bool**     | penggunaan untuk mencatat status konsumsi karbohidrat harian (`1` = Iya, `0` = Tidak).
4. protein **bool**         | penggunaan untuk mencatat status konsumsi protein harian (`1` = Iya, `0` = Tidak).
5. serat **bool**           | penggunaan untuk mencatat status konsumsi serat harian (`1` = Iya, `0` = Tidak).
6. vitamin **bool**         | penggunaan untuk mencatat status konsumsi buah atau susu harian (`1` = Iya, `0` = Tidak).
7. ringkasan **struct**     | penggunaan untuk menampung total hari terisi (`hari`) serta akumulasi konsumsi 4 nutrisi (`karbohidrat`, `protein`, `serat`, `vitamin`) bertipe **int** saat menghitung evaluasi mingguan.

## **G. Rancangan Sorting**
Saya memanfaatakn kemampuan liblary <time.h> yang dapat mengubah tanggal ke detik dan sebaliknya untuk secara otomatis menyortir data tanggal dari yang terlama hingga yanng terbaru

## **H. Rancangan Searching**
Dikarenakan terdapat function untuk mengambil seluruh data secara sekaligus, maka fitur search dapat cukup mudah terealisasikan dengan cukup menyamakan data t.hari, t.bulan ,dan t.tahun.