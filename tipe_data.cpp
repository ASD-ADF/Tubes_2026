#include "tipe_data.h"

void print_data(info_child2 x, bool all) {
    cout << "ID: " << x.id << endl;
    cout << "Tanggal pinjam: " << x.tgl_pinjam << endl;
    cout << "Jatuh tempo: " << x.tgl_jatuh_tempo << endl;
    if (x.dikembalikan) {
        cout << "Status: Dikembalikan" << endl;
    } else {
        cout << "Status: Dipinjam" << endl;
    }
    cout << endl;
}

void terima_data(info_child2 &x, bool all) {
    cout << "ID peminjaman: ";
    cin >> x.id;
    cout << "Tanggal pinjam: ";
    cin >> x.tgl_pinjam;
    cout << "Jatuh tempo: ";
    cin >> x.tgl_jatuh_tempo;
    x.dikembalikan = false;
}