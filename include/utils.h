#ifndef UTILS_H
#define UTILS_H

#include <time.h>

void bersihkanBuffer(void);
int inputAngka(void);
void inputString(char teks[], int ukuran);
int inputStringWajib(char pesan[], char teks[], int ukuran);
void tampilkanInfoBatal(void);
const char *teksStatus(int status);
void keHurufKecil(char sumber[], char hasil[], int ukuran);
int mengandung(char teks[], char kataKunci[]);
int validasiNoIdentitas(char noIdentitas[]);
int inputNoIdentitas(char pesan[], char teks[], int ukuran);
time_t buatDeadline(int hari, int bulan, int tahun, int jam, int menit);
time_t inputDeadline(void);
void tampilkanDurasi(double durasi);
int ambilEkstensi(const char namaFile[], char ekstensiOut[], int ukuranOut);
int cekFormatSesuai(const char input[], const char formatTugas[]);

#endif
