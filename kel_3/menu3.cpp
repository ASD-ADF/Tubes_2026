#include "../tipe_data.h"
#include "menu3.h"
#include "parent3.h"
#include "child3.h"


void hapus_resep3(List_parent3 &L, string id) {
    adr_parent3 P = L.first;
    adr_parent3 prev = nullptr;

    // Cari resep berdasarkan ID
    while (P != nullptr && P->info.id != id) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Resep tidak ditemukan!" << endl;
        return;
    }

    // Hapus seluruh obat dalam resep
    adr_child3 C = P->child.first;

    while (C != nullptr) {
        adr_child3 temp = C;
        C = C->next;
        delete temp;
    }

    P->child.first = nullptr;

    // Hapus node resep dari list parent
    if (prev == nullptr) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    delete P;

    cout << "Resep dan seluruh obat berhasil dihapus!" << endl;
}


void menu_3(List_parent3 &L_p3) {

    adr_parent3 P_p3;
    adr_child3 P_c3;


    info_parent3 x_p3;
    info_child3 x_c3;

    int pilihan;
    do {
        cout << "\n==================================================\n";
        cout << "  Contoh Menu 1-N Tanpa List RELASI \n";
        cout << "==================================================\n";
        cout << "1. Insert PARENT Baru\n";
        cout << "2. Show List PARENT\n";
        cout << "3. Search PARENT\n";
        cout << "4. Add CHILD baru ke dalam PARENT\n";
        cout << "5. Show List CHILD dalam PARENT\n";
        cout << "6. Search CHILD dalam PARENT\n";
        cout << "7. Remove CHILD dari PARENT\n";
        cout << "8. Delete PARENT\n";
        cout << "9. Print All\n";
        cout << "0. Kembali\n";
        cout << "Pilih modul: ";
        cin >> pilihan;

        switch (pilihan) {
        case 1: {
            info_parent3 x_p3;

            cout << "\n=== INSERT RESEP BARU ===" << endl;

            cout << "Masukkan ID Resep   : ";
            cin >> x_p3.id;

            if (find_element_parent3(L_p3, x_p3) != nullptr) {
                cout << "ID Resep sudah digunakan!" << endl;
            } else {
                cout << "Masukkan Tanggal    : ";
                cin >> x_p3.tanggal;

                cout << "Masukkan Nama Dokter: ";
                getline(cin >> ws, x_p3.dokter);

                adr_parent3 P = alokasi_parent3(x_p3);
                insert_last_parent3(L_p3, P);

                cout << "Resep berhasil ditambahkan!" << endl;
            }

            break;
        }
        case 2: {
            cout << "\n=== DAFTAR RESEP ===" << endl;

            if (L_p3.first == nullptr) {
                cout << "Belum ada resep." << endl;
            } else {
                print_list_parent3(L_p3, false);
            }

            break;
        }
        case 3: {
            string id;

            cout << "\n=== SEARCH RESEP ===" << endl;
            cout << "Masukkan ID Resep: ";
            cin >> id;

            info_parent3 x;
            x.id = id;

            adr_parent3 P = find_element_parent3(L_p3, x);

            if (P == nullptr) {
                cout << "Resep tidak ditemukan!" << endl;
            } else {
                cout << "\nResep ditemukan!" << endl;
            print_data(P->info, false);
            }

            break;
        }
        case 4: {
            string id_parent;

            cout << "\n=== TAMBAH OBAT KE RESEP ===" << endl;
            cout << "Masukkan ID Resep: ";
            cin >> id_parent;

            info_parent3 x;
            x.id = id_parent;

            adr_parent3 P = find_element_parent3(L_p3, x);

            if (P == nullptr) {
                cout << "Resep tidak ditemukan!" << endl;
            } else {
                cout << "\nMasukkan ID Obat: ";
                cin >> x_c3.id;

            if (find_element_child3(P->child, x_c3) != nullptr) {
                cout << "Obat dengan ID tersebut sudah ada dalam resep!" << endl;
            } else {
                cout << "Masukkan Nama Obat: ";
                getline(cin >> ws, x_c3.nama);

                cout << "Masukkan Harga Obat: ";
                cin >> x_c3.harga;

                cout << "Masukkan Jumlah Obat: ";
                cin >> x_c3.jumlah;

                P_c3 = alokasi_child3(x_c3);
                add_child3(P, P_c3);

                cout << "Obat berhasil ditambahkan ke resep!" << endl;
                }
            }

            break;
        }
        case 5: {
            string id_parent;

            cout << "\n=== DAFTAR OBAT DALAM RESEP ===" << endl;
            cout << "Masukkan ID Resep: ";
            cin >> id_parent;

            info_parent3 x;
            x.id = id_parent;

            adr_parent3 P = find_element_parent3(L_p3, x);

            if (P == nullptr) {
                cout << "Resep tidak ditemukan!" << endl;
            } else {
                cout << "\nDaftar obat dalam resep "
                     << P->info.id << ":" << endl;

                print_list_child3(P->child, true);
            }

            break;
        }
        case 6: {
            string id_parent;
            string id_child;

            cout << "\n=== CARI OBAT DALAM RESEP ===" << endl;

            cout << "Masukkan ID Resep: ";
            cin >> id_parent;

            info_parent3 x;
            x.id = id_parent;

            adr_parent3 P = find_element_parent3(L_p3, x);

            if (P == nullptr) {
                cout << "Resep tidak ditemukan!" << endl;
            } else {
                cout << "Masukkan ID Obat: ";
                cin >> id_child;

                info_child3 y;
                y.id = id_child;

                adr_child3 C = find_element_child3(P->child, y);

                if (C == nullptr) {
                    cout << "Obat tidak ditemukan dalam resep!" << endl;
                } else {
                    cout << "\nObat berhasil ditemukan!" << endl;
                    print_data(C->info, true);
                }
            }

            break;
        }
        case 7: {
            string id_parent;
            string id_child;

            cout << "\n=== HAPUS OBAT DARI RESEP ===" << endl;

            cout << "Masukkan ID Resep: ";
            cin >> id_parent;

            info_parent3 x;
            x.id = id_parent;

            adr_parent3 P = find_element_parent3(L_p3, x);

            if (P == nullptr) {
                cout << "Resep tidak ditemukan!" << endl;
            } else {
                cout << "Masukkan ID Obat yang ingin dihapus: ";
                cin >> id_child;

                info_child3 y;
                y.id = id_child;

                adr_child3 C = find_element_child3(P->child, y);

                if (C == nullptr) {
                    cout << "Obat tidak ditemukan dalam resep!" << endl;
                } else {
                    remove_child3(P, C);
                    delete C;

                    cout << "Obat berhasil dihapus dari resep!" << endl;
                }
            }

            break;
        }
        case 8: {
            string id;

            cout << "Masukkan ID resep yang ingin dihapus: ";
            cin >> id;

            hapus_resep3(L_p3, id);

            break;
        }
        case 9: {
            cout << "\n=== SELURUH DATA RESEP APOTEK ===" << endl;

            if (L_p3.first == nullptr) {
                cout << "Belum ada resep." << endl;
            } else {
                print_list_parent3(L_p3, true);
            }

            break;
        }
        case 0:
            cout << "Kembali ke menu utama.\n";
            break;
        default:
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
