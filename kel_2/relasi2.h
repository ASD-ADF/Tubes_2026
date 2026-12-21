#ifndef RELASI2_H_INCLUDED
#define RELASI2_H_INCLUDED

#include "parent2.h"
#include "child2.h"
#include "../kel_3/parent3.h"

#include <iostream>
using namespace std;

// Relasinya 1-N (Anggota punya Peminjaman, Peminjaman menunjuk Buku).
// Dua tipe ini disisakan hanya karena dipakai main.cpp dan menu2.
typedef struct elm_rel2 *adr_rel2;
struct List_rel2{
};

const int BATAS_PINJAM = 3;       // buku yang belum kembali per anggota
const int LAMA_PINJAM = 7;        // hari
const int DENDA_PER_HARI = 1000;  // rupiah

// Buku ada di list child tiap rak (kel_3), jadi dicari lintas rak.
adr_child3 cari_buku(List_parent3 L, string id_buku);
// Rak yang masih memuat node buku ini, nullptr kalau relasi sudah terputus.
adr_parent3 cari_rak_buku(List_parent3 L, adr_child3 buku);

// Mengembalikan "" kalau berhasil, atau alasan kalau ditolak.
string pinjam_buku(adr_parent2 anggota, adr_child3 buku, string id_pinjam, int hari);

// Mengembalikan denda dalam rupiah, atau -1 kalau ditolak.
int kembalikan_buku(adr_parent2 anggota, string id_pinjam, int hari);

// Memulihkan stok buku yang belum kembali, lalu menghapus anggota dan peminjamannya.
void hapus_anggota(List_parent2 &L, adr_parent2 &anggota);

#endif // RELASI2_H_INCLUDED
