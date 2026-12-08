#include <stdio.h>
#include <string.h>
#include <time.h>

#include "globals.h"
#include "utils.h"
#include "user.h"
#include "tugas.h"

void tambahTugas() {

    if (jumlahTugas >= MAX_TUGAS) {
        printf("\nKapasitas tugas penuh!\n");
        return;
    }

    char noIdentitas[20];

    int indexMember;

    printf("\n===== TAMBAH TUGAS =====\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "No Identitas Member : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    indexMember = cariMember(noIdentitas);

    if (indexMember == -1) {
        printf("\nMember tidak ditemukan!\n");
        return;
    }

    sprintf(
        tugas[jumlahTugas].kodeTugas,
        "TGS%03d",
        jumlahTugas + 1
    );

    strcpy(
        tugas[jumlahTugas].noIdentitasMember,
        noIdentitas
    );

    if (!inputStringWajib(
        "Masukkan nama tugas: ",
        tugas[jumlahTugas].namaTugas,
        sizeof(tugas[jumlahTugas].namaTugas)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Deskripsi  : ",
        tugas[jumlahTugas].deskripsi,
        sizeof(tugas[jumlahTugas].deskripsi)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Format     : ",
        tugas[jumlahTugas].formatTugas,
        sizeof(tugas[jumlahTugas].formatTugas)
    )) {
        return;
    }

    // Mengambil waktu pembuatan otomatis
    time(&tugas[jumlahTugas].tanggalDibuat);

    // Input deadline
    time_t deadline = inputDeadline();

    if (deadline == 0) {
        return;
    }

    tugas[jumlahTugas].tenggatTugas = deadline;

    // Membuat record pengumpulan
    strcpy(
        pengumpulan[jumlahPengumpulan].kodeTugas,
        tugas[jumlahTugas].kodeTugas
    );

    strcpy(
        pengumpulan[jumlahPengumpulan].noIdentitasMember,
        noIdentitas
    );

    strcpy(pengumpulan[jumlahPengumpulan].hasilPengumpulan, "");

    pengumpulan[jumlahPengumpulan].status = BELUM_DIKUMPULKAN;
    pengumpulan[jumlahPengumpulan].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    printf("\nTugas berhasil dibuat!\n");

    printf("Kode Tugas : %s\n",
        tugas[jumlahTugas - 1].kodeTugas
    );

    printf("Member     : %s\n", noIdentitas);

}

void tampilkanDetailTugas(int index) {
    printf("\n------------------------------\n");

    printf("Kode Tugas : %s\n", tugas[index].kodeTugas);
    printf("Nama Tugas : %s\n", tugas[index].namaTugas);
    printf("Deskripsi  : %s\n", tugas[index].deskripsi);
    printf("Member     : %s\n", tugas[index].noIdentitasMember);

    printf("Dibuat     : %s",
        ctime(&tugas[index].tanggalDibuat));

    printf("Deadline   : %s",
        ctime(&tugas[index].tenggatTugas));

    printf("Format     : %s\n", tugas[index].formatTugas);

    printf("Status     : %s\n", teksStatus(pengumpulan[index].status));

    if (pengumpulan[index].status == SUDAH_DIKUMPULKAN) {
        printf("Hasil      : %s\n",
            pengumpulan[index].hasilPengumpulan);

        printf("Waktu      : %s",
            ctime(&pengumpulan[index].waktuPengumpulan));
    }

    printf("Poin       : %d\n", pengumpulan[index].poin);
}

void tampilkanSemuaTugas() {
    printf("\n===== DAFTAR SELURUH TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada tugas.\n");
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {
        tampilkanDetailTugas(i);
    }
}

int cariTugas(char kodeTugas[]) {
    for (int i = 0; i < jumlahTugas; i++) {

        if (strcmp(tugas[i].kodeTugas, kodeTugas) == 0) {
            return i;
        }
    }

    return -1;
}

int cariIndexTugasMember(char kodeTugas[], int indexUser) {
    int index = cariTugas(kodeTugas);

    if (index == -1) {
        return -1;
    }

    if (strcmp(
        tugas[index].noIdentitasMember,
        users[indexUser].noIdentitas
    ) != 0) {
        return -1;
    }

    return index;
}

void cariTugasAdmin() {
    int ditemukan = 0;

    char kataKunci[100];

    printf("\n===== PENCARIAN TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    printf("Cari berdasarkan kode tugas, identitas member, atau nama tugas.\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kata kunci: ",
        kataKunci,
        sizeof(kataKunci)
    )) {
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        if (
            mengandung(tugas[i].kodeTugas, kataKunci) == 1 ||
            mengandung(tugas[i].noIdentitasMember, kataKunci) == 1 ||
            mengandung(tugas[i].namaTugas, kataKunci) == 1
        ) {

            if (ditemukan == 0) {
                printf("\n===== TUGAS DITEMUKAN =====");
            }

            ditemukan = 1;
            tampilkanDetailTugas(i);
        }
    }

    if (ditemukan == 0) {
        printf("\nTugas tidak ditemukan.\n");
    }
}

void urutkanTugas(int ascending) {

    struct Tugas tempTugas;
    struct Pengumpulan tempPengumpulan;

    for (int i = 0; i < jumlahTugas - 1; i++) {

        for (int j = 0; j < jumlahTugas - i - 1; j++) {

            int perluTukar = 0;

            if (ascending == 1) {

                // Tugas terlama ke terbaru
                if (tugas[j].tanggalDibuat >
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = 1;
                }

            } else {

                // Tugas terbaru ke terlama
                if (tugas[j].tanggalDibuat <
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = 1;
                }
            }

            if (perluTukar == 1) {

                // Tukar data tugas
                tempTugas = tugas[j];
                tugas[j] = tugas[j + 1];
                tugas[j + 1] = tempTugas;

                // Tukar data pengumpulan
                tempPengumpulan = pengumpulan[j];
                pengumpulan[j] = pengumpulan[j + 1];
                pengumpulan[j + 1] = tempPengumpulan;
            }
        }
    }

    printf("\nTugas berhasil diurutkan!\n");

    tampilkanSemuaTugas();
}

void menuUrutkanTugas() {
    int pilihan;

    printf("\n===== URUTKAN TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    printf("1. Tugas terlama ke terbaru\n");
    printf("2. Tugas terbaru ke terlama\n");

    printf("Pilih pengurutan: ");
    pilihan = inputAngka();

    if (pilihan == 1) {
        urutkanTugas(1);
    } else if (pilihan == 2) {
        urutkanTugas(0);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}
