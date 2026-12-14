#include "../tipe_data.h"
#include "menu3.h"
#include "parent3.h"
#include "child3.h"


void menu_3(List_parent3 &L_p3) {

    adr_parent3 P_p3;
    adr_child3 P_c3;


    info_parent3 x_p3;
    info_child3 x_c3;

    create_list_parent3(L_p3);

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
        case 1:
            cout << "\n=== INSERT PARENT ===\n";
            terima_data(x_p3, true);
            if (find_element_parent3(L_p3, x_p3) != nullptr) {
                cout << "Gagal: ID Penumpang sudah terdaftar.\n";
            } else {
                P_p3 = alokasi_parent3(x_p3);
                insert_last_parent3(L_p3, P_p3);
                cout << "Parent berhasil ditambahkan.\n";
            }
            break;
        case 2:
            cout << "\n=== SHOW LIST PARENT ===\n";
            print_list_parent3(L_p3, true);
            cin.ignore(); 
            cin.get(); 
            break;
        case 3:
            cout << "\n=== SEARCH PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 != nullptr) {
                cout << "Parent ditemukan:\n";
                print_data(P_p3->info, true);
                cin.get();
            } else {
                cout << "Parent tidak ditemukan.\n";
            }
            break;
        case 4:
            cout << "\n=== ADD CHILD KE PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                terima_data(x_c3, true);
                if (find_element_child3(P_p3, x_c3) != nullptr) {
                    cout << "Gagal: ID Bagasi sudah ada pada Parent ini.\n";
                } else {
                    P_c3 = alokasi_child3(x_c3);
                    insert_last_child3(P_p3, P_c3);
                    cout << "Child berhasil ditambahkan.\n";
                }
            }
            break;
        case 5:
            cout << "\n=== SHOW CHILD DALAM PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                cout << "Child milik Parent " << P_p3->info.id_penumpang << ":\n";
                print_list_child3(P_p3, true);
            }
            cin.ignore();
            cin.get();
            break;
        case 6:
            cout << "\n=== SEARCH CHILD DALAM PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                terima_data(x_c3, false);
                P_c3 = find_element_child3(P_p3, x_c3);
                if (P_c3 != nullptr) {
                    cout << "Child ditemukan:\n";
                    print_data(P_c3->info, true);
                } else {
                    cout << "Child tidak ditemukan pada Parent tersebut.\n";
                }
            }
            break;
        case 7:
            cout << "\n=== REMOVE CHILD DARI PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                terima_data(x_c3, false);
                P_c3 = find_element_child3(P_p3, x_c3);
                if (P_c3 == nullptr) {
                    cout << "Child tidak ditemukan.\n";
                } else {
                    delete_child3(P_p3, P_c3);
                    cout << "Child berhasil dihapus.\n";
                }
            }
            break;
        case 8:
            cout << "\n=== DELETE PARENT ===\n";
            terima_data(x_p3, false);
            P_p3 = find_element_parent3(L_p3, x_p3);
            if (P_p3 == nullptr) {
                cout << "Parent tidak ditemukan.\n";
            } else {
                delete_parent3(L_p3, P_p3);
                cout << "Parent berhasil dihapus.\n";
            }
            break;
        case 9:
        {
            cout << "\n=== PRINT ALL ===\n";
            adr_parent3 q = L_p3.first;
            while (q != nullptr) {
                print_data(q->info, true);
                cout << "Child milik Parent " << q->info.id_penumpang << ":\n";
                print_list_child3(q, true);
                q = q->next;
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