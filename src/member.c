#include <stdio.h>
#include <string.h>
#include <time.h>

#include "globals.h"
#include "utils.h"
#include "tugas.h"
#include "statistik.h"
#include "member.h"

void lihatTugasMember(int indexUser) {
    int ditemukan = 0;

    printf("\n===== DAFTAR TUGAS SAYA =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            tampilkanDetailTugas(i);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
    }
}

void cariTugasMember(int indexUser) {
    int ditemukan = 0;
    char kataKunci[100];

    printf("\n===== PENCARIAN TUGAS =====\n");

    if (hitungTugasMember(users[indexUser].noIdentitas) == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    printf("Cari berdasarkan kode tugas atau nama tugas.\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kata kunci: ",
        kataKunci,
        sizeof(kataKunci)
    )) {
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        // Hanya tugas milik member yang sedang login
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) != 0) {
            continue;
        }

        if (
            mengandung(tugas[i].kodeTugas, kataKunci) == 1 ||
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

int hitungPoin(time_t waktuPengumpulan, time_t deadline) {

    double selisih = difftime(deadline, waktuPengumpulan);
    if (selisih < 0) {
        double detikTerlambat = -selisih;
        int jamTerlambat = (int)(detikTerlambat / 3600);
        if (detikTerlambat > jamTerlambat * 3600.0) {
            jamTerlambat++;
        }
        return -10 * jamTerlambat;
    }
    if (selisih > 86400) {
        return 100;
    } else if (selisih >= 43200) {
        return 95;
    } else if (selisih >= 21600) {
        return 90;
    } else if (selisih > 1800) {
        return 85;
    } else {
        return 80;
    }
}

void kumpulkanTugas(int indexUser) {
    int daftarIndex[MAX_TUGAS];
    int jumlahPilihan = 0;
    int totalTugasMember = 0;
    char hasil[255];

    printf("\n===== KUMPULKAN TUGAS =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            totalTugasMember++;

            if (pengumpulan[i].status != SUDAH_DIKUMPULKAN) {
                daftarIndex[jumlahPilihan] = i;
                jumlahPilihan++;

                printf("%d. [%s] %s | Format: %s\n",
                    jumlahPilihan,
                    tugas[i].kodeTugas,
                    tugas[i].namaTugas,
                    tugas[i].formatTugas
                );
            }
        }
    }

    if (totalTugasMember == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    if (jumlahPilihan == 0) {
        printf("Semua tugas Anda sudah dikumpulkan.\n");
        return;
    }

    printf("0. Batal\n");
    printf("Pilih nomor tugas: ");
    int pilihan = inputAngka();

    if (pilihan == 0) {
        printf("Pengumpulan dibatalkan.\n");
        return;
    }

    if (pilihan < 1 || pilihan > jumlahPilihan) {
        printf("Pilihan tugas tidak valid.\n");
        return;
    }

    int index = daftarIndex[pilihan - 1];

    time_t sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    double selisihDetik = difftime(tugas[index].tenggatTugas, sekarang);

    printf("\nNama tugas : %s\n", tugas[index].namaTugas);
    printf("Format     : %s\n", tugas[index].formatTugas);
    printf("Deadline   : %s", ctime(&tugas[index].tenggatTugas));

    if (selisihDetik >= 0) {
        printf("Sisa waktu : ");
        tampilkanDurasi(selisihDetik);
    } else {
        printf("Status     : Lewat deadline\n");
        printf("Keterlambatan: ");
        tampilkanDurasi(-selisihDetik);
    }

    while (1) {
        if (!inputStringWajib(
            "Masukkan nama file atau link: ",
            hasil,
            sizeof(hasil)
        )) {
            return;
        }

        if (!cekFormatSesuai(hasil, tugas[index].formatTugas)) {
            printf("\n[DITOLAK] Format tidak sesuai! Tugas ini mensyaratkan format '%s'.\n",
                tugas[index].formatTugas);
            printf("Silakan periksa kembali nama file/link Anda atau batalkan.\n\n");
            continue;
        }

        break;
    }

    sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    strcpy(pengumpulan[index].hasilPengumpulan, hasil);
    pengumpulan[index].waktuPengumpulan = sekarang;

    pengumpulan[index].poin = hitungPoin(
        sekarang,
        tugas[index].tenggatTugas
    );

    pengumpulan[index].status = SUDAH_DIKUMPULKAN;
    printf("\nPengumpulan berhasil!\n");
    printf("Poin: %d\n", pengumpulan[index].poin);
}

void lihatPenilaianMember(int indexUser) {
    int totalTugas = hitungTugasMember(users[indexUser].noIdentitas);

    printf("\n===== PENILAIAN SAYA =====\n");

    if (totalTugas == 0) {
        printf("Anda belum memiliki tugas.\n");
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        // Periksa apakah tugas milik member yang sedang login
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {

            printf("\nKode Tugas : %s\n", tugas[i].kodeTugas);
            printf("Nama Tugas : %s\n", tugas[i].namaTugas);

            printf("Status     : %s\n", teksStatus(pengumpulan[i].status));

            if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
                printf("Waktu      : %s",
                    ctime(&pengumpulan[i].waktuPengumpulan));
            }

            printf("Poin       : %d\n", pengumpulan[i].poin);
        }
    }

    int jumlahSudahDikumpulkan = hitungPengumpulanMember(
        users[indexUser].noIdentitas
    );

    printf("\n===== RINGKASAN PENILAIAN =====\n");

    printf("Tugas sudah dikumpulkan : %d\n",
        jumlahSudahDikumpulkan);

    printf("Tugas belum dikumpulkan : %d\n",
        totalTugas - jumlahSudahDikumpulkan);

    printf("Total poin              : %d\n",
        hitungPoinMember(users[indexUser].noIdentitas));
}

void menuMember(int indexUser) {
    int pilihan;

    do {
        printf("\n===== MENU MEMBER =====\n");
        printf("1. Lihat Tugas\n");
        printf("2. Cari Tugas\n");
        printf("3. Kumpulkan Tugas\n");
        printf("4. Lihat Penilaian\n");
        printf("5. Logout\n");
        printf("Pilih menu: ");
        pilihan = inputAngka();

        switch (pilihan)
        {
        case  1:
            lihatTugasMember(indexUser);
            break;
        case  2:
            cariTugasMember(indexUser);
            break;
        case  3:
            kumpulkanTugas(indexUser);
            break;
        case 4:
            lihatPenilaianMember(indexUser);
            break;
        case 5:
            printf("Berhasil logout.\n");
            break;
        default:
            printf("Pilihan tidak valid!\n");
            break;
        }
    } while (pilihan != 5);
}
