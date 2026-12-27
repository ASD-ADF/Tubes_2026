#include "tipe_data.h"

void print_data(info_parent3 x, bool all){
    cout << "[" << x.id << "]";
    if (all) {
        cout << " Tanggal: " << x.tanggal << " | Dokter: " << x.dokter;
    }
    cout << endl;
}

void terima_data(info_parent3 &x, bool all){
    cout << "Nomor Resep: ";
    cin >> x.id;
    if (all) {
        cout << "Tanggal (YYYY-MM-DD): ";
        cin >> x.tanggal;
        cout << "Nama Dokter: ";
        getline(cin >> ws, x.dokter);
    }
}

void print_data(info_child3 x, bool all){
    cout << "   - [" << x.id << "]";
    if (all) {
        cout << " " << x.nama << " | Harga: " << x.harga << " | Jumlah: " << x.jumlah;
    }
    cout << endl;
}

void terima_data(info_child3 &x, bool all){
    cout << "Kode Obat: ";
    cin >> x.id;
    if (all) {
        cout << "Nama Obat: ";
        getline(cin >> ws, x.nama);
        cout << "Harga: ";
        cin >> x.harga;
        cout << "Jumlah: ";
        cin >> x.jumlah;
    }
}
