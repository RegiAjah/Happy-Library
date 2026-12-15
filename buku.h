#ifndef BUKU_H
#define BUKU_H

#include <string>
using namespace std;

struct Buku {
    string kode;
    string judul;
    string penulis;
    string kategori;
    int    tahun;
    int    stokTotal;
    int    stokTersedia;
};

typedef struct NodeBuku *adrBuku;

struct NodeBuku {
    Buku    info;
    adrBuku left;
    adrBuku right;
};

struct TreeBuku {
    adrBuku root;
};

void    createTreeBuku(TreeBuku &T);
bool    isEmptyBuku(const TreeBuku &T);
adrBuku alokasiBuku(const Buku &b);
void    dealokasiTreeBuku(TreeBuku &T);

bool    insertBuku(TreeBuku &T, const Buku &b);
adrBuku cariBuku(const TreeBuku &T, const string &kode, int *langkah = NULL);
bool    hapusBuku(TreeBuku &T, const string &kode);

void    tampilDetailBuku(const Buku &b);
void    tampilSemuaBuku(const TreeBuku &T);
void    tampilStrukturBST(const TreeBuku &T);

int     cariBukuAtribut(const TreeBuku &T, int mode, const string &kunci);

int     jumlahBuku(const TreeBuku &T);
int     tinggiTree(const TreeBuku &T);

#endif
