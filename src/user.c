#include <stdio.h>
#include <string.h>

#include "globals.h"
#include "utils.h"
#include "user.h"

void inisialisasiAdmin() {

    strcpy(users[0].noIdentitas, "ADMIN001");
    strcpy(users[0].namaLengkap, "Administrator");
    strcpy(users[0].password, "admin123");
    strcpy(users[0].role, ROLE_ADMIN);

    jumlahUser++;

}

int cariUser(char noIdentitas[]) {

    for (int i = 0; i < jumlahUser; i++) {
        if (strcmp(users[i].noIdentitas, noIdentitas) == 0) {
            return i;
        }
    }

    return -1;
}

int cekIdentitas(char noIdentitas[]) {
    if (cariUser(noIdentitas) != -1) {
        return 1;
    }

    return 0;
}

void tampilkanUser() {

    printf("\n====================================\n");
    printf("          DAFTAR PENGGUNA\n");
    printf("====================================\n");

    for (int i = 0; i < jumlahUser; i++) {
        printf("\nNomor Identitas : %s", users[i].noIdentitas);
        printf("\nNama Lengkap    : %s", users[i].namaLengkap);
        printf("\nRole            : %s\n", users[i].role);
    }

}

void tambahMember() {

    if (jumlahUser >= MAX_USER) {
        printf("\nKapasitas pengguna sudah penuh!\n");
        return;
    }

    char noIdentitas[20];

    printf("\n===== REGISTRASI MEMBER =====\n");
    tampilkanInfoBatal();

    if (!inputNoIdentitas(
        "No Identitas : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    if (cekIdentitas(noIdentitas) == 1) {
        printf("\nIdentitas sudah terdaftar!\n");
        return;
    }

    strcpy(users[jumlahUser].noIdentitas, noIdentitas);

    if (!inputStringWajib(
        "Nama Lengkap : ",
        users[jumlahUser].namaLengkap,
        sizeof(users[jumlahUser].namaLengkap)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Password     : ",
        users[jumlahUser].password,
        sizeof(users[jumlahUser].password)
    )) {
        return;
    }

    strcpy(users[jumlahUser].role, ROLE_MEMBER);

    jumlahUser++;

    printf("\nMember berhasil didaftarkan!\n");

}

int cariMember(char noIdentitas[]) {
    int index = cariUser(noIdentitas);

    if (index == -1) {
        return -1;
    }

    if (strcmp(users[index].role, ROLE_MEMBER) != 0) {
        return -1;
    }

    return index;
}
