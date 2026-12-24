#include "../tipe_data.h"
#include "menu2.h"
#include <iostream>

using namespace std;

void menu_2(List_parent2 &L_p2, List_child2 &L_c2, List_rel2 &L_r2, List_parent3 &L_p3) {

    adr_parent2 P_p2;
    adr_child2 P_c2;
    adr_child3 P_c3;

    info_parent2 x_p2;
    info_child2 x_c2;

    string id_buku, pesan;
    int pilihan, cara, hari, denda;

    do {
        cout << "\n==================================================\n";
        cout << "  KEANGGOTAAN DAN PEMINJAMAN \n";
        cout << "==================================================\n";
        cout << "1. Tambah Anggota Baru\n";
        cout << "2. Tampilkan List Anggota\n";
        cout << "3. Cari Anggota\n";
        cout << "4. Tambah Data Peminjaman\n";
        cout << "5. Tampilkan List Peminjaman\n";
        cout << "6. Cari Data Peminjaman\n";
        cout << "7. Menghapus Peminjaman dari Anggota (Kembalikan Buku)\n";
        cout << "8. Hapus Peminjaman\n";
        cout << "9. Tampilkan Semua Anggota dan Peminjaman\n";
        cout << "10. Hapus Anggota\n";
        cout << "0. Kembali\n";
        cout << "Pilih modul: ";
        pilihan = baca_angka();

        switch (pilihan) {
        case 1:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            if (search_id_parent2(L_p2, x_p2.id) != nullptr) {
                cout << "ID sudah ada!\n";
            } else {
                cout << "Nama: ";
                x_p2.nama = baca_teks();
                cout << "Alamat: ";
                x_p2.alamat = baca_teks();
                P_p2 = alokasi_parent2(x_p2);
                create_list_child2(P_p2->child);
                insert_last_parent2(L_p2, P_p2);
                cout << "Anggota ditambahkan.\n";
            }
            break;

        case 2:
            print_list_parent2(L_p2, true);
            break;

        case 3:
            P_p2 = nullptr;
            cout << "Cari berdasarkan (1. ID, 2. Nama): ";
            cara = baca_angka();
            if (cara == 1) {
                cout << "ID: ";
                x_p2.id = baca_teks();
                P_p2 = search_id_parent2(L_p2, x_p2.id);
            } else if (cara == 2) {
                cout << "Nama: ";
                x_p2.nama = baca_teks();
                P_p2 = search_nama_parent2(L_p2, x_p2.nama);
            }
            if (P_p2 != nullptr) {
                print_data(P_p2->info, true);
            } else {
                cout << "Anggota tidak ditemukan.\n";
            }
            break;

        case 4:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            P_p2 = search_id_parent2(L_p2, x_p2.id);

            cout << "ID Buku: ";
            id_buku = baca_teks();
            P_c3 = cari_buku(L_p3, id_buku);

            cout << "ID Peminjaman: ";
            x_c2.id = baca_teks();
            cout << "Hari pinjam (angka): ";
            hari = baca_angka();

            pesan = pinjam_buku(P_p2, P_c3, x_c2.id, hari);
            if (pesan == "") {
                cout << "Peminjaman berhasil.\n";
            } else {
                cout << pesan << "\n";
            }
            break;

        case 5:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            P_p2 = search_id_parent2(L_p2, x_p2.id);
            if (P_p2 == nullptr) {
                cout << "Anggota tidak ditemukan.\n";
            } else {
                cout << "Urutan (1. Maju, 2. Mundur): ";
                cara = baca_angka();
                if (cara == 2) {
                    print_list_mundur_child2(P_p2->child, true);
                } else {
                    print_list_child2(P_p2->child, true);
                }
            }
            break;

        case 6:
        case 8:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            P_p2 = search_id_parent2(L_p2, x_p2.id);
            if (P_p2 == nullptr) {
                cout << "Anggota tidak ditemukan.\n";
                break;
            }
            cout << "ID Peminjaman: ";
            x_c2.id = baca_teks();
            P_c2 = find_element_child2(P_p2->child, x_c2);
            if (P_c2 == nullptr) {
                cout << "Peminjaman tidak ditemukan.\n";
            } else if (pilihan == 6) {
                print_data(P_c2->info, true);
            } else {
                if (!P_c2->info.sudah_kembali) {
                    P_c2->buku->info.stok++;
                }
                delete_child2(P_p2->child, P_c2);
                dealokasi_child2(P_c2);
                cout << "Data peminjaman dihapus.\n";
            }
            break;

        case 7:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            P_p2 = search_id_parent2(L_p2, x_p2.id);
            cout << "ID Peminjaman: ";
            x_c2.id = baca_teks();
            cout << "Hari kembali (angka): ";
            hari = baca_angka();

            denda = kembalikan_buku(P_p2, x_c2.id, hari);
            if (denda == -1) {
                cout << "Pengembalian ditolak.\n";
            } else {
                cout << "Buku dikembalikan. Denda: Rp" << denda << "\n";
            }
            break;

        case 9:
            if (L_p2.first == nullptr) {
                cout << "List kosong.\n";
            }
            P_p2 = L_p2.first;
            while (P_p2 != nullptr) {
                cout << "\n--- Anggota ---\n";
                print_data(P_p2->info, true);
                cout << "--- Peminjaman ---\n";
                print_list_child2(P_p2->child, true);
                P_p2 = P_p2->next;
            }
            break;

        case 10:
            cout << "ID Anggota: ";
            x_p2.id = baca_teks();
            P_p2 = search_id_parent2(L_p2, x_p2.id);
            if (P_p2 == nullptr) {
                cout << "Anggota tidak ditemukan.\n";
            } else {
                hapus_anggota(L_p2, P_p2);
                cout << "Anggota dihapus.\n";
            }
            break;

        case 0:
            cout << "Kembali ke menu utama.\n";
            break;

        default:
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}