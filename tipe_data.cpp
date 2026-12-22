#include "tipe_data.h"

#include <cstdlib>
#include <sstream>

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
    x.id = baca_teks();
    cout << "Hari pinjam: ";
    x.hari_pinjam = baca_angka();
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
    x.id = baca_teks();
    cout << "Nama: ";
    x.nama = baca_teks();
    cout << "Alamat: ";
    x.alamat = baca_teks();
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
    x.id = baca_teks();
    cout << "Judul: ";
    x.judul = baca_teks();
    cout << "Penulis: ";
    x.penulis = baca_teks();
    cout << "Penerbit: ";
    x.penerbit = baca_teks();
    cout << "Tahun terbit: ";
    x.tahun_terbit = baca_angka();
    cout << "Kategori: ";
    x.kategori = baca_teks();
    cout << "Stok: ";
    x.stok = baca_angka();
}

// Input dibaca per baris supaya spasi atau salah ketik tidak merusak input berikutnya.
string baca_teks() {
    string s;
    if (!getline(cin >> ws, s)) exit(0);  // input habis: keluar, jangan loop
    return s.substr(0, s.find_last_not_of(" \t\r") + 1);
}

int baca_angka() {
    while (true) {
        istringstream in(baca_teks());
        int x;
        char sisa;
        if (in >> x && !(in >> sisa)) return x;
        cout << "Masukkan angka: ";
    }
}
