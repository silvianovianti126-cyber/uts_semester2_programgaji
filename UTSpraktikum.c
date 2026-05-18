#include <stdio.h>
#include <string.h>

#define MAX 10

typedef struct {
    char nama[30];
    char gol;    
    char status[7]; 
    int  gajiPokok;
    int  tunjangan;
    int  potongan;
    int  gajiBersih;
} TKaryawan;

TKaryawan data[MAX];
int n = 0;

int hitungGajiPokok(char gol) {
    if (gol == 'A') return 200000;
    if (gol == 'B') return 350000;
    return 0;
}

int hitungTunjangan(char gol, char status[]) {
    if (gol == 'A' && strcmp(status, "Nikah") == 0) return 50000;
    if (gol == 'A' && strcmp(status, "Belum") == 0) return 25000;
    if (gol == 'B' && strcmp(status, "Nikah") == 0) return 75000;
    if (gol == 'B' && strcmp(status, "Belum") == 0) return 60000;
    return 0;
}

int hitungPotongan(int gajiPokok, int tunjangan) {
    if (gajiPokok <= 300000)
        return (gajiPokok + tunjangan) * 5 / 100;
    else
        return (gajiPokok + tunjangan) * 10 / 100;
}

int hitungGajiBersih(int gajiPokok, int tunjangan, int potongan) {
    return gajiPokok + tunjangan - potongan;
}

void inputData() {
    if (n >= MAX) {
        printf("Data penuh!\n");
        return;
    }
    TKaryawan *k = &data[n];

    printf("\n-- Input Karyawan ke-%d --\n", n + 1);
    printf("Nama Karyawan        : "); scanf(" %[^\n]", k->nama);

    do {
        printf("Golongan (A\\B)       : "); scanf(" %c", &k->gol);
        if (k->gol != 'A' && k->gol != 'B')
            printf("Golongan harus A atau B!\n");
    } while (k->gol != 'A' && k->gol != 'B');

    int valid = 0;
    do {
        printf("Status (Nikah\\Belum) : "); scanf(" %[^\n]", k->status);
        if (strcmp(k->status, "Nikah") == 0 || strcmp(k->status, "Belum") == 0)
            valid = 1;
        else
            printf("Status harus Nikah atau Belum!\n");
    } while (!valid);

    k->gajiPokok  = hitungGajiPokok(k->gol);
    k->tunjangan  = hitungTunjangan(k->gol, k->status);
    k->potongan   = hitungPotongan(k->gajiPokok, k->tunjangan);
    k->gajiBersih = hitungGajiBersih(k->gajiPokok, k->tunjangan, k->potongan);

    n++;
    printf("Data berhasil disimpan!\n");
}

void tampilSemua() {
    if (n == 0) { printf("Belum ada data.\n"); return; }

    int i;
    for (i = 0; i < n; i++) {
        TKaryawan *k = &data[i];
        printf("\nNama Karyawan        : %s\n",   k->nama);
        printf("Golongan (A\\B)       : %c\n",    k->gol);
        printf("Status (Nikah\\Belum) : %s\n",    k->status);
        printf("Gaji Pokok           : Rp. %d\n", k->gajiPokok);
        printf("Tunjangan            : Rp. %d\n", k->tunjangan);
        printf("Potongan Iuran       : Rp. %d\n", k->potongan);
        printf("Gaji Bersih          : Rp. %d\n", k->gajiBersih);
        printf("-------------------------------------\n");
    }
}

int main() {
    int pilihan;

    printf("=============================================\n");
    printf("   PROGRAM PENGGAJIAN KARYAWAN - Sem 2\n");
    printf("=============================================\n");

    do {
        printf("\n===== MENU =====\n");
        printf("1. Input Data Karyawan\n");
        printf("2. Tampilkan Semua Data\n");
        printf("0. Keluar\n");
        printf("Pilihan : ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1: inputData();   break;
            case 2: tampilSemua(); break;
            case 0: printf("Program selesai.\n"); break;
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilihan != 0);

    return 0;
}
