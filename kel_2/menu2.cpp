#include "../tipe_data.h"
#include "menu2.h"
#include "parent2.h"
#include "child2.h"
#include "relasi2.h"

void menu_2(List_parent2 &L_p2, List_child2 &L_c2, List_rel2 &L_r2) {

    adr_parent2 P_p2;
    adr_child2 P_c2;
    adr_rel2 P_r2;

    info_parent2 x_p2;
    info_child2 x_c2;

    int pilihan;
    do {
        cout << "\n==================================================\n";
        cout << "  MODUL PASIEN - Pendaftaran & Rawat Jalan\n";
        cout << "  Pasien (SLL) - Relasi - Kunjungan (DLL)\n";
        cout << "==================================================\n";
        cout << "1. Insert PARENT (Pasien) Baru\n";
        cout << "2. Show List PARENT\n";
        cout << "3. Search PARENT\n";
        cout << "4. Insert CHILD (Kunjungan) Baru\n";
        cout << "5. Show List CHILD\n";
        cout << "6. Search CHILD\n";
        cout << "7. Add CHILD ke dalam PARENT\n";
        cout << "8. Remove CHILD dari PARENT\n";
        cout << "9. Delete CHILD\n";
        cout << "10. Print All\n";
        cout << "11. Delete PARENT (beserta semua kunjungannya)\n";
        cout << "12. Riwayat Kunjungan Pasien (Maju)\n";
        cout << "13. Riwayat Kunjungan Pasien (Mundur)\n";
        cout << "0. Kembali\n";
        cout << "Pilih modul: ";
        cin >> pilihan;

        switch (pilihan) {
        case 1:
            cout << "1. Insert PARENT Baru\n";
            terima_data(x_p2, false);                       // ID dulu
            if (find_element_parent2(L_p2, x_p2) != nullptr) {
                cout << "ID parent sudah dipakai.\n";
            } else {
                terima_detail(x_p2);                        // atribut lainnya
                insert_last_parent2(L_p2, alokasi_parent2(x_p2));
                cout << "Parent berhasil ditambahkan.\n";
            }
            break;

        case 2:
            cout << "2. Show List PARENT\n";
            print_list_parent2(L_p2, true);
            break;

        case 3:
            cout << "3. Search PARENT\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                cout << "Parent ditemukan:\n";
                print_data(P_p2->info, true);
                cout << "Jumlah child: " << count_child_of_parent2(L_r2, P_p2) << "\n";
                print_child_of_parent2(L_r2, P_p2);
            }
            break;

        case 4:
            cout << "4. Insert CHILD Baru\n";
            terima_data(x_c2, false);                       // ID dulu
            if (find_element_child2(L_c2, x_c2) != nullptr) {
                cout << "ID child sudah dipakai.\n";
            } else {
                terima_detail(x_c2);                        // atribut lainnya
                insert_last_child2(L_c2, alokasi_child2(x_c2));
                cout << "Child berhasil ditambahkan.\n";
            }
            break;

        case 5:
            cout << "5. Show List CHILD\n";
            if (L_c2.first == nullptr) {
                cout << "List child kosong.\n";
            } else {
                print_list_child2(L_c2, true);
            }
            break;

        case 6:
            cout << "6. Search CHILD\n";
            terima_data(x_c2, false);
            P_c2 = find_element_child2(L_c2, x_c2);
            if (P_c2 == nullptr) {
                cout << "Child tidak ditemukan.\n";
            } else {
                cout << "Child ditemukan:\n";
                print_data(P_c2->info, true);
                cout << "Terhubung dengan parent:\n";
                bool ada = false;
                for (P_r2 = L_r2.first; P_r2 != nullptr; P_r2 = P_r2->next) {
                    if (P_r2->child == P_c2) {
                        print_data(P_r2->parent->info, true);
                        ada = true;
                    }
                }
                if (!ada) {
                    cout << "(belum terhubung dengan parent mana pun)\n";
                }
            }
            break;

        case 7:
            cout << "7. Add CHILD ke dalam PARENT\n";
            cout << "Data parent:\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                cout << "Data child:\n";
                terima_data(x_c2, false);
                P_c2 = find_element_child2(L_c2, x_c2);
                if (P_c2 == nullptr) {
                    cout << "Child tidak ditemukan.\n";
                } else {
                    // 1 kunjungan hanya boleh dimiliki 1 pasien
                    P_r2 = find_element_rel2(L_r2, nullptr, P_c2);
                    if (P_r2 != nullptr) {
                        cout << "Child sudah dimiliki parent "
                             << P_r2->parent->info.id << ".\n";
                    } else {
                        insert_last_rel2(L_r2, alokasi_rel2(P_p2, P_c2));
                        cout << "Child berhasil ditambahkan ke parent.\n";
                    }
                }
            }
            break;

        case 8:
            cout << "8. Remove CHILD dari PARENT\n";
            cout << "Data parent:\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                cout << "Data child:\n";
                terima_data(x_c2, false);
                P_c2 = find_element_child2(L_c2, x_c2);
                if (P_c2 == nullptr) {
                    cout << "Child tidak ditemukan.\n";
                } else {
                    P_r2 = find_element_rel2(L_r2, P_p2, P_c2);
                    if (P_r2 == nullptr) {
                        cout << "Child tidak ada di parent tersebut.\n";
                    } else {
                        delete_rel2(L_r2, P_r2);
                        delete P_r2;
                        cout << "Child berhasil dilepas dari parent.\n";
                    }
                }
            }
            break;

        case 9:
            cout << "9. Delete CHILD\n";
            terima_data(x_c2, false);
            P_c2 = find_element_child2(L_c2, x_c2);
            if (P_c2 == nullptr) {
                cout << "Child tidak ditemukan.\n";
            } else {
                // hapus semua relasi milik child ini lebih dulu
                P_r2 = find_element_rel2(L_r2, nullptr, P_c2);
                while (P_r2 != nullptr) {
                    delete_rel2(L_r2, P_r2);
                    delete P_r2;
                    P_r2 = find_element_rel2(L_r2, nullptr, P_c2);
                }
                delete_child2(L_c2, P_c2);
                delete P_c2;
                cout << "Child berhasil dihapus.\n";
            }
            break;

        case 10:
            cout << "10. Print All\n";
            if (L_p2.first == nullptr) {
                cout << "List parent kosong.\n";
            } else {
                for (P_p2 = L_p2.first; P_p2 != nullptr; P_p2 = P_p2->next) {
                    print_data(P_p2->info, true);
                    print_child_of_parent2(L_r2, P_p2);
                }
            }
            break;

        case 11:
            cout << "11. Delete PARENT\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                // CASCADING: hapus semua relasi milik parent ini,
                // sekaligus semua child (kunjungan) yang terhubung
                P_r2 = find_element_rel2(L_r2, P_p2, nullptr);
                while (P_r2 != nullptr) {
                    P_c2 = P_r2->child;
                    delete_rel2(L_r2, P_r2);
                    delete P_r2;
                    delete_child2(L_c2, P_c2);
                    delete P_c2;
                    P_r2 = find_element_rel2(L_r2, P_p2, nullptr);
                }
                delete_parent2(L_p2, P_p2);
                delete P_p2;
                cout << "Parent beserta seluruh kunjungannya berhasil dihapus.\n";
            }
            break;

        case 12:
            cout << "12. Riwayat Kunjungan (Maju)\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                print_data(P_p2->info, true);
                print_riwayat_maju2(L_c2, L_r2, P_p2);
            }
            break;

        case 13:
            cout << "13. Riwayat Kunjungan (Mundur)\n";
            terima_data(x_p2, false);
            P_p2 = find_element_parent2(L_p2, x_p2);
            if (P_p2 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                print_data(P_p2->info, true);
                print_riwayat_mundur2(L_c2, L_r2, P_p2);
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
