// Tes mandiri, tidak masuk project Code::Blocks (punya main sendiri).
// g++ test_integrasi/test_sirkulasi.cpp tipe_data.cpp kel_2/parent2.cpp kel_2/child2.cpp kel_2/relasi2.cpp kel_3/parent3.cpp kel_3/child3.cpp -o test
#include <cassert>
#include "../kel_2/relasi2.h"

int main(){
    List_parent2 L;
    create_list_parent2(L);
    adr_parent2 A = alokasi_parent2({"A1", "Ani", "Bandung"});
    adr_parent2 B = alokasi_parent2({"A2", "Budi", "Bogor"});
    insert_last_parent2(L, A);
    insert_last_parent2(L, B);

    elm_child3 buku{{"B1", 4}};
    elm_child3 habis{{"B2", 0}};

    assert(pinjam_buku(nullptr, &buku, "P1", 1) != "");
    assert(pinjam_buku(A, nullptr, "P1", 1) != "");
    assert(pinjam_buku(A, &habis, "P1", 1) != "" && habis.info.stok == 0);
    assert(pinjam_buku(A, &buku, "P1", 1) == "" && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P1", 1) != "" && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P2", 1) == "");
    assert(pinjam_buku(A, &buku, "P3", 1) == "");
    assert(pinjam_buku(A, &buku, "P4", 1) != "" && buku.info.stok == 1);

    assert(kembalikan_buku(A, "P9", 5) == -1);
    assert(kembalikan_buku(A, "P1", 0) == -1);
    assert(kembalikan_buku(A, "P1", 8) == 0 && buku.info.stok == 2);
    assert(kembalikan_buku(A, "P1", 8) == -1 && buku.info.stok == 2);
    assert(kembalikan_buku(A, "P2", 10) == 2 * DENDA_PER_HARI && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P4", 10) == "" && buku.info.stok == 2);

    // P3 dan P4 belum kembali, P1 dan P2 tidak boleh dihitung dua kali
    hapus_anggota(L, A);
    assert(A == nullptr && buku.info.stok == 4);
    assert(L.first == B && B->next == nullptr);
    hapus_anggota(L, B);
    assert(L.first == nullptr);

    // ID anggota kembar ditolak oleh list
    adr_parent2 asli = alokasi_parent2({"A7", "Gita", "Bogor"});
    adr_parent2 kembar = alokasi_parent2({"A7", "Hadi", "Bogor"});
    insert_last_parent2(L, asli);
    insert_last_parent2(L, kembar);
    insert_first_parent2(L, kembar);
    assert(L.first == asli && asli->next == nullptr);
    dealokasi_parent2(kembar);
    hapus_anggota(L, asli);

    // hapus anggota di tengah, di ujung, dan yang tidak ada di list
    adr_parent2 C = alokasi_parent2({"A3", "Caca", "Depok"});
    adr_parent2 D = alokasi_parent2({"A4", "Dodi", "Bekasi"});
    adr_parent2 E = alokasi_parent2({"A5", "Eka", "Cimahi"});
    adr_parent2 luar = alokasi_parent2({"A6", "Fafa", "Garut"});
    insert_last_parent2(L, C);
    insert_last_parent2(L, D);
    insert_last_parent2(L, E);
    hapus_anggota(L, luar);
    assert(luar == nullptr && L.first == C && C->next == D);
    hapus_anggota(L, D);
    assert(D == nullptr && C->next == E);
    hapus_anggota(L, E);
    assert(E == nullptr && L.first == C && C->next == nullptr);
    hapus_anggota(L, C);
    assert(L.first == nullptr);

    // buku dicari lintas rak, rak asal dicari lewat pointer node
    List_parent3 R;
    create_list_parent3(R);
    adr_parent3 rak = alokasi_parent3({"RK1", "Komputer", "Teknik", 0});
    insert_last_parent3(R, rak);
    adr_child3 bk = alokasi_child3({"B7", 2, "Algoritma", "", "", 2020, ""});
    add_child3(rak, bk);
    assert(cari_buku(R, "B7") == bk && cari_buku(R, "B8") == nullptr);
    assert(cari_rak_buku(R, bk) == rak && cari_rak_buku(R, &buku) == nullptr);

    cout << "OK" << endl;
}
