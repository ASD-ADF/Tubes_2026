#include "menu_integrasi.h"

void seed_data_awal(List_rute &LR, List_pesawat &LP, List_booking &LB) {
    // Seed Modul 1: Rute & Flight
    info_rute r1 = {"R01", "Jakarta", "Denpasar"};
    info_rute r2 = {"R02", "Surabaya", "Makassar"};
    if (find_element_rute(LR, r1) == NULL) insert_last_rute(LR, alokasi_rute(r1));
    if (find_element_rute(LR, r2) == NULL) insert_last_rute(LR, alokasi_rute(r2));

    adr_rute adrR1 = find_element_rute(LR, r1);
    adr_rute adrR2 = find_element_rute(LR, r2);
    info_flight f1 = {"GA-402", "08:30", 1450000};
    info_flight f2 = {"GA-610", "13:15", 1100000};
    if (adrR1 != NULL && find_element_flight(adrR1->child, f1) == NULL) {
        add_flight(adrR1, alokasi_flight(f1));
    }
    if (adrR2 != NULL && find_element_flight(adrR2->child, f2) == NULL) {
        add_flight(adrR2, alokasi_flight(f2));
    }

    // Seed Modul 2: Armada & Kru (Berelasi ke Flight GA-402)
    info_pesawat p1 = {"PK-GIA", "Boeing-737", 162};
    if (find_element_pesawat(LP, p1) == NULL) {
        insert_last_pesawat(LP, alokasi_pesawat(p1));
    }
    adr_pesawat adrP1 = find_element_pesawat(LP, p1);
    info_kru k1 = {"K01", "Capt. Budi", "Pilot", "GA-402"};
    info_kru k2 = {"K02", "Sari", "Pramugari", "GA-402"};
    if (adrP1 != NULL && find_flight_global(LR, k1.kodeFlight) != NULL) {
        if (find_element_kru(adrP1->child, k1) == NULL) add_kru(adrP1, alokasi_kru(k1));
        if (find_element_kru(adrP1->child, k2) == NULL) add_kru(adrP1, alokasi_kru(k2));
    }

    // Seed Modul 3: Reservasi & Bagasi (Berelasi ke Pesawat PK-GIA)
    info_booking b1 = {"BK-991", "Andi Pratama", "PK-GIA"};
    if (find_element_booking(LB, b1) == NULL && find_element_pesawat(LP, p1) != NULL) {
        insert_last_booking(LB, alokasi_booking(b1));
    }
    adr_booking adrB1 = find_element_booking(LB, b1);
    info_bagasi bg1 = {"BG-01", "Koper Besar", 22.5, 150000};
    info_bagasi bg2 = {"BG-02", "Alat Golf", 12.0, 250000};
    if (adrB1 != NULL) {
        if (find_element_bagasi(adrB1->child, bg1) == NULL) add_bagasi(adrB1, alokasi_bagasi(bg1));
        if (find_element_bagasi(adrB1->child, bg2) == NULL) add_bagasi(adrB1, alokasi_bagasi(bg2));
    }
}

void menu_modul_integrasi(List_rute &LR, List_pesawat &LP, List_booking &LB) {
    int subPilihan;
    do {
        cout << "\n-------------------------------------------------\n";
        cout << "   MODUL 4: UJI INTEGRASI & LAPORAN (LEVEL 2)    \n";
        cout << "-------------------------------------------------\n";
        cout << "1. Tes Pelacakan End-to-End (Booking -> Pesawat -> Kru -> Flight -> Rute)\n";
        cout << "2. Tes Simulasi Penerbangan & Reservasi Terintegrasi Otomatis\n";
        cout << "3. Tampilkan Seluruh Data Maskapai (Semua Modul)\n";
        cout << "4. Populasi Data Seed Awal (Dummy Data)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu Integrasi: ";
        cin >> subPilihan;

        switch (subPilihan) {
        case 1: {
            cout << "\n=== PELACAKAN RELASI LINTAS MODUL (END-TO-END) ===\n";
            adr_booking B = LB.first;
            if (B == NULL) {
                cout << "[!] Data reservasi booking kosong.\n";
                break;
            }
            while (B != NULL) {
                cout << "--------------------------------------------------\n";
                cout << "[MODUL 3 - BOOKING] " << B->info.kodeBooking
                     << " | Penumpang: " << B->info.namaPenumpang << "\n";

                info_pesawat cariPsw;
                cariPsw.noRegistrasi = B->info.noRegistrasiPesawat;
                adr_pesawat Psw = find_element_pesawat(LP, cariPsw);

                if (Psw != NULL) {
                    cout << "   ---> [MODUL 2 - ARMADA] " << Psw->info.noRegistrasi
                         << " (" << Psw->info.tipePesawat << ")\n";
                    adr_kru K = Psw->child.first;
                    if (K == NULL) {
                        cout << "           ---> (Belum ada kru & flight terhubung pada pesawat ini)\n";
                    }
                    while (K != NULL) {
                        adr_flight Fl = find_flight_global(LR, K->info.kodeFlight);
                        if (Fl != NULL) {
                            adr_rute Rt = find_rute_asal_flight(LR, K->info.kodeFlight);
                            string infoRute = (Rt != NULL)
                                ? (Rt->info.kotaAsal + " -> " + Rt->info.kotaTujuan)
                                : "Rute Tidak Ditemukan";
                            cout << "           ---> [KRU] " << K->info.namaKru
                                 << " (" << K->info.jabatan << ") -> [MODUL 1 - FLIGHT] "
                                 << Fl->info.kodeFlight << " (" << infoRute
                                 << ", Jam " << Fl->info.jamBerangkat << ")\n";
                        } else {
                            cout << "           ---> [KRU] " << K->info.namaKru
                                 << " -> [!] Relasi Flight " << K->info.kodeFlight << " terputus\n";
                        }
                        K = K->next;
                    }
                } else {
                    cout << "   ---> [!] Relasi Pesawat '" << B->info.noRegistrasiPesawat
                         << "' tidak ditemukan (terputus)\n";
                }
                B = B->next;
            }
            cout << "--------------------------------------------------\n";
            break;
        }

        case 2: {
            cout << "\n=== MENJALANKAN TES INTEGRASI OTOMATIS ===\n";
            // 1. Cek ketersediaan Flight GA-610 dari Rute R02
            adr_flight fTest = find_flight_global(LR, "GA-610");
            if (fTest == NULL) {
                cout << "[!] Gagal: Flight GA-610 tidak ditemukan di Modul 1 (silakan populasi data seed dulu).\n";
                break;
            }
            cout << "1. Mengambil Flight [" << fTest->info.kodeFlight << "] (Jam: "
                 << fTest->info.jamBerangkat << ") dari Modul 1.\n";

            // 2. Tambah Pesawat Test & Tugaskan Kru ke Flight GA-610
            info_pesawat pTest = {"PK-TEST", "Airbus-A320", 180};
            if (find_element_pesawat(LP, pTest) == NULL) {
                insert_last_pesawat(LP, alokasi_pesawat(pTest));
            }
            adr_pesawat adrPTest = find_element_pesawat(LP, pTest);
            info_kru kTest = {"K-TEST", "Capt. Rina", "Pilot", "GA-610"};
            if (adrPTest != NULL && find_element_kru(adrPTest->child, kTest) == NULL) {
                add_kru(adrPTest, alokasi_kru(kTest));
            }
            cout << "2. Pesawat PK-TEST dibuat & Capt. Rina ditugaskan pada Flight GA-610.\n";

            // 3. Buat Booking Test terhubung ke Pesawat PK-TEST
            info_booking bTest = {"BK-TEST", "Bima Integrasi", "PK-TEST"};
            if (find_element_booking(LB, bTest) == NULL) {
                insert_last_booking(LB, alokasi_booking(bTest));
            }
            adr_booking adrBTest = find_element_booking(LB, bTest);
            info_bagasi bgTest = {"BG-TEST", "Koper Kabin", 15.0, 0};
            if (adrBTest != NULL && find_element_bagasi(adrBTest->child, bgTest) == NULL) {
                add_bagasi(adrBTest, alokasi_bagasi(bgTest));
            }
            cout << "3. Booking BK-TEST & Bagasi BG-TEST dibuat untuk pesawat PK-TEST.\n";
            cout << "[v] Tes integrasi berhasil! Silakan cek menu 1, 2, atau 3 untuk melihat hasilnya.\n";
            break;
        }

        case 3:
            cout << "\n=== DAFTAR RUTE & JADWAL PENERBANGAN ===\n";
            print_list_rute(LR, true);
            cout << "\n=== DAFTAR ARMADA PESAWAT & KRU ===\n";
            print_list_pesawat(LP, true);
            cout << "\n=== DAFTAR RESERVASI & BAGASI PENUMPANG ===\n";
            print_list_booking(LB, true);
            break;

        case 4:
            seed_data_awal(LR, LP, LB);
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


