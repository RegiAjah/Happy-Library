#include "riwayat.h"
#include "utils.h"

#include <iostream>
#include <iomanip>

void createStack(StackRiwayat &S) {
    S.top = NULL;
    S.nomorBerikut = 1;
}

bool isEmptyStack(const StackRiwayat &S) {
    return S.top == NULL;
}

void push(StackRiwayat &S, const string &jenis, const string &idAnggota,
          const string &kodeBuku, const string &keterangan) {
    adrRiwayat p = new ElmRiwayat;
    p->info.noTransaksi = S.nomorBerikut++;
    p->info.jenis       = jenis;
    p->info.idAnggota   = idAnggota;
    p->info.kodeBuku    = kodeBuku;
    p->info.waktu       = tanggalSekarang();
    p->info.keterangan  = keterangan;
    p->next = S.top;
    S.top = p;
}

bool pop(StackRiwayat &S, Riwayat &keluar) {
    if (isEmptyStack(S)) return false;
    adrRiwayat p = S.top;
    keluar = p->info;
    S.top = p->next;
    delete p;
    return true;
}

bool peek(const StackRiwayat &S, Riwayat &atas) {
    if (isEmptyStack(S)) return false;
    atas = S.top->info;
    return true;
}

int jumlahStack(const StackRiwayat &S) {
    int n = 0;
    for (adrRiwayat p = S.top; p != NULL; p = p->next) n++;
    return n;
}

void tampilStack(const StackRiwayat &S) {
    if (isEmptyStack(S)) {
        pesanInfo("Belum ada riwayat transaksi.");
        return;
    }
    printGaris('-', 92);
    cout << left
         << setw(6)  << "No"
         << setw(10) << "Jenis"
         << setw(9)  << "ID"
         << setw(8)  << "Kode"
         << setw(18) << "Waktu"
         << "Keterangan\n";
    printGaris('-', 92);
    for (adrRiwayat p = S.top; p != NULL; p = p->next) {
        cout << left
             << setw(6)  << p->info.noTransaksi
             << setw(10) << p->info.jenis
             << setw(9)  << p->info.idAnggota
             << setw(8)  << p->info.kodeBuku
             << setw(18) << p->info.waktu
             << potong(p->info.keterangan, 40)
             << "\n";
    }
    printGaris('-', 92);
    cout << "Total: " << jumlahStack(S) << " transaksi (urutan terbaru -> terlama / top -> bottom)\n";
}

void tampilDetailRiwayat(const Riwayat &r) {
    printGaris('-', 45);
    cout << "  No. Transaksi  : " << r.noTransaksi << "\n";
    cout << "  Jenis          : " << r.jenis << "\n";
    cout << "  ID Anggota     : " << r.idAnggota << "\n";
    cout << "  Kode Buku      : " << r.kodeBuku << "\n";
    cout << "  Waktu          : " << r.waktu << "\n";
    cout << "  Keterangan     : " << r.keterangan << "\n";
    printGaris('-', 45);
}

void dealokasiStack(StackRiwayat &S) {
    Riwayat tmp;
    while (pop(S, tmp)) {}
}
