#include "peminjaman.h"
#include "utils.h"

#include <iostream>
#include <iomanip>

void createListPinjaman(ListPinjaman &L) {
    L.first = NULL;
    L.nomorBerikut = 1;
}

bool isEmptyPinjaman(const ListPinjaman &L) {
    return L.first == NULL;
}

int insertPinjaman(ListPinjaman &L, const string &idAnggota, const string &kodeBuku) {
    adrPinjaman p = new ElmPinjaman;
    p->info.noPinjam      = L.nomorBerikut++;
    p->info.idAnggota     = idAnggota;
    p->info.kodeBuku      = kodeBuku;
    p->info.tanggalPinjam = tanggalSekarang();
    p->next = NULL;

    if (L.first == NULL) {
        L.first = p;
    } else {
        adrPinjaman q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return p->info.noPinjam;
}

adrPinjaman cariPinjaman(const ListPinjaman &L, const string &idAnggota, const string &kodeBuku) {
    for (adrPinjaman p = L.first; p != NULL; p = p->next) {
        if (p->info.idAnggota == idAnggota && p->info.kodeBuku == kodeBuku) return p;
    }
    return NULL;
}

bool hapusPinjaman(ListPinjaman &L, const string &idAnggota, const string &kodeBuku, Pinjaman &keluar) {
    adrPinjaman prec = NULL;
    adrPinjaman p = L.first;
    while (p != NULL && !(p->info.idAnggota == idAnggota && p->info.kodeBuku == kodeBuku)) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return false;

    if (prec == NULL) L.first = p->next;
    else              prec->next = p->next;

    keluar = p->info;
    delete p;
    return true;
}

void dealokasiListPinjaman(ListPinjaman &L) {
    while (L.first != NULL) {
        adrPinjaman p = L.first;
        L.first = p->next;
        delete p;
    }
}

int jumlahPinjaman(const ListPinjaman &L) {
    int n = 0;
    for (adrPinjaman p = L.first; p != NULL; p = p->next) n++;
    return n;
}

void tampilPinjaman(const ListPinjaman &L, const ListAnggota &LA, const TreeBuku &TB) {
    if (isEmptyPinjaman(L)) {
        pesanInfo("Tidak ada buku yang sedang dipinjam.");
        return;
    }
    printGaris('-', 92);
    cout << left
         << setw(5)  << "No"
         << setw(8)  << "No.Pjm"
         << setw(9)  << "ID"
         << setw(22) << "Nama Anggota"
         << setw(8)  << "Kode"
         << setw(24) << "Judul Buku"
         << setw(16) << "Tgl Pinjam"
         << "\n";
    printGaris('-', 92);

    int no = 0;
    for (adrPinjaman p = L.first; p != NULL; p = p->next) {
        no++;
        adrAnggota a = cariAnggota(LA, p->info.idAnggota);
        adrBuku    b = cariBuku(TB, p->info.kodeBuku);
        cout << left
             << setw(5)  << no
             << setw(8)  << p->info.noPinjam
             << setw(9)  << p->info.idAnggota
             << setw(22) << potong(a ? a->info.nama : "(tidak terdaftar)", 20)
             << setw(8)  << p->info.kodeBuku
             << setw(24) << potong(b ? b->info.judul : "(tidak terdaftar)", 22)
             << setw(16) << p->info.tanggalPinjam
             << "\n";
    }
    printGaris('-', 92);
    cout << "Total peminjaman aktif: " << no << "\n";
}

int tampilPinjamanAnggota(const ListPinjaman &L, const string &idAnggota, const TreeBuku &TB) {
    int no = 0;
    for (adrPinjaman p = L.first; p != NULL; p = p->next) {
        if (p->info.idAnggota != idAnggota) continue;
        no++;
        adrBuku b = cariBuku(TB, p->info.kodeBuku);
        cout << "  " << no << ". [" << p->info.kodeBuku << "] "
             << (b ? b->info.judul : "(tidak terdaftar)")
             << "  - dipinjam " << p->info.tanggalPinjam << "\n";
    }
    return no;
}
