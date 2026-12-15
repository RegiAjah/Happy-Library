#include "buku.h"
#include "utils.h"

#include <iostream>
#include <iomanip>


void createTreeBuku(TreeBuku &T) {
    T.root = NULL;
}

bool isEmptyBuku(const TreeBuku &T) {
    return T.root == NULL;
}

adrBuku alokasiBuku(const Buku &b) {
    adrBuku p = new NodeBuku;
    p->info  = b;
    p->left  = NULL;
    p->right = NULL;
    return p;
}

static void dealokasiRek(adrBuku p) {
    if (p != NULL) {
        dealokasiRek(p->left);
        dealokasiRek(p->right);
        delete p;
    }
}

void dealokasiTreeBuku(TreeBuku &T) {
    dealokasiRek(T.root);
    T.root = NULL;
}


bool insertBuku(TreeBuku &T, const Buku &b) {
    if (T.root == NULL) {
        T.root = alokasiBuku(b);
        return true;
    }

    adrBuku p = T.root;
    while (true) {
        if (b.kode == p->info.kode) {
            return false;                       // kode sudah ada (duplikat)
        } else if (b.kode < p->info.kode) {
            if (p->left == NULL) {
                p->left = alokasiBuku(b);
                return true;
            }
            p = p->left;
        } else {
            if (p->right == NULL) {
                p->right = alokasiBuku(b);
                return true;
            }
            p = p->right;
        }
    }
}


adrBuku cariBuku(const TreeBuku &T, const string &kode, int *langkah) {
    adrBuku p = T.root;
    int n = 0;
    while (p != NULL) {
        n++;
        if (kode == p->info.kode) break;
        if (kode < p->info.kode) p = p->left;
        else                     p = p->right;
    }
    if (langkah != NULL) *langkah = n;
    return p;
}


static adrBuku hapusRek(adrBuku p, const string &kode, bool &ditemukan) {
    if (p == NULL) return NULL;

    if (kode < p->info.kode) {
        p->left = hapusRek(p->left, kode, ditemukan);
    } else if (kode > p->info.kode) {
        p->right = hapusRek(p->right, kode, ditemukan);
    } else {
        ditemukan = true;
        if (p->left == NULL) {
            adrBuku kanan = p->right;
            delete p;
            return kanan;
        }
        if (p->right == NULL) {
            adrBuku kiri = p->left;
            delete p;
            return kiri;
        }
        adrBuku succ = p->right;
        while (succ->left != NULL) succ = succ->left;
        p->info = succ->info;
        string kodeSucc = succ->info.kode;
        bool dummy = false;
        p->right = hapusRek(p->right, kodeSucc, dummy);
    }
    return p;
}

bool hapusBuku(TreeBuku &T, const string &kode) {
    bool ditemukan = false;
    T.root = hapusRek(T.root, kode, ditemukan);
    return ditemukan;
}


static void headerTabel() {
    printGaris('-', 98);
    cout << left
         << setw(5)  << "No"
         << setw(9)  << "Kode"
         << setw(29) << "Judul"
         << setw(21) << "Penulis"
         << setw(15) << "Kategori"
         << setw(7)  << "Tahun"
         << setw(12) << "Stok"
         << "\n";
    printGaris('-', 98);
}

static void barisTabel(int no, const Buku &b) {
    cout << left
         << setw(5)  << no
         << setw(9)  << b.kode
         << setw(29) << potong(b.judul, 27)
         << setw(21) << potong(b.penulis, 19)
         << setw(15) << potong(b.kategori, 13)
         << setw(7)  << b.tahun
         << b.stokTersedia << "/" << b.stokTotal
         << "\n";
}

void tampilDetailBuku(const Buku &b) {
    printGaris('-', 45);
    cout << "  Kode Buku      : " << b.kode << "\n";
    cout << "  Judul          : " << b.judul << "\n";
    cout << "  Penulis        : " << b.penulis << "\n";
    cout << "  Kategori       : " << b.kategori << "\n";
    cout << "  Tahun Terbit   : " << b.tahun << "\n";
    cout << "  Stok Total     : " << b.stokTotal << "\n";
    cout << "  Stok Tersedia  : " << b.stokTersedia << "\n";
    cout << "  Sedang Dipinjam: " << (b.stokTotal - b.stokTersedia) << "\n";
    printGaris('-', 45);
}

static void inorderTampil(adrBuku p, int &no) {
    if (p != NULL) {
        inorderTampil(p->left, no);
        no++;
        barisTabel(no, p->info);
        inorderTampil(p->right, no);
    }
}

void tampilSemuaBuku(const TreeBuku &T) {
    if (isEmptyBuku(T)) {
        pesanInfo("Belum ada data buku di perpustakaan.");
        return;
    }
    headerTabel();
    int no = 0;
    inorderTampil(T.root, no);
    printGaris('-', 98);
    cout << "Total: " << no << " judul buku (diurutkan berdasarkan kode, Stok = tersedia/total)\n";
}

static void tampilPohonRek(adrBuku p, int level) {
    if (p != NULL) {
        tampilPohonRek(p->right, level + 1);
        cout << string(level * 8, ' ') << "[" << p->info.kode << "]\n";
        tampilPohonRek(p->left, level + 1);
    }
}

void tampilStrukturBST(const TreeBuku &T) {
    if (isEmptyBuku(T)) {
        pesanInfo("Pohon masih kosong.");
        return;
    }
    cout << "(Root di paling kiri, anak kanan di atas, anak kiri di bawah)\n\n";
    tampilPohonRek(T.root, 0);
    cout << "\nJumlah node: " << jumlahBuku(T) << " | Tinggi pohon: " << tinggiTree(T) << "\n";
}


static void cariAtributRek(adrBuku p, int mode, const string &kunci, int &jumlah) {
    if (p == NULL) return;
    cariAtributRek(p->left, mode, kunci, jumlah);

    const string *target = &p->info.judul;
    if (mode == 2) target = &p->info.penulis;
    else if (mode == 3) target = &p->info.kategori;

    if (containsIgnoreCase(*target, kunci)) {
        if (jumlah == 0) headerTabel();
        jumlah++;
        barisTabel(jumlah, p->info);
    }

    cariAtributRek(p->right, mode, kunci, jumlah);
}

int cariBukuAtribut(const TreeBuku &T, int mode, const string &kunci) {
    int jumlah = 0;
    cariAtributRek(T.root, mode, kunci, jumlah);
    if (jumlah > 0) printGaris('-', 98);
    return jumlah;
}

static int hitungRek(adrBuku p) {
    if (p == NULL) return 0;
    return 1 + hitungRek(p->left) + hitungRek(p->right);
}

int jumlahBuku(const TreeBuku &T) {
    return hitungRek(T.root);
}

static int tinggiRek(adrBuku p) {
    if (p == NULL) return 0;
    int kiri  = tinggiRek(p->left);
    int kanan = tinggiRek(p->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

int tinggiTree(const TreeBuku &T) {
    return tinggiRek(T.root);
}
