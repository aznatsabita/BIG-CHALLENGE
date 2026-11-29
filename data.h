#ifndef DATA_H
#define DATA_H

struct DataKata {
    char kata[100];
    int frekuensi;
};
void tampilData(struct DataKata data[], int jumlah_data);
void prosesFile(struct DataKata data[], int *jumlah_data, char nama_file[]);
void urutkanData(struct DataKata data[], int jumlah_data);
void simpanBiner(struct DataKata data[], int jumlah_data);
void cariKata(void);
void tampilBiner(void);
#endif