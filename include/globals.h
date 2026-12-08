#ifndef GLOBALS_H
#define GLOBALS_H

#include "config.h"
#include "models.h"

extern struct User users[MAX_USER];
extern struct Tugas tugas[MAX_TUGAS];
extern struct Pengumpulan pengumpulan[MAX_TUGAS];

extern int jumlahUser;
extern int jumlahTugas;
extern int jumlahPengumpulan;

#endif
