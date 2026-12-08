#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "config.h"
#include "utils.h"

void bersihkanBuffer() {
    int karakter;

    while (
        (karakter = getchar()) != '\n' &&
        karakter != EOF
    ) {}
}

int inputAngka() {
    int angka;
    int hasil;

    while (1) {
        hasil = scanf("%d", &angka);

        if (hasil == EOF) {
            return -1;
        }

        if (hasil == 1) {
            bersihkanBuffer();
            return angka;
        }

        bersihkanBuffer();

        printf("Input harus berupa angka: ");
    }
}

void inputString(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        teks[0] = '\0';
        return;
    }

    int panjang = strlen(teks);

    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';
    } else {
        bersihkanBuffer();
    }
}

int inputStringWajib(char pesan[], char teks[], int ukuran) {
    while (1) {
        printf("%s", pesan);

        inputString(teks, ukuran);

        if (feof(stdin) || ferror(stdin)) {
            return 0;
        }

        if (strcmp(teks, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return 0;
        }

        if (strlen(teks) > 0) {
            return 1;
        }

        printf("Input tidak boleh kosong. Coba lagi.\n");
    }
}

void tampilkanInfoBatal() {
    printf("(Ketik %s pada isian mana pun untuk membatalkan)\n", KODE_BATAL);
}

const char *teksStatus(int status) {
    if (status == SUDAH_DIKUMPULKAN) {
        return "Sudah Dikumpulkan";
    }

    return "Belum Dikumpulkan";
}

void keHurufKecil(char sumber[], char hasil[], int ukuran) {
    int i;

    for (i = 0; i < ukuran - 1 && sumber[i] != '\0'; i++) {
        hasil[i] = tolower((unsigned char)sumber[i]);
    }

    hasil[i] = '\0';
}

int mengandung(char teks[], char kataKunci[]) {
    char teksKecil[255];
    char kunciKecil[255];

    keHurufKecil(teks, teksKecil, sizeof(teksKecil));
    keHurufKecil(kataKunci, kunciKecil, sizeof(kunciKecil));

    if (strstr(teksKecil, kunciKecil) != NULL) {
        return 1;
    }

    return 0;
}

int validasiNoIdentitas(char noIdentitas[]) {
    int panjang = strlen(noIdentitas);

    if (panjang < MIN_NO_IDENTITAS || panjang > MAX_NO_IDENTITAS) {
        return 0;
    }

    for (int i = 0; i < panjang; i++) {
        if (noIdentitas[i] < '0' || noIdentitas[i] > '9') {
            return 0;
        }
    }

    return 1;
}

int inputNoIdentitas(char pesan[], char teks[], int ukuran) {
    while (1) {
        if (!inputStringWajib(pesan, teks, ukuran)) {
            return 0;
        }

        if (validasiNoIdentitas(teks) == 1) {
            return 1;
        }

        printf("No Identitas harus berupa angka (%d-%d digit). Coba lagi.\n",
            MIN_NO_IDENTITAS, MAX_NO_IDENTITAS);
    }
}

time_t buatDeadline(int hari, int bulan, int tahun, int jam, int menit) {
    struct tm t = {
        .tm_mday = hari, .tm_mon = bulan - 1, .tm_year = tahun - 1900,
        .tm_hour = jam, .tm_min = menit, .tm_isdst = -1
    };
    time_t waktu = mktime(&t);

    if (waktu == (time_t)-1 || waktu <= time(NULL) ||
        t.tm_mday != hari || t.tm_mon != bulan - 1 || t.tm_year != tahun - 1900 ||
        t.tm_hour != jam || t.tm_min != menit) {
        return 0;
    }

    return waktu;
}

time_t inputDeadline() {
    char baris[50];
    int hari, bulan, tahun, jam, menit;
    time_t deadline;

    while (1) {
        printf("Masukkan deadline (DD MM YYYY HH MM): ");
        inputString(baris, sizeof(baris));

        if (feof(stdin) || ferror(stdin)) {
            return 0;
        }

        if (strcmp(baris, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return 0;
        }

        if (sscanf(baris, "%d %d %d %d %d",
            &hari, &bulan, &tahun, &jam, &menit) == 5) {
            deadline = buatDeadline(hari, bulan, tahun, jam, menit);

            if (deadline != 0) {
                return deadline;
            }
        }

        printf("Deadline tidak valid (format DD MM YYYY HH MM, harus di masa depan).\n");
    }
}

void tampilkanDurasi(double durasi) {
    long totalDetik = (long) durasi;

    long hari = totalDetik / 86400;
    long jam = (totalDetik % 86400) / 3600;
    long menit = (totalDetik % 3600) / 60;
    long detik = totalDetik % 60;

    printf("%ld hari %ld jam %ld menit %ld detik\n",
        hari, jam, menit, detik);
}

int ambilEkstensi(const char namaFile[], char ekstensiOut[], int ukuranOut) {
    if (namaFile == NULL || ekstensiOut == NULL || ukuranOut <= 1) {
        return 0;
    }

    // Jika input berupa link (memiliki "://"), anggap bukan nama file
    if (strstr(namaFile, "://") != NULL) {
        return 0;
    }

    const char *titik = strrchr(namaFile, '.');
    if (titik == NULL || titik == namaFile || *(titik + 1) == '\0') {
        return 0;
    }

    char temp[64];
    strncpy(temp, titik + 1, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0';

    int len = (int)strlen(temp);
    while (len > 0 && isspace((unsigned char)temp[len - 1])) {
        temp[--len] = '\0';
    }

    if (len == 0) {
        return 0;
    }

    keHurufKecil(temp, ekstensiOut, ukuranOut);
    return 1;
}

int cekFormatSesuai(const char input[], const char formatTugas[]) {
    if (input == NULL || input[0] == '\0') {
        return 0;
    }

    // Jika admin tidak mengisi formatTugas, izinkan semua input
    if (formatTugas == NULL || formatTugas[0] == '\0') {
        return 1;
    }

    // Lewati karakter '.' atau spasi di awal pada formatTugas (misal ".docx" -> "docx")
    const char *awalTarget = formatTugas;
    while (*awalTarget != '\0' && (isspace((unsigned char)*awalTarget) || *awalTarget == '.')) {
        awalTarget++;
    }

    char target[50];
    keHurufKecil((char *)awalTarget, target, sizeof(target));

    // Hilangkan spasi di akhir target jika ada
    int lenTarget = (int)strlen(target);
    while (lenTarget > 0 && isspace((unsigned char)target[lenTarget - 1])) {
        target[--lenTarget] = '\0';
    }

    if (lenTarget == 0) {
        return 1;
    }

    // Jika format yang diminta adalah link / url
    if (strcmp(target, "link") == 0 || strcmp(target, "url") == 0) {
        return (strncmp(input, "http://", 7) == 0 || strncmp(input, "https://", 8) == 0);
    }

    char ekstensiInput[50];
    if (!ambilEkstensi(input, ekstensiInput, sizeof(ekstensiInput))) {
        return 0;
    }

    return strcmp(ekstensiInput, target) == 0;
}