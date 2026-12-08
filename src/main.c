#include <stdio.h>

#include "utils.h"
#include "user.h"
#include "auth.h"
#include "data_dummy.h"

int main() {

    inisialisasiAdmin();
    isiDataDummy();

    int pilihan;

    do {

        printf("\n================================\n");
        printf(" TEAMWORK PROJECT ASSESSMENT\n");
        printf("================================\n");

        printf("1. Login\n");
        printf("2. Keluar\n");

        printf("Pilih menu: ");
        pilihan = inputAngka();

        if (pilihan == 1) {

            login();

        } else if (pilihan == 2) {

            printf("\nTerima kasih!\n");

        } else {

            printf("\nPilihan tidak tersedia!\n");

        }

    } while (pilihan != 2);

    return 0;
}
