#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "data.h"

void tampilData(struct DataKata data[], int jumlah_data) {
    printf("Kata\t\tFrekuensi\n");
    printf("-------------------------\n");
    for (int i = 0; i < jumlah_data; i++) {
        if (data[i].frekuensi > 0) {
            printf("%-20s %d\n", data[i].kata, data[i].frekuensi);
        }
    }
}
void prosesFile(struct DataKata data[], int *jumlah_data, char nama_file[]) {
    FILE *file_txt = fopen(nama_file, "r");
    if (file_txt == NULL) {
        printf("Error: Tidak dapat membuka file teks '%s'.\n", nama_file);
        return;
    }

    char buffer[10000];
    while (fgets(buffer, sizeof(buffer), file_txt) != NULL) {
        char *body_start = strstr(buffer, "<body>");
        if (body_start != NULL) {
            body_start += strlen("<body>");
            char *body_end = strstr(body_start, "</body>");
            if (body_end != NULL) {
                *body_end = '\0';
                char hasil[10000];
                int j = 0;

                for (int i = 0; body_start[i] != '\0'; i++) {
                    body_start[i] = tolower((unsigned char)body_start[i]);
                    if (!isdigit((unsigned char)body_start[i]) &&
                        !ispunct((unsigned char)body_start[i])) {
                        hasil[j] = body_start[i];
                        j++;
                    }
                }
                hasil[j] = '\0';
                char *kata = strtok(hasil, " \t\n\r");

                while (kata != NULL) {
                    if (strlen(kata) >= 4) {
                        int ditemukan = 0;
                        for (int i = 0; i < *jumlah_data; i++) {
                            if (strcmp(data[i].kata, kata) == 0) {
                                data[i].frekuensi++;
                                ditemukan = 1;
                                break;
                            }
                        }
                        if (!ditemukan && *jumlah_data < 50000) {
                            strcpy(data[*jumlah_data].kata, kata);
                            data[*jumlah_data].frekuensi = 1;
                            (*jumlah_data)++;
                        }
                    }
                    kata = strtok(NULL, " \t\n\r");
                }
            }
        }
    }
    fclose(file_txt);
}
void urutkanData(struct DataKata data[], int jumlah_data) {
    for (int i = 0; i < jumlah_data - 1; i++) {
        for (int j = 0; j < jumlah_data - 1 - i; j++) {
            if (data[j].kata[0] > data[j + 1].kata[0] ||
                (data[j].kata[0] == data[j + 1].kata[0] &&
                 data[j].frekuensi < data[j + 1].frekuensi) ||
                (data[j].kata[0] == data[j + 1].kata[0] &&
                 data[j].frekuensi == data[j + 1].frekuensi &&
                 strlen(data[j].kata) < strlen(data[j + 1].kata)) ||
                (data[j].kata[0] == data[j + 1].kata[0] &&
                 data[j].frekuensi == data[j + 1].frekuensi &&
                 strlen(data[j].kata) == strlen(data[j + 1].kata) &&
                 strcmp(data[j].kata, data[j + 1].kata) > 0)) {
                struct DataKata temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}
void simpanBiner(struct DataKata data[], int jumlah_data) {
    FILE *file_bin = fopen("data.bin", "wb");
    if (file_bin == NULL) {
        printf("Gagal membuat file biner.\n");
        return;
    }
    /* header: jumlah kata unik yang diawali huruf a-z */
    int total_kata = 0;
    for (int i = 0; i < jumlah_data; i++) {
        if (data[i].kata[0] >= 'a' && data[i].kata[0] <= 'z') {
            total_kata++;
        }
    }
    fwrite(&total_kata, sizeof(int), 1, file_bin);
    for (char huruf = 'a'; huruf <= 'z'; huruf++) {
        int jumlah_huruf = 0;
        for (int i = 0; i < jumlah_data; i++) {
            if (data[i].kata[0] == huruf) {
                jumlah_huruf++;
            }
        }
        fwrite(&huruf, sizeof(char), 1, file_bin);
        fwrite(&jumlah_huruf, sizeof(int), 1, file_bin);
        for (int i = 0; i < jumlah_data; i++) {
            if (data[i].kata[0] == huruf) {
                int panjang = strlen(data[i].kata);
                fwrite(&panjang, sizeof(int), 1, file_bin);
                fwrite(data[i].kata, sizeof(char), panjang, file_bin);
                fwrite(&data[i].frekuensi, sizeof(int), 1, file_bin);
            }
        }
    }
    fclose(file_bin);
}
void cariKata(void) {
    char kata_cari[10000];
    printf("Masukkan kata yang ingin dicari: ");
    scanf("%99s", kata_cari);
    for (int i = 0; kata_cari[i] != '\0'; i++) {
        kata_cari[i] = tolower((unsigned char)kata_cari[i]);
    }
    FILE *file_bin = fopen("data.bin", "rb");
    if (file_bin == NULL) {
        printf("File biner belum tersedia. Simpan data terlebih dahulu.\n");
        return;
    }
    int total_kata;
    fread(&total_kata, sizeof(int), 1, file_bin);
    int ditemukan = 0;
    char huruf_cari = 0;
    int frekuensi_cari = 0;
    int peringkat = 0;

    for (int h = 0; h < 26; h++) {
        char huruf;
        int jumlah_huruf;

        fread(&huruf, sizeof(char), 1, file_bin);
        fread(&jumlah_huruf, sizeof(int), 1, file_bin);

        for (int i = 0; i < jumlah_huruf; i++) {
            int panjang;
            fread(&panjang, sizeof(int), 1, file_bin);
            char kata[100];
            fread(kata, sizeof(char), panjang, file_bin);
            kata[panjang] = '\0';
            int frekuensi;
            fread(&frekuensi, sizeof(int), 1, file_bin);

            if (strcmp(kata, kata_cari) == 0) {
                ditemukan = 1;
                huruf_cari = huruf;
                frekuensi_cari = frekuensi;
                peringkat = i + 1;
            }   
        }
    }
    if (ditemukan) {
        printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n",
               kata_cari, huruf_cari, frekuensi_cari, peringkat);
    } else {
        printf("Kata '%s' tidak ditemukan.\n", kata_cari);
    }
    fclose(file_bin);
}
void tampilBiner(void) {
    FILE *file_bin = fopen("data.bin", "rb");
    if (file_bin == NULL) {
        printf("File biner belum tersedia. Simpan data terlebih dahulu.\n");
        return;
    }
    int total_kata;
    fread(&total_kata, sizeof(int), 1, file_bin);
    int n;
    printf("Masukkan jumlah maksimal kata per huruf (1-20): ");
    scanf("%d", &n);
    while (n < 1 || n > 20) {
        printf("Input tidak valid. Masukkan angka 1-20: ");
        scanf("%d", &n);
    }
    for (int h = 0; h < 26; h++) {
        char huruf;
        int jumlah_huruf;

        fread(&huruf, sizeof(char), 1, file_bin);
        fread(&jumlah_huruf, sizeof(int), 1, file_bin);
        printf("\n%c\n{", huruf);

        if (jumlah_huruf == 0) {
            printf("}\n");
        } else {
            for (int i = 0; i < jumlah_huruf; i++) {
                int panjang;
                fread(&panjang, sizeof(int), 1, file_bin);
                char kata[10000];
                fread(kata, sizeof(char), panjang, file_bin);
                kata[panjang] = '\0';
                int frekuensi;
                fread(&frekuensi, sizeof(int), 1, file_bin);
                if (i < n) {
                    if(i > 0){
                        printf(", ");
                    }
                    printf("%s (%d)", kata, frekuensi);
                }
            }
            printf("}\n");
        }
    }
    printf("\nTotal kata unik: %d\n", total_kata);
    fclose(file_bin);
}