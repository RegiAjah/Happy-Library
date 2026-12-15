#ifndef ANGGOTA_H
#define ANGGOTA_H

#include <string>
using namespace std;
const int MAKS_PINJAM = 3;

struct Anggota {
    string id;
    string nama;
    string jenis;
    string telp;
    int    jumlahPinjam;
};

typedef struct ElmAnggota *adrAnggota;

struct ElmAnggota {
    Anggota    info;
    adrAnggota next;
};

struct ListAnggota {
    adrAnggota first;
};

void       createListAnggota(ListAnggota &L);
bool       isEmptyAnggota(const ListAnggota &L);
adrAnggota alokasiAnggota(const Anggota &a);
void       dealokasiListAnggota(ListAnggota &L);

bool       insertAnggota(ListAnggota &L, const Anggota &a);
adrAnggota cariAnggota(const ListAnggota &L, const string &id);
bool       hapusAnggota(ListAnggota &L, const string &id);

void       tampilDetailAnggota(const Anggota &a);
void       tampilSemuaAnggota(const ListAnggota &L);

int        cariAnggotaAtribut(const ListAnggota &L, int mode, const string &kunci);

int        jumlahAnggota(const ListAnggota &L);

#endif
