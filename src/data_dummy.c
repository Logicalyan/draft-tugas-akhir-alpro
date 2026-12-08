#include <stdio.h>
#include <string.h>
#include <time.h>

#include "globals.h"
#include "member.h"
#include "data_dummy.h"

#define JAM  3600L
#define HARI 86400L

static void tambahUserDummy(const char *noIdentitas, const char *nama, const char *password) {
    if (jumlahUser >= MAX_USER) {
        return;
    }

    strcpy(users[jumlahUser].noIdentitas, noIdentitas);
    strcpy(users[jumlahUser].namaLengkap, nama);
    strcpy(users[jumlahUser].password, password);
    strcpy(users[jumlahUser].role, ROLE_MEMBER);

    jumlahUser++;
}

// dibuatYangLalu       : berapa detik yang lalu tugas dibuat
// deadlineDariSekarang : detik dari sekarang (negatif = deadline sudah lewat)
// Mengembalikan index tugas yang baru dibuat
static int tambahTugasDummy(const char *noMember, const char *nama, const char *deskripsi, const char *format, long dibuatYangLalu, long deadlineDariSekarang) {
    time_t sekarang = time(NULL);
    int i = jumlahTugas;

    if (jumlahTugas >= MAX_TUGAS) {
        return -1;
    }

    sprintf(tugas[i].kodeTugas, "TGS%03d", i + 1);
    strcpy(tugas[i].noIdentitasMember, noMember);
    strcpy(tugas[i].namaTugas, nama);
    strcpy(tugas[i].deskripsi, deskripsi);
    strcpy(tugas[i].formatTugas, format);
    tugas[i].tanggalDibuat = sekarang - dibuatYangLalu;
    tugas[i].tenggatTugas = sekarang + deadlineDariSekarang;

    // Record pengumpulan (selalu sejajar dengan indeks tugas)
    strcpy(pengumpulan[i].kodeTugas, tugas[i].kodeTugas);
    strcpy(pengumpulan[i].noIdentitasMember, noMember);
    strcpy(pengumpulan[i].hasilPengumpulan, "");
    pengumpulan[i].status = BELUM_DIKUMPULKAN;
    pengumpulan[i].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    return i;
}

// sebelumDeadline : berapa detik sebelum deadline dikumpulkan
//                   (positif = tepat waktu, negatif = terlambat)
static void kumpulkanDummy(int indexTugas, const char *hasil, long sebelumDeadline) {
    if (indexTugas < 0) {
        return;
    }

    time_t waktu = tugas[indexTugas].tenggatTugas - sebelumDeadline;

    strcpy(pengumpulan[indexTugas].hasilPengumpulan, hasil);
    pengumpulan[indexTugas].waktuPengumpulan = waktu;
    pengumpulan[indexTugas].poin = hitungPoin(waktu, tugas[indexTugas].tenggatTugas);
    pengumpulan[indexTugas].status = SUDAH_DIKUMPULKAN;
}

void isiDataDummy() {

    // ---------- Member (password semuanya "123") ----------
    tambahUserDummy("2024001", "Budi Santoso", "123");
    tambahUserDummy("2024002", "Siti Aminah", "123");
    tambahUserDummy("2024003", "Andi Pratama", "123");

    int t;

    // ---------- Tugas Budi ----------
    t = tambahTugasDummy("2024001", "Laporan Praktikum",
        "Laporan hasil praktikum modul 1", "PDF",
        6 * HARI, -3 * HARI);
    kumpulkanDummy(t, "laporan_budi.pdf", 2 * HARI);                    // 100 poin

    t = tambahTugasDummy("2024001", "Slide Presentasi",
        "Slide presentasi kelompok", "PPTX",
        4 * HARI, -1 * HARI);
    kumpulkanDummy(t, "slide_budi.pptx", 8 * JAM);                      // 90 poin

    tambahTugasDummy("2024001", "Quiz Bab 3",
        "Jawaban quiz bab 3", "DOCX",
        1 * HARI, 5 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Siti ----------
    t = tambahTugasDummy("2024002", "Makalah Basis Data",
        "Makalah normalisasi database", "DOCX",
        5 * HARI, -2 * HARI);
    kumpulkanDummy(t, "https://drive.example.com/makalah", -90 * 60L);  // telat -> -20 poin

    tambahTugasDummy("2024002", "Desain UI",
        "Mockup aplikasi mobile", "Figma",
        3 * HARI, 3 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Andi ----------
    t = tambahTugasDummy("2024003", "Video Demo",
        "Video demo aplikasi 3 menit", "MP4",
        4 * HARI, -1 * HARI);
    kumpulkanDummy(t, "demo_andi.mp4", 20 * 60L);                       // 80 poin

    tambahTugasDummy("2024003", "Program Kalkulator",
        "Program kalkulator dalam C", "C",
        2 * HARI, 1 * HARI);                                            // belum dikumpulkan
}