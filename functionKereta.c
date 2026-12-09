ssssssss
#include <stdio.h>
#include "kereta.h"

// Menambahkan penumpang baru
void tambahPenumpang(Penumpang *p, int *jumlah) {
    if (*jumlah >= MAX_PENUMPANG) {
        printf("Data penumpang sudah penuh!\n");
        return;
    }

    int idBaru;
    printf("Masukkan ID Penumpang : ");
    scanf("%d", &idBaru);

    // Cek agar ID tidak duplikat
    if (cariPenumpang(p, *jumlah, idBaru) != -1) {
        printf("ID Penumpang %d sudah terdaftar!\n", idBaru);
        return;
    }

    p[*jumlah].idPenumpang = idBaru;

    printf("Masukkan Nama         : ");
    scanf(" %49[^\n]", p[*jumlah].nama);

    printf("Masukkan No Identitas : ");
    scanf(" %29[^\n]", p[*jumlah].noIdentitas);

    printf("Masukkan No HP        : ");
    scanf(" %19[^\n]", p[*jumlah].noHP);

    (*jumlah)++;
    printf("Penumpang berhasil ditambahkan!\n");
}

// Menampilkan seluruh data penumpang
void tampilkanPenumpang(Penumpang p[], int jumlah) {
    if (jumlah == 0) {
        printf("Data penumpang masih kosong.\n");
        return;
    }

    printf("\n=== DATA PENUMPANG ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. ID: %d | Nama: %s | No. Identitas: %s | No. HP: %s\n",
               i + 1,
               p[i].idPenumpang,
               p[i].nama,
               p[i].noIdentitas,
               p[i].noHP);
    }
}

// Mencari penumpang berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    for (int i = 0; i < jumlah; i++) {
        if (p[i].idPenumpang == idPenumpang) {
            return i;
        }
    }
    return -1;
}

// Mengubah data penumpang
void ubahPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    int idx = cariPenumpang(p, jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    printf("Data ditemukan: %s\n", p[idx].nama);
    printf("Masukkan Nama Baru         : ");
    scanf(" %49[^\n]", p[idx].nama);

    printf("Masukkan No Identitas Baru : ");
    scanf(" %29[^\n]", p[idx].noIdentitas);

    printf("Masukkan No HP Baru        : ");
    scanf(" %19[^\n]", p[idx].noHP);

    printf("Data penumpang berhasil diubah!\n");
}

// Menghapus data penumpang
void hapusPenumpang(Penumpang p[], int *jumlah, int idPenumpang) {
    int idx = cariPenumpang(p, *jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    // Geser elemen setelah idx ke kiri
    for (int i = idx; i < *jumlah - 1; i++) {
        p[i] = p[i + 1];
    }

    (*jumlah)--;
    printf("Penumpang dengan ID %d berhasil dihapus!\n", idPenumpang);
}

// Menyimpan data penumpang ke file
void simpanPenumpang(Penumpang p[], int jumlah) {
    FILE *file = fopen("penumpang.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%s|%s|%s\n",
                p[i].idPenumpang,
                p[i].nama,
                p[i].noIdentitas,
                p[i].noHP);
    }

    fclose(file);
    printf("Data penumpang berhasil disimpan ke penumpang.txt.\n");
}

// Membaca data penumpang dari file
void bacaPenumpang(Penumpang p[], int *jumlah) {
    FILE *file = fopen("penumpang.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }

    *jumlah = 0;
    while (*jumlah < MAX_PENUMPANG &&
           fscanf(file, "%d|%49[^|]|%29[^|]|%19[^\n]\n",
                  &p[*jumlah].idPenumpang,
                  p[*jumlah].nama,
                  p[*jumlah].noIdentitas,
                  p[*jumlah].noHP) == 4) {
        (*jumlah)++;
    }

    fclose(file);
}

// pemesanan tiket
// Membuat ID transaksi otomatis
int generateIDTransaksi(Transaksi t[], int jumlah) {
    if (jumlah == 0) {
        return 1;
    }

    int maxID = t[0].idTransaksi;
    for (int i = 1; i < jumlah; i++) {
        if (t[i].idTransaksi > maxID) {
            maxID = t[i].idTransaksi;
        }
    }

    return maxID + 1;
}

// Memilih nomor kursi
void pilihKursi(Transaksi *t) {
    printf("Masukkan Nomor Kursi (contoh: A1) : ");
    scanf(" %19[^\n]", t->nomorKursi);
    printf("Nomor kursi %s berhasil dipilih.\n", t->nomorKursi);
}

// Membuat transaksi pemesanan baru
void tambahTransaksi(
    Transaksi *t,
    int *jumlah,
    int idPenumpang,
    int idKereta,
    int jumlahTiket
) {
    if (*jumlah >= MAX_TRANSAKSI) {
        printf("Data transaksi sudah penuh!\n");
        return;
    }

    if (jumlahTiket <= 0) {
        printf("Jumlah tiket harus lebih dari 0!\n");
        return;
    }

    int idBaru = generateIDTransaksi(t, *jumlah);

    t[*jumlah].idTransaksi = idBaru;
    t[*jumlah].idPenumpang = idPenumpang;
    t[*jumlah].idKereta = idKereta;
    t[*jumlah].jumlahTiket = jumlahTiket;

    pilihKursi(&t[*jumlah]);

    printf("Masukkan Tanggal Pemesanan (DD-MM-YYYY) : ");
    scanf(" %19[^\n]", t[*jumlah].tanggal);

    t[*jumlah].totalHarga = 0.0f;
    t[*jumlah].jumlahBayar = 0.0f;
    t[*jumlah].kembalian = 0.0f;
    t[*jumlah].status = belumDibayar;

    (*jumlah)++;
    printf("Pemesanan tiket berhasil dibuat! ID Transaksi: %d\n", idBaru);
}

// Menampilkan seluruh transaksi
void tampilkanTransaksi(Transaksi t[], int jumlah) {
    if (jumlah == 0) {
        printf("Data transaksi masih kosong.\n");
        return;
    }

    printf("\n=== DATA TRANSAKSI PEMESANAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        const char *statusText;
        if (t[i].status == belumDibayar) {
            statusText = "Belum Dibayar";
        } else if (t[i].status == sudahDibayar) {
            statusText = "Sudah Dibayar";
        } else {
            statusText = "Dibatalkan";
        }

        printf("%d. ID: %d | ID Penumpang: %d | ID Kereta: %d | Tiket: %d | Kursi: %s | Tanggal: %s | Total: %.2f | Status: %s\n",
               i + 1,
               t[i].idTransaksi,
               t[i].idPenumpang,
               t[i].idKereta,
               t[i].jumlahTiket,
               t[i].nomorKursi,
               t[i].tanggal,
               t[i].totalHarga,
               statusText);
    }
}

// Mencari transaksi berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariTransaksi(Transaksi t[], int jumlah, int idTransaksi) {
    for (int i = 0; i < jumlah; i++) {
        if (t[i].idTransaksi == idTransaksi) {
            return i;
        }
    }
    return -1;
}

// Menampilkan detail pemesanan
void detailTransaksi(Transaksi t[], int jumlah, int idTransaksi) {
    int idx = cariTransaksi(t, jumlah, idTransaksi);
    if (idx == -1) {
        printf("Transaksi dengan ID %d tidak ditemukan.\n", idTransaksi);
        return;
    }

    const char *statusText;
    if (t[idx].status == belumDibayar) {
        statusText = "Belum Dibayar";
    } else if (t[idx].status == sudahDibayar) {
        statusText = "Sudah Dibayar";
    } else {
        statusText = "Dibatalkan";
    }

    printf("\n=== DETAIL TRANSAKSI ===\n");
    printf("ID Transaksi      : %d\n", t[idx].idTransaksi);
    printf("ID Penumpang      : %d\n", t[idx].idPenumpang);
    printf("ID Kereta         : %d\n", t[idx].idKereta);
    printf("Jumlah Tiket      : %d\n", t[idx].jumlahTiket);
    printf("Nomor Kursi       : %s\n", t[idx].nomorKursi);
    printf("Tanggal Pemesanan : %s\n", t[idx].tanggal);
    printf("Total Harga       : Rp %.2f\n", t[idx].totalHarga);
    printf("Jumlah Bayar      : Rp %.2f\n", t[idx].jumlahBayar);
    printf("Kembalian         : Rp %.2f\n", t[idx].kembalian);
    printf("Status Pembayaran : %s\n", statusText);
}

// Menyimpan transaksi ke file
void simpanTransaksi(Transaksi t[], int jumlah) {
    FILE *file = fopen("transaksi.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data transaksi.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%d|%d|%d|%s|%.2f|%.2f|%.2f|%s|%d\n",
                t[i].idTransaksi,
                t[i].idPenumpang,
                t[i].idKereta,
                t[i].jumlahTiket,
                t[i].nomorKursi,
                t[i].totalHarga,
                t[i].jumlahBayar,
                t[i].kembalian,
                t[i].tanggal,
                (int)t[i].status);
    }

    fclose(file);
    printf("Data transaksi berhasil disimpan ke transaksi.txt.\n");
}

// Membaca transaksi dari file
void bacaTransaksi(Transaksi t[], int *jumlah) {
    FILE *file = fopen("transaksi.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }

    int statusTemp;
    *jumlah = 0;
    while (*jumlah < MAX_TRANSAKSI &&
           fscanf(file, "%d|%d|%d|%d|%19[^|]|%f|%f|%f|%19[^|]|%d\n",
                  &t[*jumlah].idTransaksi,
                  &t[*jumlah].idPenumpang,
                  &t[*jumlah].idKereta,
                  &t[*jumlah].jumlahTiket,
                  t[*jumlah].nomorKursi,
                  &t[*jumlah].totalHarga,
                  &t[*jumlah].jumlahBayar,
                  &t[*jumlah].kembalian,
                  t[*jumlah].tanggal,
                  &statusTemp) == 10) {
        t[*jumlah].status = (StatusPembayaran)statusTemp;
        (*jumlah)++;
    }

    fclose(file);
}

//status dan pencarian tiket
// Mencari transaksi berdasarkan ID
// Hasil: posisi (index) di array, atau -1 kalau tidak ketemu
int searchingTransaksi(Transaksi t[], int jumlah, int idTransaksi)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].idTransaksi == idTransaksi)
        {
            return i;
        }
    }
    return -1;
}
 
// Mengubah status transaksi
// statusBaru: 0 = belum dibayar, 1 = sudah dibayar, 2 = dibatalkan
void ubahStatus(Transaksi t[], int jumlah, int idTransaksi, int statusBaru)
{
    if (statusBaru < 0 || statusBaru > 2)
    {
        printf("Status baru tidak valid!\n");
        return;
    }
 
    int idx = searchingTransaksi(t, jumlah, idTransaksi);
    if (idx == -1)
    {
        printf("Transaksi dengan ID %d tidak ditemukan.\n", idTransaksi);
        return;
    }
 
    t[idx].status = (StatusPembayaran)statusBaru;
    printf("Status transaksi ID %d berhasil diubah.\n", idTransaksi);
}
 
// Menampilkan transaksi yang statusnya sama dengan "status"
void tampilkanBerdasarkanStatus(Transaksi t[], int jumlah, int status)
{
    int ditemukan = 0;
 
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].status == status)
        {
            printf("ID: %d | Penumpang: %d | Kereta: %d | Tiket: %d | Total: %.2f\n",
                   t[i].idTransaksi,
                   t[i].idPenumpang,
                   t[i].idKereta,
                   t[i].jumlahTiket,
                   t[i].totalHarga);
            ditemukan++;
        }
    }
 
    if (ditemukan == 0)
    {
        printf("Tidak ada transaksi dengan status tersebut.\n");
    }
}
 
// Mengurutkan transaksi berdasarkan ID dari kecil ke besar (bubble sort)
void sortingTransaksi(Transaksi t[], int jumlah)
{
    Transaksi temp;
 
    for (int i = 0; i < jumlah - 1; i++)
    {
        for (int j = 0; j < jumlah - i - 1; j++)
        {
            if (t[j].idTransaksi > t[j + 1].idTransaksi)
            {
                temp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = temp;
            }
        }
    }
}
 
// Menampilkan tiket yang belum dibayar
void tampilkanTiketBelumDibayar(Transaksi t[], int jumlah)
{
    tampilkanBerdasarkanStatus(t, jumlah, belumDibayar);
}
// Menghitung total harga tiket
float hitungTotal(float hargaTiket, int jumlahTiket) {
    return hargaTiket * jumlahTiket;
}

// Menghitung uang kembalian
float hitungKembalian(float totalHarga, float jumlahBayar) {
    return jumlahBayar - totalHarga;
}

// Memproses pembayaran tiket
void prosesPembayaran(Transaksi *t, float jumlahBayar) {

    while (jumlahBayar < t->totalHarga) {

        printf("\nPembayaran tidak mencukupi!\n");
        printf("Total harga tiket : Rp%.0f\n", t->totalHarga);
        printf("Masukkan ulang pembayaran: Rp");

        if (scanf("%f", &jumlahBayar) != 1) {
            printf("Input harus berupa angka!\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            jumlahBayar = 0;
        }
    }

    // Menyimpan pembayaran
    t->jumlahBayar = jumlahBayar;

    // Menghitung kembalian
    t->kembalian = hitungKembalian(
        t->totalHarga,
        t->jumlahBayar
    );

    // Mengubah status pembayaran
    t->status = sudahDibayar;

    printf("\nPembayaran berhasil!\n");
}

// Menampilkan struk pembayaran
void tampilkanStruk(Transaksi t, Penumpang p, JadwalKereta k) {

    printf("\n====================================\n");
    printf("          STRUK PEMBAYARAN          \n");
    printf("====================================\n");

    printf("ID Transaksi   : %d\n", t.idTransaksi);
    printf("Nama Penumpang : %s\n", p.nama);
    printf("Nama Kereta    : %s\n", k.namaKereta);
    printf("Tujuan         : %s\n", k.tujuan);
    printf("Jumlah Tiket   : %d\n", t.jumlahTiket);
    printf("Nomor Kursi    : %s\n", t.nomorKursi);

    printf("------------------------------------\n");

    printf("Total Harga    : Rp%.0f\n", t.totalHarga);
    printf("Jumlah Bayar   : Rp%.0f\n", t.jumlahBayar);
    printf("Kembalian      : Rp%.0f\n", t.kembalian);

    printf("------------------------------------\n");

    if (t.status == sudahDibayar) {
        printf("Status         : LUNAS\n");
    } else {
        printf("Status         : BELUM DIBAYAR\n");
    }

    printf("====================================\n");
}


// Fungsi pembanding dua teks
int bandingString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0; // tidak sama
        }
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0') {
        return 1; // sama persis
    }
    return 0;
}

// Menampilkan semua riwayat transaksi
void tampilkanRiwayat(Transaksi t[], int jumlah) {
    if (jumlah == 0) {
        printf("\n========================================\n");
        printf("           RIWAYAT TRANSAKSI            \n");
        printf("========================================\n");
        printf("        Belum ada riwayat transaksi     \n");
        printf("========================================\n");
        return;
    }

    printf("\n========================================\n");
    printf("           RIWAYAT TRANSAKSI            \n");
    printf("========================================\n");
    printf("%-5s | %-12s | %-15s | %-13s | %-10s\n",
           "ID", "Tanggal", "Total Bayar", "Status", "ID Psg");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        const char *statusText;
        switch (t[i].status) {
            case belumDibayar:  statusText = "Belum Dibayar"; break;
            case sudahDibayar:  statusText = "Sudah Dibayar"; break;
            case dibatalkan:    statusText = "Dibatalkan"; break;
            default:            statusText = "Tidak Diketahui"; break;
        }
        printf("%-5d | %-12s | Rp%12.2f | %-13s | %-10d\n",
               t[i].idTransaksi,
               t[i].tanggal,
               t[i].totalHarga,
               statusText,
               t[i].idPenumpang);
    }
    printf("========================================\n");
    printf("Jumlah total: %d transaksi\n", jumlah);
    printf("========================================\n");
}

// Menghitung total pendapatan (hanya yang sudah dibayar)
float hitungPendapatan(Transaksi t[], int jumlah) {
    float total = 0.0f;
    for (int i = 0; i < jumlah; i++) {
        if (t[i].status == sudahDibayar) {
            total += t[i].totalHarga;
        }
    }
    return total;
}

// Mengembalikan jumlah seluruh transaksi
int hitungJumlahTransaksi(Transaksi t[], int jumlah) {
    return jumlah;
}

// Menghitung jumlah transaksi dengan status tertentu
int hitungTransaksiStatus(Transaksi t[], int jumlah, int status) {
    int hitung = 0;
    for (int i = 0; i < jumlah; i++) {
        if (t[i].status == status) {
            hitung++;
        }
    }
    return hitung;
}

// Menampilkan laporan ringkas pendapatan
void tampilkanLaporan(Transaksi t[], int jumlah) {
    int totalSemua = hitungJumlahTransaksi(t, jumlah);
    int belum = hitungTransaksiStatus(t, jumlah, belumDibayar);
    int sudah = hitungTransaksiStatus(t, jumlah, sudahDibayar);
    int batal = hitungTransaksiStatus(t, jumlah, dibatalkan);
    float pendapatan = hitungPendapatan(t, jumlah);

    printf("\n==================================================\n");
    printf("             LAPORAN PENDAPATAN                   \n");
    printf("==================================================\n");
    printf("Jumlah Seluruh Transaksi   : %d\n", totalSemua);
    printf("  • Belum Dibayar          : %d\n", belum);
    printf("  • Sudah Dibayar          : %d\n", sudah);
    printf("  • Dibatalkan             : %d\n", batal);
    printf("--------------------------------------------------\n");
    printf("TOTAL PENDAPATAN BERSIH    : Rp %.2f\n", pendapatan);
    printf("==================================================\n");
}

// Menampilkan transaksi pada tanggal tertentu
void laporanBerdasarkanTanggal(Transaksi t[], int jumlah, char tanggal[]) {
    printf("\n==================================================\n");
    printf("       LAPORAN TRANSAKSI TANGGAL: %-15s \n", tanggal);
    printf("==================================================\n");
    printf("%-5s | %-10s | %-15s | %-13s\n",
           "ID", "ID Kereta", "Total", "Status");
    printf("-----------------------------------------\n");

    int ditemukan = 0;
    float totalHari = 0.0f;

    for (int i = 0; i < jumlah; i++) {
        if (bandingString(t[i].tanggal, tanggal) == 1) {
            ditemukan++;
            const char *statusText;
            switch (t[i].status) {
                case belumDibayar:
                    statusText = "Belum Dibayar";
                    break;
                case sudahDibayar:
                    statusText = "Sudah Dibayar";
                    totalHari += t[i].totalHarga;
                    break;
                case dibatalkan:
                    statusText = "Dibatalkan";
                    break;
                default:
                    statusText = "Tidak Diketahui";
                    break;
            }
            printf("%-5d | ID K: %-6d | Rp%12.2f | %-13s\n",
                   t[i].idTransaksi,
                   t[i].idKereta,
                   t[i].totalHarga,
                   statusText);
        }
    }

    printf("-----------------------------------------\n");
    if (ditemukan == 0) {
        printf("     Tidak ada transaksi pada tanggal ini      \n");
    } else {
        printf("Jumlah Transaksi : %d\n", ditemukan);
        printf("Total Pendapatan : Rp %.2f\n", totalHari);
    }
    printf("==================================================\n");
}
