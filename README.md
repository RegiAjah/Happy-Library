# 📚 Happy Library

Sistem manajemen perpustakaan berbasis **Command Line Interface (CLI)** yang ditulis dengan **C++**.
Dibuat untuk Tugas Besar Praktikum Struktur Data — S1 Teknologi Informasi, Telkom University Kampus Jakarta.

## 👤 Identitas

| Nama | NIM | Kelas |

|Hammad Nabil Khairy|103062530056|25-02|

|Regi Alka Fauzan|103062530012|25-02|

|Fakhri Ahmad Danisywar|103062500095|25-02|

|Haudito Daniel Pardamean Lubis|103062530002|25-02|

|Fatih Ard Allesser|103062500203|25-02|

|Alden Ghaalib|103062500023|25-02|  

## 🧱 Struktur Data yang Digunakan

| No | Struktur Data | Dipakai untuk | Alasan pemilihan |
|----|---------------|---------------|------------------|
| 1 | **Binary Search Tree** | Katalog buku (key: kode buku) | Pencarian kode cepat (rata-rata O(log n)); traversal in-order langsung menghasilkan daftar terurut |
| 2 | **Singly Linked List** (terurut) | Data anggota (key: ID) | Data dinamis, insert/delete di awal/tengah/akhir tanpa menggeser elemen |
| 3 | **Queue** | Antrean permintaan peminjaman | Permintaan dilayani adil sesuai urutan datang (FIFO) |
| 4 | **Singly Linked List** | Daftar peminjaman aktif | Elemen dihapus saat buku dikembalikan dari posisi mana pun |
| 5 | **Stack** | Riwayat transaksi | Transaksi terbaru selalu di atas (LIFO): peek & pop transaksi terakhir |

## ✨ Fitur

- **Buku (BST)**: tambah, tampil semua (in-order), detail, ubah, hapus (3 kasus penghapusan node BST), cari berdasarkan kode (BST search + jumlah node yang diperiksa) / judul / penulis / kategori (traversal), visualisasi pohon BST.
- **Anggota (SLL)**: tambah (insert terurut), tampil semua, detail beserta buku yang dipinjam, ubah, hapus (first/after), cari berdasarkan ID / nama / jenis (sequential search).
- **Peminjaman (Queue)**: ajukan peminjaman (enqueue), lihat antrean, proses antrean terdepan / seluruh antrean (dequeue) dengan validasi stok & batas pinjam (maks. 3 buku), pengembalian buku, daftar peminjaman aktif.
- **Riwayat (Stack)**: tampil semua (top → bottom), peek, pop, kosongkan riwayat.
- **Validasi**: kode/ID unik, input angka (menolak huruf & di luar rentang), teks tidak boleh kosong, nomor telepon 8–15 digit, tahun terbit wajar, stok tidak boleh lebih kecil dari jumlah yang sedang dipinjam, buku/anggota tidak bisa dihapus jika masih dipinjam atau berada di antrean, penanganan data kosong, dan EOF tidak menyebabkan infinite loop.

## 📁 Struktur Berkas

```
├── main.cpp          # program utama & menu CLI
├── buku.h / .cpp     # ADT BST buku
├── anggota.h / .cpp  # ADT Singly Linked List anggota
├── antrean.h / .cpp  # ADT Queue antrean peminjaman
├── peminjaman.h/.cpp # ADT Singly Linked List peminjaman aktif
├── riwayat.h / .cpp  # ADT Stack riwayat transaksi
└── utils.h / .cpp    # validasi input & helper tampilan
```

## ▶️ Cara Kompilasi & Menjalankan

Membutuhkan compiler C++11 atau lebih baru (contoh: g++ / MinGW).

```bash
g++ -std=c++11 -Wall -o happy_library main.cpp buku.cpp anggota.cpp antrean.cpp peminjaman.cpp riwayat.cpp utils.cpp
```

Jalankan:

```bash
./happy_library        # Linux / macOS
happy_library.exe      # Windows
```

Saat program dimulai, pilih `y` untuk memuat data contoh (7 buku & 4 anggota) agar demo lebih cepat.
