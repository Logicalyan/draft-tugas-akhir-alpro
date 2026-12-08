#ifndef MEMBER_H
#define MEMBER_H

#include <time.h>

void lihatTugasMember(int indexUser);
void cariTugasMember(int indexUser);
int hitungPoin(time_t waktuPengumpulan, time_t deadline);
void kumpulkanTugas(int indexUser);
void lihatPenilaianMember(int indexUser);
void menuMember(int indexUser);

#endif
