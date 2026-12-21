#include "tipe_data.h"

void print_data(info_child2 x, bool all) {
    cout << "ID: " << x.id << endl;
    cout << "Hari pinjam: " << x.hari_pinjam << endl;
    if (x.sudah_kembali) {
        cout << "Status: Dikembalikan" << endl;
    } else {
        cout << "Status: Dipinjam" << endl;
    }
    cout << endl;
}

void terima_data(info_child2 &x, bool all) {
    cout << "ID peminjaman: ";
    cin >> x.id;
    cout << "Hari pinjam: ";
    cin >> x.hari_pinjam;
    x.sudah_kembali = false;
}

void print_data(info_parent2 x, bool all) {
    cout << "ID: " << x.id << endl;
    cout << "Nama: " << x.nama << endl;
    cout << "Alamat: " << x.alamat << endl;
    cout << endl;
}

void terima_data(info_parent2 &x, bool all) {
    cout << "ID anggota: ";
    cin >> x.id;
    cout << "Nama: ";
    cin >> x.nama;
    cout << "Alamat: ";
    cin >> x.alamat;
}

void print_data(info_child3 x, bool all) {
    cout << "ID: " << x.id << endl;
    cout << "Judul: " << x.judul << endl;
    cout << "Penulis: " << x.penulis << endl;
    cout << "Penerbit: " << x.penerbit << endl;
    cout << "Tahun terbit: " << x.tahun_terbit << endl;
    cout << "Kategori: " << x.kategori << endl;
    cout << "Stok: " << x.stok << endl;
    cout << endl;
}

void terima_data(info_child3 &x, bool all) {
    cout << "ID buku: ";
    cin >> x.id;
    cout << "Judul: ";
    cin >> x.judul;
    cout << "Penulis: ";
    cin >> x.penulis;
    cout << "Penerbit: ";
    cin >> x.penerbit;
    cout << "Tahun terbit: ";
    cin >> x.tahun_terbit;
    cout << "Kategori: ";
    cin >> x.kategori;
    cout << "Stok: ";
    cin >> x.stok;
}