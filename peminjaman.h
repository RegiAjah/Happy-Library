#ifndef PEMINJAMAN_H
#define PEMINJAMAN_H

#include <string>
#include "buku.h"
#include "anggota.h"
using namespace std;

struct Pinjaman {
    int    noPinjam;
    string idAnggota;
    string kodeBuku;
    string tanggalPinjam;
};

typedef struct ElmPinjaman *adrPinjaman;

struct ElmPinjaman {
    Pinjaman    info;
    adrPinjaman next;
};

struct ListPinjaman {
    adrPinjaman first;
    int         nomorBerikut;
};

void        createListPinjaman(ListPinjaman &L);
bool        isEmptyPinjaman(const ListPinjaman &L);
int         insertPinjaman(ListPinjaman &L, const string &idAnggota, const string &kodeBuku); // insert last
adrPinjaman cariPinjaman(const ListPinjaman &L, const string &idAnggota, const string &kodeBuku);
bool        hapusPinjaman(ListPinjaman &L, const string &idAnggota, const string &kodeBuku, Pinjaman &keluar);
void        dealokasiListPinjaman(ListPinjaman &L);

int         jumlahPinjaman(const ListPinjaman &L);
void        tampilPinjaman(const ListPinjaman &L, const ListAnggota &LA, const TreeBuku &TB);
int         tampilPinjamanAnggota(const ListPinjaman &L, const string &idAnggota, const TreeBuku &TB);

#endif
