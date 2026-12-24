#include "relasi2.h"

adr_child3 cari_buku(List_parent3 L, string id_buku){
    for (adr_parent3 R = L.first; R != nullptr; R = R->next){
        for (adr_child3 B = R->child.first; B != nullptr; B = B->next){
            if (B->info.id == id_buku) return B;
        }
    }
    return nullptr;
}

adr_parent3 cari_rak_buku(List_parent3 L, adr_child3 buku){
    for (adr_parent3 R = L.first; R != nullptr; R = R->next){
        for (adr_child3 B = R->child.first; B != nullptr; B = B->next){
            if (B == buku) return R;
        }
    }
    return nullptr;
}

string pinjam_buku(adr_parent2 anggota, adr_child3 buku, string id_pinjam, int hari){
    if (anggota == nullptr) return "Anggota tidak ditemukan";
    if (buku == nullptr) return "Buku tidak ditemukan";

    int aktif = 0;
    for (adr_child2 P = anggota->child.first; P != nullptr; P = P->next){
        if (P->info.id == id_pinjam) return "ID peminjaman sudah dipakai";
        if (!P->info.sudah_kembali) aktif++;
    }
    if (aktif >= BATAS_PINJAM) return "Batas pinjam tercapai";
    if (buku->info.stok <= 0) return "Stok buku habis";

    adr_child2 P = alokasi_child2({id_pinjam, hari, false});
    P->buku = buku;
    insert_last_child2(anggota->child, P);
    buku->info.stok--;
    return "";
}

int kembalikan_buku(adr_parent2 anggota, string id_pinjam, int hari){
    if (anggota == nullptr) return -1;

    adr_child2 P = anggota->child.first;
    while (P != nullptr && P->info.id != id_pinjam) P = P->next;
    if (P == nullptr || P->info.sudah_kembali || hari < P->info.hari_pinjam) return -1;

    P->info.sudah_kembali = true;
    P->buku->info.stok++;
    int telat = hari - P->info.hari_pinjam - LAMA_PINJAM;
    return telat > 0 ? telat * DENDA_PER_HARI : 0;
}

void hapus_anggota(List_parent2 &L, adr_parent2 &anggota){
    if (anggota == nullptr) return;
    if (anggota == L.first) {
        delete_first_parent2(L, anggota);
    } else {
        adr_parent2 prec = L.first;
        while (prec != nullptr && prec->next != anggota) prec = prec->next;
        delete_after_parent2(L, prec, anggota);  // anggota jadi nullptr kalau tidak ada di L
    }
    if (anggota == nullptr) return;

    while (anggota->child.first != nullptr){
        adr_child2 P = anggota->child.first;
        if (!P->info.sudah_kembali) P->buku->info.stok++;
        delete_child2(anggota->child, P);
        delete P;
    }
    dealokasi_parent2(anggota);
}
