#include "menu_integrasi.h"
#include "../kel_2/menu2.h"

void menu_integrasi()
{
    List_parent2 p2;
    List_child2 c2;
    List_rel2 r2;
    create_list_parent2(p2);
    create_list_child2(c2);
    create_list_rel2(r2);

    int pilihan;
    do {
        cout << "\n=== MENU INTEGRASI ===\n";
        cout << "1. Menu Kelompok 1\n";
        cout << "2. Menu Kelompok 2\n";
        cout << "3. Menu Kelompok 3\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
        case 1: cout << "Belum disambungkan.\n"; break;
        case 2: menu_2(p2, c2, r2); break;
        case 3: cout << "Belum disambungkan.\n"; break;
        case 0: cout << "Selesai.\n"; break;
        default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
