#include "menu_integrasi.h"

static void seed_rak(List_parent3 &L_p3, info_parent3 x) {
    if (find_element_parent3(L_p3, x) == nullptr) {
        insert_last_parent3(L_p3, alokasi_parent3(x));
    }
}

static void seed_buku(List_parent3 &L_p3, string id_rak, info_child3 x) {
    info_parent3 cari;
    cari.id = id_rak;
    adr_parent3 R = find_element_parent3(L_p3, cari);
    if (R != nullptr && cari_buku(L_p3, x.id) == nullptr) {
        add_child3(R, alokasi_child3(x));
        R->info.jumlah_buku++;
    }
}

static void seed_data(List_parent2 &L_p2, List_parent3 &L_p3) {
    seed_rak(L_p3, {"RK01", "Ilmu Komputer", "Pemrograman", 0});
    seed_rak(L_p3, {"RK02", "Sastra", "Novel", 0});
    seed_buku(L_p3, "RK01", {"BK01", 4, "Struktur Data", "Rinaldi Munir", "Informatika", 2020, "Pemrograman"});
    seed_buku(L_p3, "RK01", {"BK02", 2, "Clean Code", "Robert Martin", "Prentice Hall", 2008, "Pemrograman"});
    seed_buku(L_p3, "RK02", {"BK03", 5, "Laskar Pelangi", "Andrea Hirata", "Bentang", 2005, "Novel"});

    if (search_id_parent2(L_p2, "AG01") == nullptr) insert_last_parent2(L_p2, alokasi_parent2({"AG01", "Nadia", "Bandung"}));
    if (search_id_parent2(L_p2, "AG02") == nullptr) insert_last_parent2(L_p2, alokasi_parent2({"AG02", "Fajar", "Bogor"}));

    // PJ01 ikut seed supaya trace langsung punya relasi untuk ditampilkan
    adr_parent2 A = search_id_parent2(L_p2, "AG01");
    if (cari_buku(L_p3, "BK01") != nullptr && A->child.first == nullptr) {
        pinjam_buku(A, cari_buku(L_p3, "BK01"), "PJ01", 1);
    }
}

static void trace_relasi(List_parent2 &L_p2, List_parent3 &L_p3) {
    if (L_p2.first == nullptr) {
        cout << "Belum ada anggota.\n";
        return;
    }
    for (adr_parent2 A = L_p2.first; A != nullptr; A = A->next) {
        cout << "[ANGGOTA] " << A->info.id << " " << A->info.nama << "\n";
        if (A->child.first == nullptr) {
            cout << "   (tidak ada peminjaman)\n";
        }
        for (adr_child2 P = A->child.first; P != nullptr; P = P->next) {
            adr_parent3 R = cari_rak_buku(L_p3, P->buku);
            cout << "   -> [PINJAM] " << P->info.id << " hari " << P->info.hari_pinjam
                 << (P->info.sudah_kembali ? " (kembali)" : " (dipinjam)");
            if (R == nullptr) {
                cout << " -> relasi terputus: buku atau rak sudah dihapus\n";
            } else {
                cout << " -> [BUKU] " << P->buku->info.id << " " << P->buku->info.judul
                     << " -> [RAK] " << R->info.id << " " << R->info.nama << "\n";
            }
        }
    }
}

// Pinjam lalu kembalikan lewat kode kel_2 dan kel_3, cek stok dan denda.
static void simulasi(List_parent2 &L_p2, List_parent3 &L_p3) {
    static int nomor = 0;
    adr_child3 B = nullptr;
    for (adr_parent3 R = L_p3.first; R != nullptr && B == nullptr; R = R->next) {
        for (adr_child3 K = R->child.first; K != nullptr && B == nullptr; K = K->next) {
            if (K->info.stok > 0) B = K;
        }
    }
    if (B == nullptr) {
        cout << "Tidak ada buku dengan stok. Isi data seed dulu (menu 4).\n";
        return;
    }

    adr_parent2 A = search_id_parent2(L_p2, "AG-TEST");
    if (A == nullptr) {
        A = alokasi_parent2({"AG-TEST", "Raka Integrasi", "Bandung"});
        insert_last_parent2(L_p2, A);
    }

    string id = "PJ-TEST" + to_string(++nomor);
    int stok_awal = B->info.stok;
    string pesan = pinjam_buku(A, B, id, 1);
    cout << "1. Pinjam " << B->info.id << ": " << (pesan == "" ? "berhasil" : pesan)
         << ", stok " << stok_awal << " -> " << B->info.stok
         << (B->info.stok == stok_awal - 1 ? " [OK]\n" : " [GAGAL]\n");

    int denda = kembalikan_buku(A, id, 1 + LAMA_PINJAM + 3);
    cout << "2. Kembali telat 3 hari: denda Rp" << denda << ", stok " << B->info.stok
         << (denda == 3 * DENDA_PER_HARI && B->info.stok == stok_awal ? " [OK]\n" : " [GAGAL]\n");
}

static void tampil_semua(List_parent2 &L_p2, List_parent3 &L_p3) {
    cout << "\n=== RAK DAN BUKU ===\n";
    if (L_p3.first == nullptr) cout << "Belum ada rak.\n";
    print_list_parent3(L_p3, true);

    cout << "\n=== ANGGOTA DAN PEMINJAMAN ===\n";
    if (L_p2.first == nullptr) cout << "Belum ada anggota.\n";
    for (adr_parent2 A = L_p2.first; A != nullptr; A = A->next) {
        print_data(A->info, true);
        print_list_child2(A->child, true);
    }
}

void menu_integrasi(List_parent2 &L_p2, List_parent3 &L_p3) {
    int pilihan;
    do {
        cout << "\n==================================================\n";
        cout << "  TEST INTEGRASI: SIRKULASI (kel_2) + RAK BUKU (kel_3)\n";
        cout << "==================================================\n";
        cout << "1. Telusuri relasi (Anggota -> Peminjaman -> Buku -> Rak)\n";
        cout << "2. Simulasi pinjam dan kembali otomatis\n";
        cout << "3. Tampilkan semua data\n";
        cout << "4. Isi data seed\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu: ";
        pilihan = baca_angka();

        switch (pilihan) {
        case 1: trace_relasi(L_p2, L_p3); break;
        case 2: simulasi(L_p2, L_p3); break;
        case 3: tampil_semua(L_p2, L_p3); break;
        case 4:
            seed_data(L_p2, L_p3);
            cout << "Data seed terisi.\n";
            break;
        case 0:
            cout << "Kembali ke menu utama.\n";
            break;
        default:
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
