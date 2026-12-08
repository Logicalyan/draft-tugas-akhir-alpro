#include <stdio.h>
#include <string.h>
#include <time.h>

#include "globals.h"
#include "user.h"
#include "statistik.h"
#include "utils.h"

int hitungJumlahMember() {
    int total = 0;

    for (int i = 0; i < jumlahUser; i++) {
        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {
            total++;
        }
    }

    return total;
}

int hitungTugasMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahTugas; i++) {

        if (strcmp(
            tugas[i].noIdentitasMember,
            noIdentitas
        ) == 0) {
            total++;
        }
    }

    return total;
}

int hitungPengumpulanMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {

        if (
            strcmp(
                pengumpulan[i].noIdentitasMember,
                noIdentitas
            ) == 0 &&
            pengumpulan[i].status == SUDAH_DIKUMPULKAN
        ) {
            total++;
        }
    }

    return total;
}

int hitungPoinMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {

        if (
            strcmp(
                pengumpulan[i].noIdentitasMember,
                noIdentitas
            ) == 0 &&
            pengumpulan[i].status == SUDAH_DIKUMPULKAN
        ) {
            total += pengumpulan[i].poin;
        }
    }

    return total;
}

int cariMemberTugasTerbanyak() {
    int indexTerbanyak = -1;
    int maxTugas = 0;

    for (int i = 0; i < jumlahUser; i++) {
        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {
            int total = hitungTugasMember(
                users[i].noIdentitas
            );

            if (total > maxTugas) {
                maxTugas = total;
                indexTerbanyak = i;
            }
        }
    }

    return indexTerbanyak;
}

int cariMemberPengumpulanTerbanyak() {
    int indexTerbanyak = -1;
    int maxPengumpulan = 0;

    for (int i = 0; i < jumlahUser; i++) {

        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {

            int total = hitungPengumpulanMember(
                users[i].noIdentitas
            );

            if (total > maxPengumpulan) {
                maxPengumpulan = total;
                indexTerbanyak = i;
            }
        }
    }

    return indexTerbanyak;
}

int cariMemberPoinTertinggi() {
    int indexTertinggi = -1;
    int maxPoin = 0;

    for (int i = 0; i < jumlahUser; i++) {

        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {

            int total = hitungPoinMember(
                users[i].noIdentitas
            );

            if (indexTertinggi == -1 || total > maxPoin) {
                maxPoin = total;
                indexTertinggi = i;
            }
        }
    }

    return indexTertinggi;
}

double hitungDurasiTugas(int indexTugas) {

    return difftime(
        pengumpulan[indexTugas].waktuPengumpulan,
        tugas[indexTugas].tanggalDibuat
    );
}

int cariTugasTercepat() {
    int indexTercepat = -1;
    double minDurasi = 0;

    for (int i = 0; i < jumlahTugas; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            double durasi = hitungDurasiTugas(i);
            if (indexTercepat == -1 || durasi < minDurasi) {
                minDurasi = durasi;
                indexTercepat = i;
            }
        }
    }

    return indexTercepat;
}

int cariTugasTerlama() {
    int indexTerlama = -1;
    double maxDurasi = 0;

    for (int i = 0; i < jumlahTugas; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            double durasi = hitungDurasiTugas(i);
            if (indexTerlama == -1 || durasi > maxDurasi) {
                maxDurasi = durasi;
                indexTerlama = i;
            }
        }
    }

    return indexTerlama;
}

void miniDashboard() {

    int totalMember = hitungJumlahMember();
    int totalDikumpulkan = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            totalDikumpulkan++;
        }
    }

    int indexTugasTerbanyak = cariMemberTugasTerbanyak();
    int indexPengumpulanTerbanyak = cariMemberPengumpulanTerbanyak();
    int indexPoinTertinggi = cariMemberPoinTertinggi();

    int indexTercepat = cariTugasTercepat();
    int indexTerlama = cariTugasTerlama();

    printf("\n========================================\n");
    printf("          MINI DASHBOARD ADMIN          \n");
    printf("========================================\n");

    printf("Total member           : %d\n", totalMember);
    printf("Total tugas            : %d\n", jumlahTugas);
    printf("Sudah dikumpulkan      : %d\n", totalDikumpulkan);
    printf("Belum dikumpulkan      : %d\n",
        jumlahTugas - totalDikumpulkan);

    printf("\n===== MEMBER DENGAN TUGAS TERBANYAK =====\n");

    if (indexTugasTerbanyak != -1) {

        printf("Nama   : %s\n",
            users[indexTugasTerbanyak].namaLengkap);

        printf("Jumlah : %d tugas\n",
            hitungTugasMember(
                users[indexTugasTerbanyak].noIdentitas
            ));

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== PENGUMPULAN TERBANYAK =====\n");

    if (indexPengumpulanTerbanyak != -1) {

        printf("Nama   : %s\n",
            users[indexPengumpulanTerbanyak].namaLengkap);

        printf("Jumlah : %d tugas\n",
            hitungPengumpulanMember(
                users[indexPengumpulanTerbanyak].noIdentitas
            ));

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== MEMBER DENGAN POIN TERTINGGI =====\n");

    if (indexPoinTertinggi != -1) {
        printf("Nama : %s\n",
            users[indexPoinTertinggi].namaLengkap);

        printf("Poin : %d\n",
            hitungPoinMember(
                users[indexPoinTertinggi].noIdentitas
            ));
    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== PENGUMPUL TERCEPAT =====\n");

    if (indexTercepat != -1) {
        int indexMember = cariUser(
            tugas[indexTercepat].noIdentitasMember
        );

        if (indexMember != -1) {
            printf("Nama   : %s\n",
                users[indexMember].namaLengkap);
        }

        printf("Tugas  : %s\n",
            tugas[indexTercepat].namaTugas);

        printf("Durasi : ");
        tampilkanDurasi(
            hitungDurasiTugas(indexTercepat)
        );

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== DURASI PENYELESAIAN TERLAMA =====\n");

    if (indexTerlama != -1) {

        int indexMember = cariUser(
            tugas[indexTerlama].noIdentitasMember
        );

        if (indexMember != -1) {
            printf("Nama   : %s\n",
                users[indexMember].namaLengkap);
        }

        printf("Tugas  : %s\n",
            tugas[indexTerlama].namaTugas);

        printf("Durasi : ");
        tampilkanDurasi(
            hitungDurasiTugas(indexTerlama)
        );

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n========================================\n");
}
