#include "anggota.h"
#include "utils.h"

#include <iostream>
#include <iomanip>

void createListAnggota(ListAnggota &L) {
    L.first = NULL;
}

bool isEmptyAnggota(const ListAnggota &L) {
    return L.first == NULL;
}

adrAnggota alokasiAnggota(const Anggota &a) {
    adrAnggota p = new ElmAnggota;
    p->info = a;
    p->next = NULL;
    return p;
}

void dealokasiListAnggota(ListAnggota &L) {
    while (L.first != NULL) {
        adrAnggota p = L.first;
        L.first = p->next;
        delete p;
    }
}

bool insertAnggota(ListAnggota &L, const Anggota &a) {
    if (cariAnggota(L, a.id) != NULL) return false;

    adrAnggota p = alokasiAnggota(a);

    if (L.first == NULL || a.id < L.first->info.id) {
        p->next = L.first;
        L.first = p;
    } else {
        adrAnggota prec = L.first;
        while (prec->next != NULL && prec->next->info.id < a.id) {
            prec = prec->next;
        }
        p->next = prec->next;
        prec->next = p;
    }
    return true;
}

adrAnggota cariAnggota(const ListAnggota &L, const string &id) {
    adrAnggota p = L.first;
    while (p != NULL) {
        if (p->info.id == id) return p;
        if (p->info.id > id) return NULL;
        p = p->next;
    }
    return NULL;
}

bool hapusAnggota(ListAnggota &L, const string &id) {
    if (L.first == NULL) return false;

    adrAnggota p;
    if (L.first->info.id == id) {
        p = L.first;
        L.first = p->next;
    } else {
        adrAnggota prec = L.first;
        while (prec->next != NULL && prec->next->info.id != id) {
            prec = prec->next;
        }
        if (prec->next == NULL) return false;
        p = prec->next;
        prec->next = p->next;
    }
    p->next = NULL;
    delete p;
    return true;
}

static void headerTabel() {
    printGaris('-', 80);
    cout << left
         << setw(5)  << "No"
         << setw(10) << "ID"
         << setw(28) << "Nama"
         << setw(12) << "Jenis"
         << setw(17) << "No. Telepon"
         << setw(8)  << "Pinjam"
         << "\n";
    printGaris('-', 80);
}

static void barisTabel(int no, const Anggota &a) {
    cout << left
         << setw(5)  << no
         << setw(10) << a.id
         << setw(28) << potong(a.nama, 26)
         << setw(12) << a.jenis
         << setw(17) << a.telp
         << a.jumlahPinjam << "/" << MAKS_PINJAM
         << "\n";
}

void tampilDetailAnggota(const Anggota &a) {
    printGaris('-', 45);
    cout << "  ID Anggota     : " << a.id << "\n";
    cout << "  Nama           : " << a.nama << "\n";
    cout << "  Jenis          : " << a.jenis << "\n";
    cout << "  No. Telepon    : " << a.telp << "\n";
    cout << "  Buku Dipinjam  : " << a.jumlahPinjam << " dari maks. " << MAKS_PINJAM << "\n";
    printGaris('-', 45);
}

void tampilSemuaAnggota(const ListAnggota &L) {
    if (isEmptyAnggota(L)) {
        pesanInfo("Belum ada data anggota terdaftar.");
        return;
    }
    headerTabel();
    int no = 0;
    for (adrAnggota p = L.first; p != NULL; p = p->next) {
        no++;
        barisTabel(no, p->info);
    }
    printGaris('-', 80);
    cout << "Total: " << no << " anggota (diurutkan berdasarkan ID)\n";
}

int cariAnggotaAtribut(const ListAnggota &L, int mode, const string &kunci) {
    int jumlah = 0;
    for (adrAnggota p = L.first; p != NULL; p = p->next) {
        bool cocok;
        if (mode == 1) cocok = containsIgnoreCase(p->info.nama, kunci);
        else           cocok = (toLower(p->info.jenis) == toLower(kunci));

        if (cocok) {
            if (jumlah == 0) headerTabel();
            jumlah++;
            barisTabel(jumlah, p->info);
        }
    }
    if (jumlah > 0) printGaris('-', 80);
    return jumlah;
}

int jumlahAnggota(const ListAnggota &L) {
    int n = 0;
    for (adrAnggota p = L.first; p != NULL; p = p->next) n++;
    return n;
}
