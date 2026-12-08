#ifndef STATISTIK_H
#define STATISTIK_H

int hitungJumlahMember(void);
int hitungTugasMember(char noIdentitas[]);
int hitungPengumpulanMember(char noIdentitas[]);
int hitungPoinMember(char noIdentitas[]);
int cariMemberTugasTerbanyak(void);
int cariMemberPengumpulanTerbanyak(void);
int cariMemberPoinTertinggi(void);
double hitungDurasiTugas(int indexTugas);
int cariTugasTercepat(void);
int cariTugasTerlama(void);
void tampilkanDurasi(double durasi);
void miniDashboard(void);

#endif
