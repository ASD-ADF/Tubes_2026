# Tubes_2026
Template Tugas Besar Matakuliah Struktur Data TA 2026/2027-1

## Ketentuan Umum
- Setiap infotype data memiliki string id dan minimal 2 atribut lain
- Struktur ADT infotype beserta mekanisme input output atribut didefinisikan dalam `tipe_data.h` dan `tipe_data.cpp`
- Setiap List melakukan pengecekan duplikat ID sebelum penambahan data baru

## Template Relasi
- folder `kel_1` berisi contoh file dan menu untuk relasi **1-N/M-N dengan list relasi di dalam parent**
  <img src="https://user-images.githubusercontent.com/13241336/36650943-b360956a-1ad8-11e8-93ae-8ad52dce284b.png" alt="M-N dengan list relasi dalam parent" width="400">
- folder `kel_2` berisi contoh file dan menu untuk relasi **M-N dengan list relasi terpisah**
  <img src="https://user-images.githubusercontent.com/13241336/36650941-b240fd3c-1ad8-11e8-98ac-3b67ff175467.png" alt="M-N dengan list relasi terpisah" width="400">
- folder `kel_3` berisi contoh file dan menu untuk relasi **1-N atau M-N tanpa list relasi**
  <img src="https://user-images.githubusercontent.com/13241336/36650938-af7d7db4-1ad8-11e8-8a4d-43d83672f50f.png" alt="1-N tanpa list relasi" width="400">
  <img src="https://user-images.githubusercontent.com/13241336/36650940-b11585f4-1ad8-11e8-9d76-7453248717b0.png" alt="1-N/M-N tanpa list relasi" width="400">
  
(note: hanya contoh, pemilihan tipe relasi akan bergantung pada kasus yang dipilih)

[Dokumen Instruksi](https://telkomuniversityofficial-my.sharepoint.com/:w:/g/personal/anditya_telkomuniversity_ac_id/cQrANYN4sWWqSoOO54gjYUNlEgUDABHn7SL-5cdqR633ncf7dw)

## Pembagian Kelompok
### Struktur Multi-Linked List per Judul

| Judul Proyek Aplikasi | Kelompok & Sub-Modul | Bentuk Struktur Multi-Linked List |
| :--- | :--- | :--- |
| **Sistem Manajemen E-Commerce & Logistik**<br>*(3 Kelompok)* | **Kelompok 1:** Modul Katalog Toko & Produk (`modul_katalog`) | • **Parent:** Doubly Linked List (Toko)<br>• **Child:** Singly Linked List (Produk) |
| | **Kelompok 2:** Modul Pembeli & Keranjang Belanja (`modul_pembeli`) | • **Parent:** Singly Linked List (Pembeli)<br>• **Child:** Doubly Linked List (ItemKeranjang, berelasi pointer Produk*) |
| | **Kelompok 3:** Modul Kurir & Pengiriman Paket (`modul_logistik`) | • **Parent:** Singly Linked List (Kurir)<br>• **Child:** Singly Linked List (Resi, berelasi pointer Pembeli*) |
| **Sistem Manajemen Rumah Sakit**<br>*(3 Kelompok)* | **Kelompok 1:** Manajemen Poli & Dokter (`modul_poli`) | • **Parent:** Doubly Linked List (Poli)<br>• **Child:** Singly Linked List (Dokter) |
| | **Kelompok 2:** Pendaftaran & Rawat Jalan (`modul_pasien`) | • **Parent:** Singly Linked List (Pasien)<br>• **Child:** Doubly Linked List (Kunjungan, berelasi ke Dokter) |
| | **Kelompok 3:** Apotek & Resep Obat (`modul_apotek`) | • **Parent:** Singly Linked List (Resep, berelasi ke Pasien)<br>• **Child:** Singly Linked List (Item Obat) |
| **Sistem Manajemen Maskapai Penerbangan**<br>*(3 Kelompok)* | **Kelompok 1:** Manajemen Rute & Jadwal Penerbangan (`modul_rute`) | • **Parent:** Doubly Linked List (Rute)<br>• **Child:** Singly Linked List (Flight) |
| | **Kelompok 2:** Manajemen Armada Pesawat & Kru (`modul_armada`) | • **Parent:** Singly Linked List (Pesawat)<br>• **Child:** Doubly Linked List (Kru, berelasi ke Flight) |
| | **Kelompok 3:** Reservasi & Bagasi Penumpang (`modul_reservasi`) | • **Parent:** Singly Linked List (Booking, berelasi ke Pesawat)<br>• **Child:** Singly Linked List (Bagasi) |
| **Sistem Manajemen Perpustakaan Digital**<br>*(2 Kelompok)* | **Kelompok 1:** Manajemen Rak & Katalog Buku (`modul_katalog`) | • **Parent:** Doubly Linked List (RakBuku)<br>• **Child:** Singly Linked List (Buku) |
| | **Kelompok 2:** Keanggotaan & Sirkulasi Pinjam (`modul_sirkulasi`) | • **Parent:** Singly Linked List (Anggota)<br>• **Child:** Doubly Linked List (Peminjaman, berelasi pointer Buku*) |

