#include "menu_integrasi.h"

void seed_data_awal(List_toko &LT, List_pembeli &LP, List_kurir &LK) {
    // Seed Modul 1: Toko & Produk
    info_toko t1 = {"TK01", "Garut Tech Store", "Garut"};
    info_toko t2 = {"TK02", "Bandung Fashion Hub", "Bandung"};
    if (find_element_toko(LT, t1) == NULL) insert_last_toko(LT, alokasi_toko(t1));
    if (find_element_toko(LT, t2) == NULL) insert_last_toko(LT, alokasi_toko(t2));

    adr_toko adrT1 = find_element_toko(LT, t1);
    adr_toko adrT2 = find_element_toko(LT, t2);
    info_produk pr1 = {"PR01", "Mechanical Keyboard", 450000, 15};
    info_produk pr2 = {"PR02", "Wireless Mouse", 150000, 25};
    info_produk pr3 = {"PR03", "Jaket Kulit Asli", 750000, 10};

    if (adrT1 != NULL && find_element_produk(adrT1->child, pr1) == NULL) {
        add_produk(adrT1, alokasi_produk(pr1));
    }
    if (adrT1 != NULL && find_element_produk(adrT1->child, pr2) == NULL) {
        add_produk(adrT1, alokasi_produk(pr2));
    }
    if (adrT2 != NULL && find_element_produk(adrT2->child, pr3) == NULL) {
        add_produk(adrT2, alokasi_produk(pr3));
    }

    // Seed Modul 2: Pembeli & Keranjang (Berelasi ke Produk PR01)
    info_pembeli pb1 = {"PB01", "Rizky Ramadhan", "Jl. Ahmad Yani, Garut"};
    if (find_element_pembeli(LP, pb1) == NULL) {
        insert_last_pembeli(LP, alokasi_pembeli(pb1));
    }
    adr_pembeli adrPB1 = find_element_pembeli(LP, pb1);
    adr_produk prodPR01 = find_produk_global(LT, "PR01");
    if (adrPB1 != NULL && prodPR01 != NULL) {
        info_item it1 = {"IT01", "PR01", prodPR01->info.namaProduk, prodPR01->info.harga, 2};
        if (find_element_item(adrPB1->child, it1) == NULL && prodPR01->info.stok >= 2) {
            prodPR01->info.stok -= 2;
            add_item(adrPB1, alokasi_item(it1));
        }
    }

    // Seed Modul 3: Kurir & Paket (Berelasi ke Pembeli PB01)
    info_kurir kr1 = {"KR01", "JNE Express"};
    info_kurir kr2 = {"KR02", "SiCepat Reguler"};
    if (find_element_kurir(LK, kr1) == NULL) insert_last_kurir(LK, alokasi_kurir(kr1));
    if (find_element_kurir(LK, kr2) == NULL) insert_last_kurir(LK, alokasi_kurir(kr2));

    adr_kurir adrKR1 = find_element_kurir(LK, kr1);
    if (adrKR1 != NULL && adrPB1 != NULL) {
        info_paket pkt1 = {"RESI-9901", "Dalam Pengiriman", "PB01", adrPB1->info.namaPembeli, adrPB1->info.alamat};
        if (find_element_paket(adrKR1->child, pkt1) == NULL) {
            add_paket(adrKR1, alokasi_paket(pkt1));
        }
    }
}

void menu_modul_integrasi(List_toko &LT, List_pembeli &LP, List_kurir &LK) {
    int subPilihan;
    do {
        cout << "\n-------------------------------------------------\n";
        cout << "   MODUL 4: UJI INTEGRASI & LAPORAN (LEVEL 2)    \n";
        cout << "-------------------------------------------------\n";
        cout << "1. Tes Pelacakan End-to-End (Kurir -> Pembeli -> Produk -> Toko)\n";
        cout << "2. Tes Simulasi Transaksi Terintegrasi Otomatis\n";
        cout << "3. Tampilkan Seluruh Data E-Commerce (Semua Modul)\n";
        cout << "4. Populasi Data Seed Awal (Dummy Data)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu Integrasi: ";
        cin >> subPilihan;

        switch (subPilihan) {
        case 1: {
            cout << "\n=== PELACAKAN RELASI LINTAS MODUL (END-TO-END) ===\n";
            adr_kurir K = LK.first;
            if (K == NULL) {
                cout << "[!] Data kurir kosong.\n";
                break;
            }
            while (K != NULL) {
                adr_paket Pkt = K->child.first;
                while (Pkt != NULL) {
                    cout << "--------------------------------------------------\n";
                    cout << "[MODUL 3 - KURIR]   " << K->info.namaEkspedisi
                         << " | Resi: " << Pkt->info.noResi << " (" << Pkt->info.status << ")\n";

                    info_pembeli cariPemb;
                    cariPemb.idPembeli = Pkt->info.idPembeli;
                    adr_pembeli Pemb = find_element_pembeli(LP, cariPemb);

                    if (Pemb != NULL) {
                        cout << "   ---> [MODUL 2 - PEMBELI] " << Pemb->info.namaPembeli
                             << " (" << Pemb->info.idPembeli << ") - " << Pemb->info.alamat << "\n";
                        adr_item Item = Pemb->child.first;
                        if (Item == NULL) {
                            cout << "           ---> (Keranjang belanja kosong)\n";
                        }
                        while (Item != NULL) {
                            adr_produk Prod = find_produk_global(LT, Item->info.idProduk);
                            if (Prod != NULL) {
                                adr_toko TokoAsal = find_toko_asal_produk(LT, Item->info.idProduk);
                                string namaToko = (TokoAsal != NULL) ? TokoAsal->info.namaToko : "Toko Tidak Ditemukan";
                                cout << "           ---> [MODUL 1 - PRODUK] " << Prod->info.namaProduk
                                     << " (Qty: " << Item->info.qty << ") -> Asal Toko: " << namaToko << "\n";
                            } else {
                                cout << "           ---> [!] Relasi Produk '" << Item->info.idProduk << "' terputus\n";
                            }
                            Item = Item->next;
                        }
                    } else {
                        cout << "   ---> [!] Relasi Pembeli '" << Pkt->info.idPembeli << "' terputus\n";
                    }
                    Pkt = Pkt->next;
                }
                K = K->next;
            }
            cout << "--------------------------------------------------\n";
            break;
        }

        case 2: {
            cout << "\n=== MENJALANKAN TES INTEGRASI OTOMATIS ===\n";
            // 1. Cek ketersediaan produk PR03 dari TK02
            info_toko cariTk;
            cariTk.idToko = "TK02";
            adr_toko tkTest = find_element_toko(LT, cariTk);
            info_produk cariPr;
            cariPr.idProduk = "PR03";
            adr_produk pTest = (tkTest != NULL) ? find_element_produk(tkTest->child, cariPr) : NULL;

            if (pTest == NULL) {
                cout << "[!] Gagal: Produk PR03 di TK02 tidak ditemukan (silakan populasi data seed dulu).\n";
                break;
            }
            if (pTest->info.stok < 1) {
                cout << "[!] Gagal: Stok Produk PR03 habis.\n";
                break;
            }
            int stokAwal = pTest->info.stok;
            cout << "1. Mengambil Produk [" << pTest->info.idProduk << "] " << pTest->info.namaProduk
                 << " (Stok awal: " << stokAwal << ")\n";

            // 2. Buat Pembeli Test & Masukkan ke Keranjang
            info_pembeli pbTest = {"PB-TEST", "Andi Integrasi", "Jl. Merdeka, Bandung"};
            if (find_element_pembeli(LP, pbTest) == NULL) {
                insert_last_pembeli(LP, alokasi_pembeli(pbTest));
            }
            adr_pembeli adrPBTest = find_element_pembeli(LP, pbTest);
            info_item itTest = {"IT-TEST", "PR03", pTest->info.namaProduk, pTest->info.harga, 1};
            if (adrPBTest != NULL && find_element_item(adrPBTest->child, itTest) == NULL) {
                pTest->info.stok -= 1;
                add_item(adrPBTest, alokasi_item(itTest));
            }
            cout << "2. Pembeli PB-TEST dibuat & membeli 1 unit. Stok produk kini: " << pTest->info.stok << "\n";

            // 3. Hubungkan ke Kurir KR02
            info_kurir cariKr;
            cariKr.idKurir = "KR02";
            adr_kurir krTest = find_element_kurir(LK, cariKr);
            if (krTest != NULL && adrPBTest != NULL) {
                info_paket pktTest = {"RESI-TEST", "Diproses Sistem", "PB-TEST", adrPBTest->info.namaPembeli, adrPBTest->info.alamat};
                if (find_element_paket(krTest->child, pktTest) == NULL) {
                    add_paket(krTest, alokasi_paket(pktTest));
                }
                cout << "3. Paket RESI-TEST dijadwalkan via Kurir KR02 untuk penerima "
                     << adrPBTest->info.namaPembeli << ".\n";
                cout << "[v] Tes integrasi berhasil! Silakan cek menu 1 atau menu 3 untuk melihat hasilnya.\n";
            } else {
                cout << "[!] Kurir KR02 tidak ditemukan.\n";
            }
            break;
        }

        case 3:
            cout << "\n=== DAFTAR TOKO & KATALOG PRODUK ===\n";
            print_list_toko(LT, true);
            cout << "\n=== DAFTAR PEMBELI & KERANJANG BELANJA ===\n";
            print_list_pembeli(LP, true);
            cout << "\n=== DAFTAR KURIR & PENGIRIMAN PAKET ===\n";
            print_list_kurir(LK, true);
            break;

        case 4:
            seed_data_awal(LT, LP, LK);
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
