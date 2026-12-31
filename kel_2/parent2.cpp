#include "parent2.h"
#include "relasi2.h"

// I.S : List L terdefinisi, isinya belum tentu terinisialisasi.
// F.S : List L kosong (L.first = nullptr)
void create_list_parent2(List_parent2 &L)
{
    L.first = nullptr;
}

// I.S : Data pasien x sudah terisi
// F.S : Terbentuk node baru P berisi info x dan next = nullptr. Fungsi mengembalikan alamat P.
adr_parent2 alokasi_parent2(info_parent2 x)
{
    adr_parent2 P = new elm_parent2;
    P->info = x;
    P->next = nullptr;
    return P;
}

// I.S : List L mungkin kosong. Node P sudah dialokasi.
// F.S : Node P menjadi elemen terakhir list L. Kalau L kosong, P menjadi first
void insert_last_parent2(List_parent2& L, adr_parent2 P)
{
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adr_parent2 q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = P;
    }
}

// I.S : List L mungkin ksoong
// F.S : Kalau L tidak kosong, elemen pertama dilepas dari list dan alamatnya disimpan di P,
// first bergeser ke elemen berikutnya, dan P->next = nullptr. Kalau L kosong, P bernilai nullptr
void delete_first_parent2(List_parent2& L, adr_parent2 &P)
{
    if (L.first == nullptr) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

// I.S : List L mungkin kosong
// F.S : Kalau L tidak kosong, elemen terakhir dilepas dari list dan alamatnya disimpan di P.
// Kalau L hanya berisi satu elemen, list menjadi kosong. Kalau L kosong, P bernilai nullptr
void delete_last_parent2(List_parent2& L, adr_parent2(&P))
{
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adr_parent2 prec = L.first;
        while (prec->next->next != nullptr) {
            prec = prec->next;
        }
        P = prec->next;
        prec->next = nullptr;
    }
}

// I.S : List L mungkin kosong. P dalah alamat node yang akan dihapus.
// F.S : Kalau L tidak kosong dan P valid, node P dilepas dari list di posisi mana pun (awal, tengah, atau akhir),
// dan P->next = nullptr. Kalau L kosong atau P nullptr, tampil pesan "List kosong / data tidak ditemukan" dan list tidak berubah.
void delete_parent2(List_parent2& L, adr_parent2 &P)
{
    if (L.first == nullptr || P == nullptr) {
        cout << "List kosong / data tidak ditemukan\n";
    } else if (P == L.first) {
        delete_first_parent2(L, P);
    } else if (P->next == nullptr) {
        delete_last_parent2(L, P);
    } else {
        adr_parent2 prec = L.first;
        while (prec->next != P) {
            prec = prec->next;
        }
        prec->next = P->next;
        P->next = nullptr;
    }
}
 // I.S : List L kosong
 // F.S : Kalau L tidak kosong, semua pasien ditampilkan bernomor dari elemen pertama sampai terakhir. Kalau all bernilai true,
 // atribut lengkap ikut ditampilkan, kalau tidak hanya ID. Kalau L kosong, tampil "List pasien kosong." List tidak berub
void print_list_parent2(List_parent2 L, bool all)
{
    if (L.first == nullptr) {
        cout << "List pasien kosong.\n";
    } else {
        adr_parent2 P = L.first;
        int i = 1;
        while (P != nullptr) {
            cout << i << ". ";
            print_data(P->info, all);
            P = P->next;
            i++;
        }
    }
}

// I.S : List L mungkin kosong. Data x berisi ID yang dicari.
// F.S : Mengembalikan alamat node yang ID-nya sama dengan x.id, atau nullptr kalau tidak ada. List tidak berubah.
adr_parent2 find_element_parent2(List_parent2 L, info_parent2 x)
{
    adr_parent2 P = L.first;
    while (P != nullptr && P->info.id != x.id) {
        P = P->next;
    }
    return P;
}
