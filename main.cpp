#include <iostream>
#include <string>

#include "utils.h"
#include "buku.h"
#include "anggota.h"
#include "antrean.h"
#include "peminjaman.h"
#include "riwayat.h"

using namespace std;

struct Perpustakaan {
    TreeBuku     buku;
    ListAnggota  anggota;
    QueuePinjam  antrean;
    ListPinjaman pinjaman;
    StackRiwayat riwayat;
};

static void tambahBukuContoh(TreeBuku &T, const string &kode, const string &judul,
                             const string &penulis, const string &kategori, int tahun, int stok) {
    Buku b;
    b.kode = kode; b.judul = judul; b.penulis = penulis; b.kategori = kategori;
    b.tahun = tahun; b.stokTotal = stok; b.stokTersedia = stok;
    insertBuku(T, b);
}

static void tambahAnggotaContoh(ListAnggota &L, const string &id, const string &nama,
                                const string &jenis, const string &telp) {
    Anggota a;
    a.id = id; a.nama = nama; a.jenis = jenis; a.telp = telp; a.jumlahPinjam = 0;
    insertAnggota(L, a);
}

static void isiDataContoh(Perpustakaan &P) {
    tambahBukuContoh(P.buku, "B004", "Laskar Pelangi", "Andrea Hirata", "Novel", 2005, 5);
    tambahBukuContoh(P.buku, "B002", "Struktur Data dengan C++", "Rinaldi Munir", "Pendidikan", 2016, 3);
    tambahBukuContoh(P.buku, "B006", "Bumi Manusia", "Pramoedya A. Toer", "Novel", 1980, 2);
    tambahBukuContoh(P.buku, "B001", "Algoritma dan Pemrograman", "Rinaldi Munir", "Pendidikan", 2011, 4);
    tambahBukuContoh(P.buku, "B003", "Filosofi Teras", "Henry Manampiring", "Self-Help", 2018, 3);
    tambahBukuContoh(P.buku, "B005", "Atomic Habits", "James Clear", "Self-Help", 2018, 1);
    tambahBukuContoh(P.buku, "B007", "Sapiens", "Yuval Noah Harari", "Sejarah", 2011, 2);

    tambahAnggotaContoh(P.anggota, "M001", "Budi Santoso", "Mahasiswa", "081234567890");
    tambahAnggotaContoh(P.anggota, "M002", "Siti Aminah", "Mahasiswa", "082198765432");
    tambahAnggotaContoh(P.anggota, "D001", "Dr. Andi Wijaya", "Dosen", "081311112222");
    tambahAnggotaContoh(P.anggota, "U001", "Rina Kartika", "Umum", "085677778888");
}

static void tambahBukuBaru(Perpustakaan &P) {
    printJudul("TAMBAH BUKU");
    Buku b;
    b.kode = inputKode("Kode buku (contoh B008)  : ");
    if (cariBuku(P.buku, b.kode) != NULL) {
        pesanError("Kode buku " + b.kode + " sudah terdaftar. Gunakan kode lain.");
        return;
    }
    b.judul    = inputString("Judul                    : ", 60);
    b.penulis  = inputString("Penulis                  : ", 40);
    b.kategori = inputString("Kategori                 : ", 25);
    b.tahun    = inputInt("Tahun terbit             : ", 1000, tahunSekarang());
    b.stokTotal    = inputInt("Jumlah stok (1-1000)     : ", 1, 1000);
    b.stokTersedia = b.stokTotal;

    if (insertBuku(P.buku, b)) {
        pesanInfo("Buku \"" + b.judul + "\" berhasil ditambahkan.");
    } else {
        pesanError("Gagal menambahkan buku (kode duplikat).");
    }
}

static void detailBuku(Perpustakaan &P) {
    printJudul("DETAIL BUKU");
    if (isEmptyBuku(P.buku)) {
        pesanInfo("Belum ada data buku.");
        return;
    }
    string kode = inputKode("Masukkan kode buku: ");
    adrBuku b = cariBuku(P.buku, kode);
    if (b == NULL) {
        pesanError("Buku dengan kode " + kode + " tidak ditemukan.");
        return;
    }
    tampilDetailBuku(b->info);
}

static void ubahBuku(Perpustakaan &P) {
    printJudul("UBAH DATA BUKU");
    if (isEmptyBuku(P.buku)) {
        pesanInfo("Belum ada data buku untuk diubah.");
        return;
    }
    string kode = inputKode("Masukkan kode buku yang akan diubah: ");
    adrBuku b = cariBuku(P.buku, kode);
    if (b == NULL) {
        pesanError("Buku dengan kode " + kode + " tidak ditemukan.");
        return;
    }

    int pilih;
    do {
        cout << "\nData saat ini:\n";
        tampilDetailBuku(b->info);
        cout << "Atribut yang ingin diubah:\n"
             << "  1. Judul\n  2. Penulis\n  3. Kategori\n  4. Tahun Terbit\n  5. Stok Total\n"
             << "  0. Selesai\n"
             << "(Kode buku tidak dapat diubah karena menjadi kunci BST)\n";
        pilih = inputInt("Pilihan: ", 0, 5);

        switch (pilih) {
        case 1: b->info.judul    = inputString("Judul baru    : ", 60); pesanInfo("Judul diperbarui."); break;
        case 2: b->info.penulis  = inputString("Penulis baru  : ", 40); pesanInfo("Penulis diperbarui."); break;
        case 3: b->info.kategori = inputString("Kategori baru : ", 25); pesanInfo("Kategori diperbarui."); break;
        case 4: b->info.tahun    = inputInt("Tahun baru    : ", 1000, tahunSekarang()); pesanInfo("Tahun diperbarui."); break;
        case 5: {
            int dipinjam = b->info.stokTotal - b->info.stokTersedia;
            int minimal = dipinjam > 1 ? dipinjam : 1;
            cout << "  Sedang dipinjam " << dipinjam << " eksemplar, stok total minimal " << minimal << ".\n";
            int stokBaru = inputInt("Stok total baru: ", minimal, 1000);
            b->info.stokTotal    = stokBaru;
            b->info.stokTersedia = stokBaru - dipinjam;
            pesanInfo("Stok diperbarui.");
            break;
        }
        }
    } while (pilih != 0);
}

static void hapusDataBuku(Perpustakaan &P) {
    printJudul("HAPUS BUKU");
    if (isEmptyBuku(P.buku)) {
        pesanInfo("Belum ada data buku untuk dihapus.");
        return;
    }
    string kode = inputKode("Masukkan kode buku yang akan dihapus: ");
    adrBuku b = cariBuku(P.buku, kode);
    if (b == NULL) {
        pesanError("Buku dengan kode " + kode + " tidak ditemukan.");
        return;
    }
    tampilDetailBuku(b->info);

    if (b->info.stokTersedia < b->info.stokTotal) {
        pesanError("Buku tidak dapat dihapus karena masih ada eksemplar yang dipinjam.");
        return;
    }
    if (adaBukuDiQueue(P.antrean, kode)) {
        pesanError("Buku tidak dapat dihapus karena masih ada di antrean peminjaman.");
        return;
    }
    if (!konfirmasi("Yakin ingin menghapus buku ini?")) {
        pesanInfo("Penghapusan dibatalkan.");
        return;
    }
    string judul = b->info.judul;
    if (hapusBuku(P.buku, kode)) {
        pesanInfo("Buku [" + kode + "] \"" + judul + "\" berhasil dihapus dari BST.");
    } else {
        pesanError("Gagal menghapus buku.");
    }
}

static void cariDataBuku(Perpustakaan &P) {
    printJudul("CARI BUKU");
    if (isEmptyBuku(P.buku)) {
        pesanInfo("Belum ada data buku untuk dicari.");
        return;
    }
    cout << "Cari berdasarkan:\n"
         << "  1. Kode Buku   (Binary Search Tree search)\n"
         << "  2. Judul       (traversal in-order + pencocokan kata)\n"
         << "  3. Penulis     (traversal in-order + pencocokan kata)\n"
         << "  4. Kategori    (traversal in-order + pencocokan kata)\n"
         << "  0. Kembali\n";
    int pilih = inputInt("Pilihan: ", 0, 4);
    if (pilih == 0) return;

    if (pilih == 1) {
        string kode = inputKode("Kode buku: ");
        int langkah = 0;
        adrBuku b = cariBuku(P.buku, kode, &langkah);
        if (b == NULL) {
            pesanError("Buku dengan kode " + kode + " tidak ditemukan (" +
                       to_string(langkah) + " node diperiksa).");
        } else {
            cout << "Ditemukan setelah memeriksa " << langkah << " node BST:\n";
            tampilDetailBuku(b->info);
        }
        return;
    }

    string label = (pilih == 2) ? "Judul" : (pilih == 3) ? "Penulis" : "Kategori";
    string kunci = inputString("Kata kunci " + label + ": ", 60);
    int hasil = cariBukuAtribut(P.buku, pilih - 1, kunci);
    if (hasil == 0) pesanError("Tidak ada buku dengan " + label + " yang mengandung \"" + kunci + "\".");
    else            cout << hasil << " buku ditemukan.\n";
}

static void menuBuku(Perpustakaan &P) {
    int pilih;
    do {
        printJudul("KELOLA DATA BUKU (BST)");
        cout << "  1. Tambah Buku\n"
             << "  2. Tampilkan Semua Buku\n"
             << "  3. Lihat Detail Buku\n"
             << "  4. Ubah Data Buku\n"
             << "  5. Hapus Buku\n"
             << "  6. Cari Buku\n"
             << "  7. Tampilkan Struktur Pohon BST\n"
             << "  0. Kembali ke Menu Utama\n";
        pilih = inputInt("Pilihan: ", 0, 7);
        switch (pilih) {
        case 1: tambahBukuBaru(P); break;
        case 2: printJudul("DAFTAR SEMUA BUKU"); tampilSemuaBuku(P.buku); break;
        case 3: detailBuku(P); break;
        case 4: ubahBuku(P); break;
        case 5: hapusDataBuku(P); break;
        case 6: cariDataBuku(P); break;
        case 7: printJudul("STRUKTUR POHON BST BUKU"); tampilStrukturBST(P.buku); break;
        }
        if (pilih != 0) pause();
    } while (pilih != 0);
}

static string pilihJenisAnggota() {
    cout << "Jenis keanggotaan: 1. Mahasiswa  2. Dosen  3. Umum\n";
    int j = inputInt("Pilih jenis (1-3): ", 1, 3);
    if (j == 1) return "Mahasiswa";
    if (j == 2) return "Dosen";
    return "Umum";
}

static void tambahAnggotaBaru(Perpustakaan &P) {
    printJudul("TAMBAH ANGGOTA");
    Anggota a;
    a.id = inputKode("ID anggota (contoh M003) : ");
    if (cariAnggota(P.anggota, a.id) != NULL) {
        pesanError("ID anggota " + a.id + " sudah terdaftar. Gunakan ID lain.");
        return;
    }
    a.nama  = inputString("Nama lengkap             : ", 50);
    a.jenis = pilihJenisAnggota();
    a.telp  = inputTelp("No. telepon              : ");
    a.jumlahPinjam = 0;

    if (insertAnggota(P.anggota, a)) pesanInfo("Anggota \"" + a.nama + "\" berhasil didaftarkan.");
    else                             pesanError("Gagal menambahkan anggota (ID duplikat).");
}

static void detailAnggota(Perpustakaan &P) {
    printJudul("DETAIL ANGGOTA");
    if (isEmptyAnggota(P.anggota)) {
        pesanInfo("Belum ada data anggota.");
        return;
    }
    string id = inputKode("Masukkan ID anggota: ");
    adrAnggota a = cariAnggota(P.anggota, id);
    if (a == NULL) {
        pesanError("Anggota dengan ID " + id + " tidak ditemukan.");
        return;
    }
    tampilDetailAnggota(a->info);
    cout << "Buku yang sedang dipinjam:\n";
    if (tampilPinjamanAnggota(P.pinjaman, id, P.buku) == 0) cout << "  (tidak ada)\n";
}

static void ubahAnggota(Perpustakaan &P) {
    printJudul("UBAH DATA ANGGOTA");
    if (isEmptyAnggota(P.anggota)) {
        pesanInfo("Belum ada data anggota untuk diubah.");
        return;
    }
    string id = inputKode("Masukkan ID anggota yang akan diubah: ");
    adrAnggota a = cariAnggota(P.anggota, id);
    if (a == NULL) {
        pesanError("Anggota dengan ID " + id + " tidak ditemukan.");
        return;
    }

    int pilih;
    do {
        cout << "\nData saat ini:\n";
        tampilDetailAnggota(a->info);
        cout << "Atribut yang ingin diubah:\n"
             << "  1. Nama\n  2. Jenis Keanggotaan\n  3. No. Telepon\n  0. Selesai\n"
             << "(ID tidak dapat diubah karena menjadi kunci urutan list)\n";
        pilih = inputInt("Pilihan: ", 0, 3);
        switch (pilih) {
        case 1: a->info.nama  = inputString("Nama baru : ", 50); pesanInfo("Nama diperbarui."); break;
        case 2: a->info.jenis = pilihJenisAnggota();             pesanInfo("Jenis diperbarui."); break;
        case 3: a->info.telp  = inputTelp("Telepon baru : ");    pesanInfo("Telepon diperbarui."); break;
        }
    } while (pilih != 0);
}

static void hapusDataAnggota(Perpustakaan &P) {
    printJudul("HAPUS ANGGOTA");
    if (isEmptyAnggota(P.anggota)) {
        pesanInfo("Belum ada data anggota untuk dihapus.");
        return;
    }
    string id = inputKode("Masukkan ID anggota yang akan dihapus: ");
    adrAnggota a = cariAnggota(P.anggota, id);
    if (a == NULL) {
        pesanError("Anggota dengan ID " + id + " tidak ditemukan.");
        return;
    }
    tampilDetailAnggota(a->info);

    if (a->info.jumlahPinjam > 0) {
        pesanError("Anggota tidak dapat dihapus karena masih meminjam buku.");
        return;
    }
    if (adaAnggotaDiQueue(P.antrean, id)) {
        pesanError("Anggota tidak dapat dihapus karena masih ada di antrean peminjaman.");
        return;
    }
    if (!konfirmasi("Yakin ingin menghapus anggota ini?")) {
        pesanInfo("Penghapusan dibatalkan.");
        return;
    }
    string nama = a->info.nama;
    if (hapusAnggota(P.anggota, id)) pesanInfo("Anggota [" + id + "] " + nama + " berhasil dihapus.");
    else                             pesanError("Gagal menghapus anggota.");
}

static void cariDataAnggota(Perpustakaan &P) {
    printJudul("CARI ANGGOTA");
    if (isEmptyAnggota(P.anggota)) {
        pesanInfo("Belum ada data anggota untuk dicari.");
        return;
    }
    cout << "Cari berdasarkan (Sequential Search):\n"
         << "  1. ID Anggota\n  2. Nama\n  3. Jenis Keanggotaan\n  0. Kembali\n";
    int pilih = inputInt("Pilihan: ", 0, 3);
    if (pilih == 0) return;

    if (pilih == 1) {
        string id = inputKode("ID anggota: ");
        adrAnggota a = cariAnggota(P.anggota, id);
        if (a == NULL) pesanError("Anggota dengan ID " + id + " tidak ditemukan.");
        else           tampilDetailAnggota(a->info);
        return;
    }

    int hasil;
    string kunci;
    if (pilih == 2) {
        kunci = inputString("Kata kunci nama: ", 50);
        hasil = cariAnggotaAtribut(P.anggota, 1, kunci);
    } else {
        kunci = pilihJenisAnggota();
        hasil = cariAnggotaAtribut(P.anggota, 2, kunci);
    }
    if (hasil == 0) pesanError("Tidak ada anggota yang cocok dengan \"" + kunci + "\".");
    else            cout << hasil << " anggota ditemukan.\n";
}

static void menuAnggota(Perpustakaan &P) {
    int pilih;
    do {
        printJudul("KELOLA DATA ANGGOTA (SINGLY LINKED LIST)");
        cout << "  1. Tambah Anggota\n"
             << "  2. Tampilkan Semua Anggota\n"
             << "  3. Lihat Detail Anggota\n"
             << "  4. Ubah Data Anggota\n"
             << "  5. Hapus Anggota\n"
             << "  6. Cari Anggota\n"
             << "  0. Kembali ke Menu Utama\n";
        pilih = inputInt("Pilihan: ", 0, 6);
        switch (pilih) {
        case 1: tambahAnggotaBaru(P); break;
        case 2: printJudul("DAFTAR SEMUA ANGGOTA"); tampilSemuaAnggota(P.anggota); break;
        case 3: detailAnggota(P); break;
        case 4: ubahAnggota(P); break;
        case 5: hapusDataAnggota(P); break;
        case 6: cariDataAnggota(P); break;
        }
        if (pilih != 0) pause();
    } while (pilih != 0);
}

static void ajukanPeminjaman(Perpustakaan &P) {
    printJudul("AJUKAN PEMINJAMAN (ENQUEUE)");
    if (isEmptyAnggota(P.anggota)) { pesanError("Belum ada anggota terdaftar."); return; }
    if (isEmptyBuku(P.buku))       { pesanError("Belum ada buku terdaftar.");    return; }

    string id = inputKode("ID anggota : ");
    adrAnggota a = cariAnggota(P.anggota, id);
    if (a == NULL) { pesanError("Anggota dengan ID " + id + " tidak ditemukan."); return; }

    string kode = inputKode("Kode buku  : ");
    adrBuku b = cariBuku(P.buku, kode);
    if (b == NULL) { pesanError("Buku dengan kode " + kode + " tidak ditemukan."); return; }

    if (cariPinjaman(P.pinjaman, id, kode) != NULL) {
        pesanError(a->info.nama + " masih meminjam buku ini.");
        return;
    }
    if (adaPermintaanSama(P.antrean, id, kode)) {
        pesanError("Permintaan yang sama sudah ada di antrean.");
        return;
    }
    if (b->info.stokTersedia == 0) {
        pesanInfo("Stok buku saat ini habis. Permintaan tetap dimasukkan ke antrean.");
    }

    int no = enqueue(P.antrean, id, kode);
    cout << "  [i] Permintaan " << a->info.nama << " untuk \"" << b->info.judul
         << "\" masuk antrean dengan nomor " << no << " (posisi ke-" << jumlahQueue(P.antrean) << ").\n";
}

static bool prosesSatuAntrean(Perpustakaan &P) {
    Permintaan req;
    if (!dequeue(P.antrean, req)) return false;

    adrAnggota a = cariAnggota(P.anggota, req.idAnggota);
    adrBuku    b = cariBuku(P.buku, req.kodeBuku);

    string alasan = "";
    if (a == NULL)                                   alasan = "Anggota sudah tidak terdaftar";
    else if (b == NULL)                              alasan = "Buku sudah tidak terdaftar";
    else if (b->info.stokTersedia <= 0)              alasan = "Stok buku habis";
    else if (a->info.jumlahPinjam >= MAKS_PINJAM)    alasan = "Batas pinjam (" + to_string(MAKS_PINJAM) + " buku) tercapai";
    else if (cariPinjaman(P.pinjaman, req.idAnggota, req.kodeBuku) != NULL)
                                                     alasan = "Masih meminjam buku yang sama";

    cout << "\nAntrean no. " << req.noAntrean << " : " << req.idAnggota << " -> " << req.kodeBuku << "\n";
    if (alasan.empty()) {
        b->info.stokTersedia--;
        a->info.jumlahPinjam++;
        int noPjm = insertPinjaman(P.pinjaman, req.idAnggota, req.kodeBuku);
        push(P.riwayat, "PINJAM", req.idAnggota, req.kodeBuku, "Dipinjam: " + b->info.judul);
        cout << "  [v] DISETUJUI - \"" << b->info.judul << "\" dipinjam oleh " << a->info.nama
             << " (No. pinjam " << noPjm << ", sisa stok " << b->info.stokTersedia << ").\n";
    } else {
        push(P.riwayat, "DITOLAK", req.idAnggota, req.kodeBuku, alasan);
        cout << "  [x] DITOLAK - " << alasan << ".\n";
    }
    return true;
}

static void prosesAntrean(Perpustakaan &P, bool semua) {
    printJudul(semua ? "PROSES SELURUH ANTREAN" : "PROSES ANTREAN TERDEPAN (DEQUEUE)");
    if (isEmptyQueue(P.antrean)) {
        pesanInfo("Antrean peminjaman kosong, tidak ada yang diproses.");
        return;
    }
    if (!semua) {
        prosesSatuAntrean(P);
        return;
    }
    int n = 0;
    while (prosesSatuAntrean(P)) n++;
    cout << "\n" << n << " permintaan telah diproses.\n";
}

static void kembalikanBuku(Perpustakaan &P) {
    printJudul("PENGEMBALIAN BUKU");
    if (isEmptyPinjaman(P.pinjaman)) {
        pesanInfo("Tidak ada buku yang sedang dipinjam.");
        return;
    }
    string id = inputKode("ID anggota : ");
    adrAnggota a = cariAnggota(P.anggota, id);
    if (a == NULL) { pesanError("Anggota dengan ID " + id + " tidak ditemukan."); return; }

    cout << "Buku yang sedang dipinjam " << a->info.nama << ":\n";
    if (tampilPinjamanAnggota(P.pinjaman, id, P.buku) == 0) {
        pesanInfo("Anggota ini tidak sedang meminjam buku.");
        return;
    }

    string kode = inputKode("Kode buku yang dikembalikan: ");
    Pinjaman pj;
    if (!hapusPinjaman(P.pinjaman, id, kode, pj)) {
        pesanError("Data peminjaman " + id + " - " + kode + " tidak ditemukan.");
        return;
    }

    adrBuku b = cariBuku(P.buku, kode);
    string judul = (b != NULL) ? b->info.judul : kode;
    if (b != NULL) b->info.stokTersedia++;
    if (a->info.jumlahPinjam > 0) a->info.jumlahPinjam--;

    push(P.riwayat, "KEMBALI", id, kode, "Dikembalikan: " + judul);
    pesanInfo("\"" + judul + "\" berhasil dikembalikan oleh " + a->info.nama +
              " (dipinjam sejak " + pj.tanggalPinjam + ").");
}

static void menuPeminjaman(Perpustakaan &P) {
    int pilih;
    do {
        printJudul("PEMINJAMAN & PENGEMBALIAN (QUEUE)");
        cout << "  Antrean saat ini: " << jumlahQueue(P.antrean)
             << " | Peminjaman aktif: " << jumlahPinjaman(P.pinjaman) << "\n\n"
             << "  1. Ajukan Peminjaman (masuk antrean)\n"
             << "  2. Lihat Antrean Peminjaman\n"
             << "  3. Proses Antrean Terdepan\n"
             << "  4. Proses Seluruh Antrean\n"
             << "  5. Pengembalian Buku\n"
             << "  6. Lihat Peminjaman Aktif\n"
             << "  0. Kembali ke Menu Utama\n";
        pilih = inputInt("Pilihan: ", 0, 6);
        switch (pilih) {
        case 1: ajukanPeminjaman(P); break;
        case 2: printJudul("ANTREAN PEMINJAMAN"); tampilQueue(P.antrean, P.anggota, P.buku); break;
        case 3: prosesAntrean(P, false); break;
        case 4: prosesAntrean(P, true); break;
        case 5: kembalikanBuku(P); break;
        case 6: printJudul("PEMINJAMAN AKTIF"); tampilPinjaman(P.pinjaman, P.anggota, P.buku); break;
        }
        if (pilih != 0) pause();
    } while (pilih != 0);
}

static void menuRiwayat(Perpustakaan &P) {
    int pilih;
    do {
        printJudul("RIWAYAT TRANSAKSI (STACK)");
        cout << "  1. Tampilkan Semua Riwayat\n"
             << "  2. Lihat Transaksi Terakhir (Peek)\n"
             << "  3. Hapus Riwayat Terakhir (Pop)\n"
             << "  4. Kosongkan Seluruh Riwayat\n"
             << "  0. Kembali ke Menu Utama\n";
        pilih = inputInt("Pilihan: ", 0, 4);
        Riwayat r;
        switch (pilih) {
        case 1:
            printJudul("SEMUA RIWAYAT TRANSAKSI");
            tampilStack(P.riwayat);
            break;
        case 2:
            if (peek(P.riwayat, r)) { cout << "Transaksi paling akhir (top):\n"; tampilDetailRiwayat(r); }
            else pesanInfo("Belum ada riwayat transaksi.");
            break;
        case 3:
            if (isEmptyStack(P.riwayat)) { pesanInfo("Belum ada riwayat transaksi."); break; }
            peek(P.riwayat, r);
            tampilDetailRiwayat(r);
            if (konfirmasi("Hapus riwayat di atas?") && pop(P.riwayat, r))
                pesanInfo("Riwayat transaksi no. " + to_string(r.noTransaksi) + " berhasil dihapus (pop).");
            else
                pesanInfo("Penghapusan dibatalkan.");
            break;
        case 4:
            if (isEmptyStack(P.riwayat)) { pesanInfo("Riwayat sudah kosong."); break; }
            if (konfirmasi("Yakin mengosongkan " + to_string(jumlahStack(P.riwayat)) + " riwayat?")) {
                dealokasiStack(P.riwayat);
                pesanInfo("Seluruh riwayat berhasil dikosongkan.");
            } else {
                pesanInfo("Dibatalkan.");
            }
            break;
        }
        if (pilih != 0) pause();
    } while (pilih != 0);
}

static void tampilRingkasan(const Perpustakaan &P) {
    cout << "  Buku: " << jumlahBuku(P.buku)
         << " judul | Anggota: " << jumlahAnggota(P.anggota)
         << " | Antrean: " << jumlahQueue(P.antrean)
         << " | Dipinjam: " << jumlahPinjaman(P.pinjaman) << "\n";
    printGaris('-', 60);
}

int main() {
    Perpustakaan P;
    createTreeBuku(P.buku);
    createListAnggota(P.anggota);
    createQueue(P.antrean);
    createListPinjaman(P.pinjaman);
    createStack(P.riwayat);

    printJudul("SELAMAT DATANG DI HAPPY LIBRARY");
    if (konfirmasi("Muat data contoh (7 buku & 4 anggota) untuk demo?")) {
        isiDataContoh(P);
        pesanInfo("Data contoh berhasil dimuat.");
    }

    int pilih;
    do {
        printJudul("HAPPY LIBRARY - MENU UTAMA");
        tampilRingkasan(P);
        cout << "  1. Kelola Data Buku\n"
             << "  2. Kelola Data Anggota\n"
             << "  3. Peminjaman & Pengembalian\n"
             << "  4. Riwayat Transaksi\n"
             << "  0. Keluar\n";
        pilih = inputInt("Pilihan: ", 0, 4);
        switch (pilih) {
        case 1: menuBuku(P); break;
        case 2: menuAnggota(P); break;
        case 3: menuPeminjaman(P); break;
        case 4: menuRiwayat(P); break;
        case 0:
            if (!konfirmasi("Yakin ingin keluar dari program?")) pilih = -1;
            break;
        }
    } while (pilih != 0);

    dealokasiTreeBuku(P.buku);
    dealokasiListAnggota(P.anggota);
    dealokasiQueue(P.antrean);
    dealokasiListPinjaman(P.pinjaman);
    dealokasiStack(P.riwayat);

    printJudul("Terima kasih telah menggunakan Happy Library!");
    return 0;
}
