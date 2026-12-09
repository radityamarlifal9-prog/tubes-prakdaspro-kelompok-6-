#include <stdio.h>
#include "kereta.h"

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