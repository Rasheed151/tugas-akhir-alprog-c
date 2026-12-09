#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define FILE_DATA "C:\\Users\\TIM\\Documents\\tugas_akhir_alpro_c\\data\\contoh-data"

typedef struct
{
    int hari, bulan, tahun;
} tanggal;
typedef struct
{
    tanggal tgl;
    bool karbohidrat, protein, serat, vitamin;
} polaMakan;
typedef struct
{
    int hari;
    int karbohidrat, protein, serat, vitamin;
} ringkasan;

// BUAT OTOMATIS INPUT TANGGAL DIINPUT DATA HARI INI
tanggal hariIni()
{
    time_t sekarang = time(NULL);
    struct tm *sementara = localtime(&sekarang);
    tanggal t = {sementara->tm_mday, sementara->tm_mon + 1, sementara->tm_year + 1900};
    return t;
}
// CHECK VALIDASI INPUTAN TANGGAL MANUAL
void inputTanggalValid(tanggal *tanggalInputan)
{
    bool valid;
    do
    {
        tanggalInputan->hari = tanggalInputan->bulan = tanggalInputan->tahun = 0;
        printf("Masukan tanggal (DD/MM/YYYY): ");
        scanf("%d/%d/%d", &tanggalInputan->hari, &tanggalInputan->bulan, &tanggalInputan->tahun);

        struct tm tm = {0};
        tm.tm_mday = tanggalInputan->hari;
        tm.tm_mon = tanggalInputan->bulan - 1;
        tm.tm_year = tanggalInputan->tahun - 1900;

        time_t waktu = mktime(&tm);
        valid = waktu != -1 && tm.tm_mday == tanggalInputan->hari && tm.tm_mon == tanggalInputan->bulan - 1 && waktu <= time(NULL);

        if (!valid)
        {
            printf("Tanggal tidak valid!\n");
        }
    } while (!valid);
}
// INI BUAT FIND TANGGAL BUAT EDIT DATA
int cariTanggal(polaMakan data[], int jumlah, tanggal tanggalInputan)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (data[i].tgl.hari == tanggalInputan.hari && data[i].tgl.bulan == tanggalInputan.bulan && data[i].tgl.tahun == tanggalInputan.tahun)
            return i;
    }
    return -1;
}
// BUAT CARI 1 TANGGAL SPESIFIK BUAT FITUR LAPORAN CUSTOM
int cariTanggalPertama(tanggal tanggalInputan)
{
    struct tm tm = {0};
    tm.tm_mday = tanggalInputan.hari;
    tm.tm_mon = tanggalInputan.bulan - 1;
    tm.tm_year = tanggalInputan.tahun - 1900;
    tm.tm_hour = 12;
    return (int)(mktime(&tm) / 86400);
}
// BUAT NYARI DATA 6 HARI KEDEPANNYA(PUSING COKKKKKK)
tanggal sisaHari(tanggal tanggalInputan, int n)
{
    struct tm tm = {0};
    tm.tm_mday = tanggalInputan.hari + n;
    tm.tm_mon = tanggalInputan.bulan - 1;
    tm.tm_year = tanggalInputan.tahun - 1900;
    mktime(&tm);
    tanggal hasil = {tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900};
    return hasil;
}
//=== FUNTION TANGGAL SAMPE SINI AJJAAAAAAA AMINNNNN ===
// 4 data pola makan harian
void inputPolaMakan(polaMakan *x)
{
    const char *pertanyaan[4] = {
        "Makan karbohidrat?", "Makan protein?", "Makan serat?", "Mengkomsunsi Buah/Susu ?"};
    int jawaban[4];

    for (int i = 0; i < 4; i++)
    {
        do
        {
            printf("%s (1=Iya, 0=Tidak): ", pertanyaan[i]);
            scanf("%d", &jawaban[i]);

            if (jawaban[i] != 0 && jawaban[i] != 1)
            {
                printf("Input tidak valid, Ketik 1 atau 0.\n");
            }
        } while (jawaban[i] != 0 && jawaban[i] != 1);
    }

    x->karbohidrat = jawaban[0];
    x->protein = jawaban[1];
    x->serat = jawaban[2];
    x->vitamin = jawaban[3];
}
// data boolean
void tampilkanDetail(polaMakan d)
{
    printf("Karbo: %s | Protein: %s | Serat: %s | Vitamin: %s\n",
           d.karbohidrat ? "Iya" : "Tidak",
           d.protein ? "Iya" : "Tidak",
           d.serat ? "Iya" : "Tidak",
           d.vitamin ? "Iya" : "Tidak");
}
// function parameter sehat/tidak
void hasil(ringkasan r)
{
    printf("Total hari makan -> Karbo: %d, Protein: %d, Serat: %d, Vitamin: %d\n",
           r.karbohidrat, r.protein, r.serat, r.vitamin);

    bool sehat = r.karbohidrat >= 4 && r.protein >= 4 &&
                 r.serat >= 4 && r.vitamin >= 4;
    printf(sehat ? "Status: sudah makan sehat\n" : "Status: belum makan sehat\n");
}

// create data kefile secara langsung === INI CREATE ===
void simpanData(char nama[], polaMakan data[], int jumlah)
{
    FILE *file = fopen(FILE_DATA, "w");

    fprintf(file, "%s\n", nama);
    for (int i = 0; i < jumlah; i++)
    {
        fprintf(file, "%d/%d/%d %d %d %d %d\n",
                data[i].tgl.hari, data[i].tgl.bulan, data[i].tgl.tahun,
                data[i].karbohidrat, data[i].protein, data[i].serat, data[i].vitamin);
    }

    fclose(file);
}
// read data dari file langsung === INI READ ===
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

// function 1
void inputData(char nama[], polaMakan data[], int *jumlah)
{

    int pilih = 0;
    printf("\n1. Input data hari ini\n");
    printf("2. Input data hari lain\n");
    printf("Pilihan (1-2): ");
    scanf("%d", &pilih);

    tanggal t;
    if (pilih == 1)
    {
        t = hariIni();
    }
    else if (pilih == 2)
    {
        inputTanggalValid(&t);
    }
    else
    {
        printf("Input tidak valid!\n");
        return;
    }

    if (cariTanggal(data, *jumlah, t) != -1)
    {
        if (pilih == 1)
        {
            printf("Data hari ini sudah terisi. Gunakan menu Edit untuk mengubahnya.\n");
        }
        else
        {
            printf("Data tanggal ini sudah terisi. Gunakan menu Edit untuk mengubahnya.\n");
        }
        return;
    }

    printf("\nInput data tanggal %02d/%02d/%d\n", t.hari, t.bulan, t.tahun);
    data[*jumlah].tgl = t;
    inputPolaMakan(&data[*jumlah]);
    (*jumlah)++;

    simpanData(nama, data, *jumlah);
    printf("Amaan kudunamah!\n");
}

// funtion 2
void editData(char nama[], polaMakan data[], int jumlah)
{
    if (jumlah == 0)
    {
        printf("Tanggal ini masih kosong. Silahkan input terlebih dahulu.\n");
        return;
    }

    tanggal t;
    inputTanggalValid(&t);

    int n = cariTanggal(data, jumlah, t);
    if (n == -1)
    {
        printf("Data tanggal %02d/%02d/%d masih kosong, Silahkan input terlebih dahulu.\n",
               t.hari, t.bulan, t.tahun);
        return;
    }

    printf("\nData tanggal (%02d/%02d/%d):\n", t.hari, t.bulan, t.tahun);
    tampilkanDetail(data[n]);

    printf("\nMasukan data baru:\n");
    inputPolaMakan(&data[n]);

    simpanData(nama, data, jumlah);
    printf("\nData berhasil diubah:\n");
    tampilkanDetail(data[n]);
}

// function 3
void tampilPerMinggu(char nama[], polaMakan data[], int jumlah)
{
    if (jumlah == 0)
    {
        printf("Belum ada data.\n");
        return;
    }

    int awal = cariTanggalPertama(data[0].tgl), akhir = awal;
    for (int i = 1; i < jumlah; i++)
    {
        int n = cariTanggalPertama(data[i].tgl);
        if (n < awal)
            awal = n;
        if (n > akhir)
            akhir = n;
    }

    for (int m = 0; m <= (akhir - awal) / 7; m++)
    {
        ringkasan r = {0};
        for (int i = 0; i < jumlah; i++)
        {
            if ((cariTanggalPertama(data[i].tgl) - awal) / 7 == m)
            {
                r.hari++;
                r.karbohidrat += data[i].karbohidrat;
                r.protein += data[i].protein;
                r.serat += data[i].serat;
                r.vitamin += data[i].vitamin;
            }
        }
        if (r.hari == 0)
            continue;

        printf("\n=== Minggu ke-%d ===\n", m + 1);
        if (r.hari < 7)
        {
            printf("Data minggu ke-%d belum lengkap (%d/7 hari terisi)\n", m + 1, r.hari);
        }
        else
        {
            // bagian dari hasil
            printf("Total hari makan -> Karbo: %d, Protein: %d, Serat: %d, Vitamin: %d\n",
                   r.karbohidrat, r.protein, r.serat, r.vitamin);

            bool sehat = r.karbohidrat >= 4 && r.protein >= 4 &&
                         r.serat >= 4 && r.vitamin >= 4;
            printf(sehat ? "%s sudah makan sehat\n" : "%s belum makan sehat\n", nama);
        }
    }
}

// function 4
void detailPerMinggu(char nama[], polaMakan data[], int jumlah)
{
    tanggal awal = {0, 0, 0};
    printf("Masukan tanggal pada hari pertama (DD/MM/YYYY): ");
    scanf("%d/%d/%d", &awal.hari, &awal.bulan, &awal.tahun);

    ringkasan r = {0};
    printf("\n");
    for (int i = 0; i < 7; i++)
    {
        tanggal t = sisaHari(awal, i);
        int n = cariTanggal(data, jumlah, t);

        printf("%02d/%02d/%d : ", t.hari, t.bulan, t.tahun);
        if (n == -1)
        {
            printf("(kosong)\n");
            continue;
        }
        tampilkanDetail(data[n]);

        r.hari++;
        r.karbohidrat += data[n].karbohidrat;
        r.protein += data[n].protein;
        r.serat += data[n].serat;
        r.vitamin += data[n].vitamin;
    }

    printf("\n(%d/7 hari terisi)\n", r.hari);
    printf("Total hari makan -> Karbo: %d, Protein: %d, Serat: %d, Vitamin: %d\n",
           r.karbohidrat, r.protein, r.serat, r.vitamin);

    bool sehat = r.karbohidrat >= 4 && r.protein >= 4 &&
                 r.serat >= 4 && r.vitamin >= 4;
    printf(sehat ? "%s sudah makan sehat\n" : "%s belum makan sehat\n", nama);
}





int main()
{
    char nama[50];
    polaMakan data[100];
    int pilihan = 0;

    int jumlahData = muatData(nama, data);

    do
    {
        printf("\nHalo %s! Apa yang kamu butuhkan?\n", nama);
        printf("1. Input data monitoring\n");
        printf("2. Edit data monitoring\n");
        printf("3. Tampilkan data per minggu\n");
        printf("4. Detail data per minggu\n");
        printf("5. Keluar\n");
        printf("Pilihan (1-5): ");
        scanf("%d", &pilihan);

        switch (pilihan)
        {
        case 1:
            inputData(nama, data, &jumlahData);
            break;
        case 2:
            editData(nama, data, jumlahData);
            break;
        case 3:
            tampilPerMinggu(nama, data, jumlahData);
            break;
        case 4:
            detailPerMinggu(nama, data, jumlahData);
            break;
        case 5:
            printf("Dadah BOSH, %s!\n", nama);
            break;
        default:
            printf("input tidak valid atuh.\n");
        }
    } while (pilihan != 5);

    return 0;
}