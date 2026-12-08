#ifndef TUGAS_H
#define TUGAS_H

void tambahTugas(void);
void tampilkanDetailTugas(int index);
void tampilkanSemuaTugas(void);
int cariTugas(char kodeTugas[]);
int cariIndexTugasMember(char kodeTugas[], int indexUser);
void cariTugasAdmin(void);
void urutkanTugas(int ascending);
void menuUrutkanTugas(void);

#endif
