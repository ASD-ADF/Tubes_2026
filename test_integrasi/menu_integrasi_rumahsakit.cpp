#include "menu_integrasi.h"

void seed_data_awal(List_poli &LP, List_pasien &LPas, List_obat &LO) {
    // Seed Modul 1: Poli & Dokter
    info_poli p1 = {"P01", "Poli Umum"};
    info_poli p2 = {"P02", "Poli Gigi"};
    if (find_element_poli(LP, p1) == NULL) insert_last_poli(LP, alokasi_poli(p1));
    if (find_element_poli(LP, p2) == NULL) insert_last_poli(LP, alokasi_poli(p2));

    adr_poli adrP1 = find_element_poli(LP, p1);
    adr_poli adrP2 = find_element_poli(LP, p2);
    info_dokter d1 = {"D01", "dr. Budi Santoso", "Senin - Rabu"};
    info_dokter d2 = {"D02", "drg. Siti Aminah", "Kamis - Sabtu"};
    if (adrP1 != NULL && find_element_dokter(adrP1->child, d1) == NULL) {
        add_dokter(adrP1, alokasi_dokter(d1));
    }
    if (adrP2 != NULL && find_element_dokter(adrP2->child, d2) == NULL) {
        add_dokter(adrP2, alokasi_dokter(d2));
    }

    // Seed Modul 2: Pasien & Kunjungan (Berelasi ke Dokter D01)
    info_pasien pas1 = {"PS01", "Andi Pratama", 25};
    if (find_element_pasien(LPas, pas1) == NULL) {
        insert_last_pasien(LPas, alokasi_pasien(pas1));
    }
    adr_pasien adrPas1 = find_element_pasien(LPas, pas1);
    adr_dokter dok1 = find_dokter_global(LP, "D01");
    info_kunjungan k1;
    k1.idKunjungan = "K01";
    k1.tanggal = "24-11-2026";
    k1.keluhan = "Demam & Flu";
    k1.idDokter = "D01";
    k1.namaDokter = (dok1 != NULL) ? dok1->info.namaDokter : "dr. Budi Santoso";
    if (adrPas1 != NULL && dok1 != NULL && find_element_kunjungan(adrPas1->child, k1) == NULL) {
        add_kunjungan(adrPas1, alokasi_kunjungan(k1));
    }

    // Seed Modul 3: Obat & Resep (Berelasi ke Pasien PS01)
    info_obat ob1 = {"OB01", "Paracetamol 500mg", 50};
    if (find_element_obat(LO, ob1) == NULL) {
        insert_last_obat(LO, alokasi_obat(ob1));
    }
    adr_obat adrOb1 = find_element_obat(LO, ob1);
    info_resep r1;
    r1.idResep = "R01";
    r1.jumlah = 10;
    r1.idPasien = "PS01";
    r1.namaPasien = (adrPas1 != NULL) ? adrPas1->info.namaPasien : "Andi Pratama";
    if (adrOb1 != NULL && adrPas1 != NULL && find_element_resep(adrOb1->child, r1) == NULL) {
        if (adrOb1->info.stok >= r1.jumlah) {
            adrOb1->info.stok -= r1.jumlah;
            add_resep(adrOb1, alokasi_resep(r1));
        }
    }
}

void menu_modul_integrasi(List_poli &LP, List_pasien &LPas, List_obat &LO) {
    int subPilihan;
    do {
        cout << "\n-------------------------------------------------\n";
        cout << "   MODUL 4: UJI INTEGRASI & LAPORAN (LEVEL 2)    \n";
        cout << "-------------------------------------------------\n";
        cout << "1. Tes Pelacakan End-to-End (Apotek -> Pasien -> Kunjungan -> Dokter -> Poli)\n";
        cout << "2. Tes Simulasi Berobat & Tebus Obat Terintegrasi Otomatis\n";
        cout << "3. Tampilkan Seluruh Data Rumah Sakit (Semua Modul)\n";
        cout << "4. Populasi Data Seed Awal (Dummy Data)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu Integrasi: ";
        cin >> subPilihan;

        switch (subPilihan) {
        case 1: {
            cout << "\n=== PELACAKAN RELASI LINTAS MODUL (END-TO-END) ===\n";
            adr_obat O = LO.first;
            if (O == NULL) {
                cout << "[!] Data obat apotek kosong.\n";
                break;
            }
            while (O != NULL) {
                adr_resep R = O->child.first;
                while (R != NULL) {
                    cout << "--------------------------------------------------\n";
                    cout << "[MODUL 3 - APOTEK] " << O->info.namaObat
                         << " | Resep: " << R->info.idResep << " (Jml: " << R->info.jumlah << ")\n";

                    info_pasien cariPas;
                    cariPas.idPasien = R->info.idPasien;
                    adr_pasien Pas = find_element_pasien(LPas, cariPas);

                    if (Pas != NULL) {
                        cout << "   ---> [MODUL 2 - PASIEN] " << Pas->info.namaPasien
                             << " (" << Pas->info.idPasien << ", " << Pas->info.umur << " thn)\n";
                        adr_kunjungan Kunj = Pas->child.first;
                        if (Kunj == NULL) {
                            cout << "           ---> (Belum ada riwayat kunjungan)\n";
                        }
                        while (Kunj != NULL) {
                            adr_dokter Dok = find_dokter_global(LP, Kunj->info.idDokter);
                            if (Dok != NULL) {
                                adr_poli PoliAsal = find_poli_asal_dokter(LP, Kunj->info.idDokter);
                                string namaPoli = (PoliAsal != NULL)
                                    ? PoliAsal->info.namaPoli
                                    : "Poli Tidak Ditemukan";
                                cout << "           ---> [MODUL 1 - DOKTER] " << Dok->info.namaDokter
                                     << " (Tgl: " << Kunj->info.tanggal
                                     << ", Keluhan: " << Kunj->info.keluhan << ") -> " << namaPoli << "\n";
                            } else {
                                cout << "           ---> [!] Relasi Dokter '" << Kunj->info.idDokter
                                     << "' tidak ditemukan (terputus)\n";
                            }
                            Kunj = Kunj->next;
                        }
                    } else {
                        cout << "   ---> [!] Relasi Pasien '" << R->info.idPasien
                             << "' tidak ditemukan (terputus)\n";
                    }
                    R = R->next;
                }
                O = O->next;
            }
            cout << "--------------------------------------------------\n";
            break;
        }

        case 2: {
            cout << "\n=== MENJALANKAN TES INTEGRASI OTOMATIS ===\n";
            // 1. Cek Dokter D02 dari Poli P02
            info_poli cariP02;
            cariP02.idPoli = "P02";
            adr_poli p02 = find_element_poli(LP, cariP02);
            info_dokter cariD02;
            cariD02.idDokter = "D02";
            adr_dokter dTest = (p02 != NULL) ? find_element_dokter(p02->child, cariD02) : NULL;

            if (dTest == NULL) {
                cout << "[!] Gagal: Dokter D02 di Poli P02 tidak ditemukan (silakan populasi data seed dulu).\n";
                break;
            }
            cout << "1. Mengambil Dokter [" << dTest->info.idDokter << "] "
                 << dTest->info.namaDokter << " dari Poli P02.\n";

            // 2. Registrasi Pasien Test & Catat Kunjungan ke Dokter D02
            info_pasien pasTest = {"PS-TEST", "Sari Integrasi", 30};
            if (find_element_pasien(LPas, pasTest) == NULL) {
                insert_last_pasien(LPas, alokasi_pasien(pasTest));
            }
            adr_pasien adrPasTest = find_element_pasien(LPas, pasTest);
            info_kunjungan kTest;
            kTest.idKunjungan = "K-TEST";
            kTest.tanggal = "01-12-2026";
            kTest.keluhan = "Sakit Gigi Geraham";
            kTest.idDokter = "D02";
            kTest.namaDokter = dTest->info.namaDokter;
            if (adrPasTest != NULL && find_element_kunjungan(adrPasTest->child, kTest) == NULL) {
                add_kunjungan(adrPasTest, alokasi_kunjungan(kTest));
            }
            cout << "2. Pasien PS-TEST diregistrasi & mencatat kunjungan ke "
                 << dTest->info.namaDokter << ".\n";

            // 3. Tebus Obat OB01 untuk Pasien PS-TEST
            info_obat cariOb01;
            cariOb01.idObat = "OB01";
            adr_obat oTest = find_element_obat(LO, cariOb01);
            if (oTest != NULL && adrPasTest != NULL && oTest->info.stok >= 5) {
                info_resep rTest;
                rTest.idResep = "R-TEST";
                rTest.jumlah = 5;
                rTest.idPasien = "PS-TEST";
                rTest.namaPasien = adrPasTest->info.namaPasien;
                if (find_element_resep(oTest->child, rTest) == NULL) {
                    oTest->info.stok -= 5;
                    add_resep(oTest, alokasi_resep(rTest));
                }
                cout << "3. Resep R-TEST (5 unit " << oTest->info.namaObat
                     << ") diterbitkan untuk " << adrPasTest->info.namaPasien << ".\n";
                cout << "[v] Tes integrasi berhasil! Silakan cek menu 1, 2, atau 3 untuk melihat hasilnya.\n";
            } else {
                cout << "[!] Gagal membuat resep karena Obat OB01 tidak tersedia atau stok kurang.\n";
            }
            break;
        }

        case 3:
            cout << "\n=== DAFTAR POLI & DOKTER ===\n";
            print_list_poli(LP, true);
            cout << "\n=== DAFTAR PASIEN & RIWAYAT KUNJUNGAN ===\n";
            print_list_pasien(LPas, true);
            cout << "\n=== DAFTAR OBAT & PENEBUSAN RESEP ===\n";
            print_list_obat(LO, true);
            break;

        case 4:
            seed_data_awal(LP, LPas, LO);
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
