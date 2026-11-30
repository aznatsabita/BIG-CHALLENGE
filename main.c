#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

int main() {
    /* static: array ~5 MB terlalu besar untuk stack (bisa crash di Windows) */
    static struct DataKata data[50000];
    int jumlah_data = 0;
    int pilihan;
    char nama_file[100];

    printf("Masukkan nama file (txt): ");
    scanf("%99s", nama_file);
    prosesFile(data, &jumlah_data, nama_file);
    urutkanData(data, jumlah_data);
    
   do{
    printf("\n===== MENU UTAMA =====\n");
    printf("1. Simpan data ke file biner\n");
    printf("2. Tampilkan kata per huruf\n");
    printf("3. Cari kata\n");
    printf("4. Keluar\n");
    printf("Pilih menu: ");
    scanf("%d", &pilihan);

    switch (pilihan) {
        case 1:
            printf("Menyimpan data ke file biner...\n");
            simpanBiner(data, jumlah_data);
            break;
        case 2:
            simpanBiner(data, jumlah_data);
            tampilBiner();
            break;
        case 3:
            simpanBiner(data, jumlah_data);
            cariKata();
            break;
        case 4:
            printf("Keluar dari program.\n");
            break;
        default:
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
    }
   }while (pilihan != 4);

    return 0;
}