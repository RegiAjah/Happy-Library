#include "antrean.h"
#include "utils.h"

#include <iostream>
#include <iomanip>

void createQueue(QueuePinjam &Q) {
    Q.head = NULL;
    Q.tail = NULL;
    Q.nomorBerikut = 1;
}

bool isEmptyQueue(const QueuePinjam &Q) {
    return Q.head == NULL;
}

int enqueue(QueuePinjam &Q, const string &idAnggota, const string &kodeBuku) {
    adrAntrean p = new ElmAntrean;
    p->info.noAntrean = Q.nomorBerikut++;
    p->info.idAnggota = idAnggota;
    p->info.kodeBuku  = kodeBuku;
    p->info.waktu     = tanggalSekarang();
    p->next = NULL;

    if (isEmptyQueue(Q)) {
        Q.head = p;
    } else {
        Q.tail->next = p;
    }
    Q.tail = p;
    return p->info.noAntrean;
}

bool dequeue(QueuePinjam &Q, Permintaan &keluar) {
    if (isEmptyQueue(Q)) return false;

    adrAntrean p = Q.head;
    keluar = p->info;
    Q.head = p->next;
    if (Q.head == NULL) Q.tail = NULL;
    delete p;
    return true;
}

bool peekQueue(const QueuePinjam &Q, Permintaan &depan) {
    if (isEmptyQueue(Q)) return false;
    depan = Q.head->info;
    return true;
}

void dealokasiQueue(QueuePinjam &Q) {
    Permintaan tmp;
    while (dequeue(Q, tmp)) {}
}

int jumlahQueue(const QueuePinjam &Q) {
    int n = 0;
    for (adrAntrean p = Q.head; p != NULL; p = p->next) n++;
    return n;
}

bool adaAnggotaDiQueue(const QueuePinjam &Q, const string &idAnggota) {
    for (adrAntrean p = Q.head; p != NULL; p = p->next) {
        if (p->info.idAnggota == idAnggota) return true;
    }
    return false;
}

bool adaBukuDiQueue(const QueuePinjam &Q, const string &kodeBuku) {
    for (adrAntrean p = Q.head; p != NULL; p = p->next) {
        if (p->info.kodeBuku == kodeBuku) return true;
    }
    return false;
}

bool adaPermintaanSama(const QueuePinjam &Q, const string &idAnggota, const string &kodeBuku) {
    for (adrAntrean p = Q.head; p != NULL; p = p->next) {
        if (p->info.idAnggota == idAnggota && p->info.kodeBuku == kodeBuku) return true;
    }
    return false;
}

void tampilQueue(const QueuePinjam &Q, const ListAnggota &LA, const TreeBuku &TB) {
    if (isEmptyQueue(Q)) {
        pesanInfo("Antrean peminjaman kosong.");
        return;
    }
    printGaris('-', 92);
    cout << left
         << setw(6)  << "Pos"
         << setw(8)  << "No.Ant"
         << setw(9)  << "ID"
         << setw(22) << "Nama Anggota"
         << setw(8)  << "Kode"
         << setw(23) << "Judul Buku"
         << setw(16) << "Waktu"
         << "\n";
    printGaris('-', 92);

    int pos = 0;
    for (adrAntrean p = Q.head; p != NULL; p = p->next) {
        pos++;
        adrAnggota a = cariAnggota(LA, p->info.idAnggota);
        adrBuku    b = cariBuku(TB, p->info.kodeBuku);
        cout << left
             << setw(6)  << (pos == 1 ? "DEPAN" : to_string(pos))
             << setw(8)  << p->info.noAntrean
             << setw(9)  << p->info.idAnggota
             << setw(22) << potong(a ? a->info.nama : "(tidak terdaftar)", 20)
             << setw(8)  << p->info.kodeBuku
             << setw(23) << potong(b ? b->info.judul : "(tidak terdaftar)", 21)
             << setw(16) << p->info.waktu
             << "\n";
    }
    printGaris('-', 92);
    cout << "Jumlah antrean: " << pos << "\n";
}
