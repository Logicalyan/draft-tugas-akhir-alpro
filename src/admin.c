#include <stdio.h>

#include "utils.h"
#include "user.h"
#include "tugas.h"
#include "statistik.h"
#include "admin.h"

void menuAdmin() {
    int pilihan;

    do {
        printf("\n===== MENU ADMIN =====\n");
        printf("1. Registrasi Member\n");
        printf("2. Tambah Tugas\n");
        printf("3. Mini Dashboard\n");
        printf("4. Lihat Semua Pengguna\n");
        printf("5. Lihat Semua Tugas\n");
        printf("6. Cari Tugas\n");
        printf("7. Urutkan Tugas\n");
        printf("8. Logout\n");

        printf("Pilih menu: ");
        pilihan = inputAngka();

        switch (pilihan) {
            case 1:
                tambahMember();
                break;

            case 2:
                tambahTugas();
                break;

            case 3:
                miniDashboard();
                break;

            case 4:
                tampilkanUser();
                break;

            case 5:
                tampilkanSemuaTugas();
                break;

            case 6:
                cariTugasAdmin();
                break;

            case 7:
                menuUrutkanTugas();
                break;

            case 8:
                printf("Berhasil logout.\n");
                break;

            default:
                printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 8);
}
