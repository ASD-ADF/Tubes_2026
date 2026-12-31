#include "tipe_data.h"

// ================= Kelompok 2 : modul_pasien =================

// all = true  -> tampilkan semua atribut
// all = false -> tampilkan ID saja
void print_data(info_parent2 x, bool all)
{
    cout << "[" << x.id << "]";
    if (all) {
        cout << " " << x.nama
             << " | Umur: " << x.umur
             << " | Alamat: " << x.alamat;
    }
    cout << endl;
}

// input atribut selain ID (dipakai setelah ID lolos cek duplikat)
void terima_detail(info_parent2 &x)
{
    cout << "Nama        : ";
    getline(cin >> ws, x.nama);
    cout << "Umur        : ";
    cin >> x.umur;
    cout << "Alamat      : ";
    getline(cin >> ws, x.alamat);
}

// all = false -> input ID saja (untuk cari / hapus)
// all = true  -> input ID + semua atribut lain
void terima_data(info_parent2 &x, bool all)
{
    cout << "ID Pasien   : ";
    cin >> x.id;
    if (all) {
        terima_detail(x);
    }
}

void print_data(info_child2 x, bool all)
{
    cout << "[" << x.id << "]";
    if (all) {
        cout << " Tgl: " << x.tanggal
             << " | Keluhan: " << x.keluhan
             << " | Dokter: " << x.id_dokter;
    }
    cout << endl;
}

void terima_detail(info_child2 &x)
{
    cout << "Tanggal     : ";
    cin >> x.tanggal;
    cout << "Keluhan     : ";
    getline(cin >> ws, x.keluhan);
    cout << "ID Dokter   : ";
    cin >> x.id_dokter;
}

void terima_data(info_child2 &x, bool all)
{
    cout << "ID Kunjungan: ";
    cin >> x.id;
    if (all) {
        terima_detail(x);
    }
}
