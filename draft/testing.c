#include <time.h>
#include <math.h>

// Kembalikan kode error khusus (misal -9999) jika data waktu tidak valid
#define INVALID_TIME -9999

int hitungPoin(time_t waktuMulai, time_t waktuPengumpulan, time_t deadline) {
    // 1. VALIDASI INPUT
    if (waktuMulai <= 0 || waktuPengumpulan <= 0 || deadline <= 0) {
        return INVALID_TIME;
    }
    
    double totalDurasi = difftime(deadline, waktuMulai);
    if (totalDurasi <= 0) {
        return INVALID_TIME; // Deadline tidak boleh lebih awal/sama dengan waktu mulai
    }

    // Cegah pengumpulan sebelum tugas dimulai (clock skew)
    if (waktuPengumpulan < waktuMulai) {
        waktuPengumpulan = waktuMulai;
    }

    double sisaWaktu = difftime(deadline, waktuPengumpulan);

    // 2. KASUS TERLAMBAT (sisaWaktu < 0)
    if (sisaWaktu < 0) {
        double detikTerlambat = -sisaWaktu;
        
        // Opsional: Grace period 5 menit (300 detik) untuk toleransi jaringan
        if (detikTerlambat <= 300) {
            return 80; // Dianggap tepat waktu di batas akhir
        }

        // Penalti proporsional atau per jam (maksimal penalti dibatasi, misal -50)
        int jamTerlambat = (int)ceil(detikTerlambat / 3600.0);
        int penalti = -10 * jamTerlambat;
        return (penalti < -50) ? -50 : penalti; 
    }

    // 3. KASUS TEPAT WAKTU (Proporsional terhadap totalDurasi)
    double rasioSisa = sisaWaktu / totalDurasi; // Nilai antara 0.0 sampai 1.0

    if (rasioSisa >= 0.75) {        // Sisa waktu >= 75% (sangat cepat)
        return 100;
    } else if (rasioSisa >= 0.50) { // Sisa waktu 50% - 74%
        return 95;
    } else if (rasioSisa >= 0.25) { // Sisa waktu 25% - 49%
        return 90;
    } else if (rasioSisa >= 0.05) { // Sisa waktu 5% - 24%
        return 85;
    } else {                        // Sisa waktu < 5% (mepet deadline)
        return 80;
    }
}