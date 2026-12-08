#include <stdio.h>
#include <string.h>

#include "globals.h"
#include "utils.h"
#include "user.h"
#include "admin.h"
#include "member.h"
#include "auth.h"

void login() {
    char noIdentitas[20];
    char password[50];

    int indexUser;

    printf("\n===== LOGIN =====\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "No Identitas : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Password     : ",
        password,
        sizeof(password)
    )) {
        return;
    }

    indexUser = cariUser(noIdentitas);

    if (indexUser == -1) {
        printf("\nIdentitas tidak ditemukan!\n");
    } else if (strcmp(users[indexUser].password, password) != 0) {
        printf("\nPassword salah!\n");
    } else if (strcmp(users[indexUser].role, ROLE_ADMIN) == 0) {
        printf("\nSelamat datang, Admin!\n");
        menuAdmin();

    } else if (strcmp(users[indexUser].role, ROLE_MEMBER) == 0) {
        printf("\nSelamat datang, %s!\n", users[indexUser].namaLengkap);
        menuMember(indexUser);
    } else {
        printf("\nRole tidak dikenali!\n");
    }
}
