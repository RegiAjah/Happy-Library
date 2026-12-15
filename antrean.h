#ifndef ANTREAN_H
#define ANTREAN_H

#include <string>
#include "buku.h"
#include "anggota.h"
using namespace std;

struct Permintaan {
    int    noAntrean;
    string idAnggota;
    string kodeBuku;
    string waktu;
};

typedef struct ElmAntrean *adrAntrean;

struct ElmAntrean {
    Permintaan info;
    adrAntrean next;
};

struct QueuePinjam {
    adrAntrean head;
    adrAntrean tail;
    int        nomorBerikut;
};

void createQueue(QueuePinjam &Q);
bool isEmptyQueue(const QueuePinjam &Q);
int  enqueue(QueuePinjam &Q, const string &idAnggota, const string &kodeBuku);
bool dequeue(QueuePinjam &Q, Permintaan &keluar);
bool peekQueue(const QueuePinjam &Q, Permintaan &depan);
void dealokasiQueue(QueuePinjam &Q);

int  jumlahQueue(const QueuePinjam &Q);
bool adaAnggotaDiQueue(const QueuePinjam &Q, const string &idAnggota);
bool adaBukuDiQueue(const QueuePinjam &Q, const string &kodeBuku);
bool adaPermintaanSama(const QueuePinjam &Q, const string &idAnggota, const string &kodeBuku);
void tampilQueue(const QueuePinjam &Q, const ListAnggota &LA, const TreeBuku &TB);

#endif
