#ifndef RIWAYAT_H
#define RIWAYAT_H

#include <string>
using namespace std;

struct Riwayat {
    int    noTransaksi;
    string jenis;
    string idAnggota;
    string kodeBuku;
    string waktu;
    string keterangan;
};

typedef struct ElmRiwayat *adrRiwayat;

struct ElmRiwayat {
    Riwayat    info;
    adrRiwayat next;
};

struct StackRiwayat {
    adrRiwayat top;
    int        nomorBerikut;
};

void createStack(StackRiwayat &S);
bool isEmptyStack(const StackRiwayat &S);
void push(StackRiwayat &S, const string &jenis, const string &idAnggota,
          const string &kodeBuku, const string &keterangan);
bool pop(StackRiwayat &S, Riwayat &keluar);
bool peek(const StackRiwayat &S, Riwayat &atas);
int  jumlahStack(const StackRiwayat &S);
void tampilStack(const StackRiwayat &S);
void tampilDetailRiwayat(const Riwayat &r);
void dealokasiStack(StackRiwayat &S);

#endif
