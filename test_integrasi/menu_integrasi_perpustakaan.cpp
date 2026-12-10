#include "menu_integrasi.h"

void seed_data_awal(List_rak &LR, List_anggota &LA) {
    // Seed Modul 1: Rak & Buku
    info_rak r1 = {"RK01", "Ilmu Komputer & Pemrograman"};
    info_rak r2 = {"RK02", "Sastra & Novel"};
    if (find_element_rak(LR, r1) == NULL) insert_last_rak(LR, alokasi_rak(r1));
    if (find_element_rak(LR, r2) == NULL) insert_last_rak(LR, alokasi_rak(r2));

    adr_rak adrR1 = find_element_rak(LR, r1);
    adr_rak adrR2 = find_element_rak(LR, r2);
    info_buku b1 = {"BK01", "Struktur Data & Algoritma C++", "Rinaldi Munir", 4};
    info_buku b2 = {"BK02", "Clean Code", "Robert C. Martin", 2};
    info_buku b3 = {"BK03", "Laskar Pelangi", "Andrea Hirata", 5};
    if (adrR1 != NULL) {
        if (find_element_buku(adrR1->child, b1) == NULL) add_buku(adrR1, alokasi_buku(b1));
        if (find_element_buku(adrR1->child, b2) == NULL) add_buku(adrR1, alokasi_buku(b2));
    }
    if (adrR2 != NULL) {
        if (find_element_buku(adrR2->child, b3) == NULL) add_buku(adrR2, alokasi_buku(b3));
    }

    // Seed Modul 2: Anggota & Peminjaman (Berelasi ke Buku BK01)
    info_anggota a1 = {"AG01", "Nadia Putri", "081234567890"};
    info_anggota a2 = {"AG02", "Fajar Nugraha", "089876543210"};
    if (find_element_anggota(LA, a1) == NULL) insert_last_anggota(LA, alokasi_anggota(a1));
    if (find_element_anggota(LA, a2) == NULL) insert_last_anggota(LA, alokasi_anggota(a2));

    adr_anggota adrA1 = find_element_anggota(LA, a1);
    adr_buku buku1 = find_buku_global(LR, "BK01");
    info_peminjaman p1;
    p1.idPinjam = "PJ01";
    p1.tglPinjam = "24-11-2026";
    p1.tenggat = "01-12-2026";
    p1.idBuku = "BK01";
    p1.judulBuku = (buku1 != NULL) ? buku1->info.judul : "Struktur Data & Algoritma C++";

    if (adrA1 != NULL && buku1 != NULL && find_element_peminjaman(adrA1->child, p1) == NULL) {
        if (buku1->info.stok > 0) {
            buku1->info.stok -= 1;
            add_peminjaman(adrA1, alokasi_peminjaman(p1));
        }
    }
}

void menu_modul_integrasi(List_rak &LR, List_anggota &LA) {
    int subPilihan;
    do {
        cout << "\n-------------------------------------------------\n";
        cout << "   MODUL 3: UJI INTEGRASI & LAPORAN (LEVEL 2)    \n";
        cout << "-------------------------------------------------\n";
        cout << "1. Tes Pelacakan End-to-End (Anggota -> Peminjaman -> Buku -> Rak)\n";
        cout << "2. Tes Simulasi Peminjaman Terintegrasi Otomatis\n";
        cout << "3. Tampilkan Seluruh Data Perpustakaan (Semua Modul)\n";
        cout << "4. Populasi Data Seed Awal (Dummy Data)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu Integrasi: ";
        cin >> subPilihan;

        switch (subPilihan) {
        case 1: {
            cout << "\n=== PELACAKAN RELASI LINTAS MODUL (END-TO-END) ===\n";
            adr_anggota A = LA.first;
            if (A == NULL) {
                cout << "[!] Data anggota perpustakaan kosong.\n";
                break;
            }
            while (A != NULL) {
                cout << "--------------------------------------------------\n";
                cout << "[MODUL 2 - ANGGOTA] " << A->info.namaAnggota
                     << " (" << A->info.idAnggota << " | HP: " << A->info.noHP << ")\n";
                adr_peminjaman P = A->child.first;
                if (P == NULL) {
                    cout << "   ---> (Tidak memiliki peminjaman aktif)\n";
                }
                while (P != NULL) {
                    adr_buku B = find_buku_global(LR, P->info.idBuku);
                    if (B != NULL) {
                        adr_rak RakAsal = find_rak_asal_buku(LR, P->info.idBuku);
                        string infoRak = (RakAsal != NULL)
                            ? (RakAsal->info.kodeRak + " - " + RakAsal->info.kategori)
                            : "Rak Tidak Ditemukan";
                        cout << "   ---> [PINJAM: " << P->info.idPinjam << "] Tenggat: " << P->info.tenggat
                             << " -> [MODUL 1 - BUKU] \"" << B->info.judul << "\" (Rak: " << infoRak << ")\n";
                    } else {
                        cout << "   ---> [PINJAM: " << P->info.idPinjam << "] -> [!] Relasi Buku '"
                             << P->info.idBuku << "' tidak ditemukan (terputus)\n";
                    }
                    P = P->next;
                }
                A = A->next;
            }
            cout << "--------------------------------------------------\n";
            break;
        }

        case 2: {
            cout << "\n=== MENJALANKAN TES INTEGRASI OTOMATIS ===\n";
            // 1. Cek ketersediaan buku BK03 dari Rak RK02
            info_rak cariRk02;
            cariRk02.kodeRak = "RK02";
            adr_rak rk02 = find_element_rak(LR, cariRk02);
            info_buku cariBk03;
            cariBk03.idBuku = "BK03";
            adr_buku bTest = (rk02 != NULL) ? find_element_buku(rk02->child, cariBk03) : NULL;

            if (bTest == NULL) {
                cout << "[!] Gagal: Buku BK03 di Rak RK02 tidak ditemukan (silakan populasi data seed dulu).\n";
                break;
            }
            if (bTest->info.stok <= 0) {
                cout << "[!] Gagal: Stok buku BK03 habis.\n";
                break;
            }
            int stokAwal = bTest->info.stok;
            cout << "1. Mengambil Buku [" << bTest->info.idBuku << "] \""
                 << bTest->info.judul << "\" (Stok awal: " << stokAwal << " eks).\n";

            // 2. Registrasi Anggota Test & Pinjam Buku BK03
            info_anggota aTest = {"AG-TEST", "Raka Integrasi", "085512345678"};
            if (find_element_anggota(LA, aTest) == NULL) {
                insert_last_anggota(LA, alokasi_anggota(aTest));
            }
            adr_anggota adrATest = find_element_anggota(LA, aTest);
            info_peminjaman pTest;
            pTest.idPinjam = "PJ-TEST";
            pTest.tglPinjam = "01-12-2026";
            pTest.tenggat = "08-12-2026";
            pTest.idBuku = "BK03";
            pTest.judulBuku = bTest->info.judul;

            if (adrATest != NULL && find_element_peminjaman(adrATest->child, pTest) == NULL) {
                bTest->info.stok -= 1;
                add_peminjaman(adrATest, alokasi_peminjaman(pTest));
            }
            cout << "2. Anggota AG-TEST dibuat & meminjam 1 eks buku. Stok buku kini: "
                 << bTest->info.stok << " eks.\n";
            cout << "[v] Tes integrasi berhasil! Silakan cek menu 1 atau menu 2 untuk melihat hasilnya.\n";
            break;
        }

        case 3:
            cout << "\n=== DAFTAR RAK & KATALOG BUKU ===\n";
            print_list_rak(LR, true);
            cout << "\n=== DAFTAR ANGGOTA & PEMINJAMAN AKTIF ===\n";
            print_list_anggota(LA, true);
            break;

        case 4:
            seed_data_awal(LR, LA);
            cout << "[v] Data seed awal berhasil dipopulasi ke semua modul!\n";
            break;

        case 0:
            cout << "Kembali ke Menu Utama...\n";
            break;

        default:
            cout << "[!] Pilihan tidak valid.\n";
        }

        if (subPilihan != 0) {
            press_any_key();
        }
    } while (subPilihan != 0);
}
