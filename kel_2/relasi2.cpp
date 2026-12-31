#include "relasi2.h"

void create_list_rel2(List_rel2& L)
{
    L.first = nullptr;
}

adr_rel2 alokasi_rel2(adr_parent2 parent, adr_child2 child)
{
    adr_rel2 p = new elm_rel2;
    p->parent = parent;
    p->child = child;
    p->next = nullptr;
    return p;
}

void insert_last_rel2(List_rel2& L, adr_rel2 P)
{
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adr_rel2 q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = P;
    }
}

void delete_first_rel2(List_rel2& L, adr_rel2& P)
{
    P = L.first;                        // kalau kosong, P otomatis nullptr
    if (P != nullptr) {
        L.first = P->next;
        P->next = nullptr;
    }
}

void delete_last_rel2(List_rel2& L, adr_rel2& P)
{
    if (L.first == nullptr) {               // list kosong
        P = nullptr;
    } else if (L.first->next == nullptr) {  // hanya 1 elemen
        P = L.first;
        L.first = nullptr;
    } else {                                // lebih dari 1 elemen
        adr_rel2 q = L.first;
        while (q->next->next != nullptr) {
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
}

// Melepas relasi P (yang sudah ditemukan lewat find) dari list
void delete_rel2(List_rel2& L, adr_rel2& P)
{
    if (L.first == nullptr || P == nullptr) {
        cout << "List kosong / relasi tidak ditemukan" << endl;
    } else if (P == L.first) {              // P di depan
        delete_first_rel2(L, P);
    } else if (P->next == nullptr) {        // P di belakang
        delete_last_rel2(L, P);
    } else {                                // P di tengah
        adr_rel2 q = L.first;
        while (q->next != nullptr && q->next != P) {
            q = q->next;
        }
        if (q->next == P) {
            q->next = P->next;
            P->next = nullptr;
        }
    }
}

// all = false -> hanya data parent
// all = true  -> data parent + child
void print_list_rel2(List_rel2 L, bool all)
{
    adr_rel2 p = L.first;
    if (p == nullptr) {
        cout << "List relasi kosong." << endl;
    } else {
        while (p != nullptr) {
            cout << "parent : ";
            print_data(p->parent->info, all);
            if (all) {
                cout << "child  : ";
                print_data(p->child->info, all);
            }
            cout << "--------------------" << endl;
            p = p->next;
        }
    }
}

// Mencari relasi parent-child.
// Kalau salah satu diisi nullptr, bagian itu dianggap "bebas":
//   find_element_rel2(L, P, C)       -> relasi tepat P dan C
//   find_element_rel2(L, P, nullptr) -> relasi pertama milik P
//   find_element_rel2(L, nullptr, C) -> relasi milik C
adr_rel2 find_element_rel2(List_rel2 L, adr_parent2 parent, adr_child2 child)
{
    adr_rel2 p = L.first;
    while (p != nullptr &&
           !((parent == nullptr || p->parent == parent) &&
             (child == nullptr || p->child == child))) {
        p = p->next;
    }
    return p;
}

// ===== fungsi tambahan (dipakai menu2.cpp) =====

void print_child_of_parent2(List_rel2 L, adr_parent2 parent)
{
    adr_rel2 p = L.first;
    int i = 1;
    while (p != nullptr) {
        if (p->parent == parent) {
            cout << "     " << i << ". ";
            print_data(p->child->info, true);
            i++;
        }
        p = p->next;
    }
    if (i == 1) {
        cout << "     (belum ada kunjungan)\n";
    }
}

int count_child_of_parent2(List_rel2 L, adr_parent2 parent)
{
    int n = 0;
    adr_rel2 p = L.first;
    while (p != nullptr) {
        if (p->parent == parent) {
            n++;
        }
        p = p->next;
    }
    return n;
}

// Telusur riwayat MAJU: dari kunjungan paling awal (first) ke paling akhir (last),
// hanya yang terhubung ke pasien 'parent'
void print_riwayat_maju2(List_child2 Lc, List_rel2 Lr, adr_parent2 parent)
{
    adr_child2 c = Lc.first;
    int i = 1;
    while (c != nullptr) {
        if (find_element_rel2(Lr, parent, c) != nullptr) {
            cout << "     " << i << ". ";
            print_data(c->info, true);
            i++;
        }
        c = c->next;
    }
    if (i == 1) {
        cout << "     (belum ada kunjungan)\n";
    }
}

// Telusur riwayat MUNDUR: dari kunjungan paling akhir (last) ke paling awal (first)
void print_riwayat_mundur2(List_child2 Lc, List_rel2 Lr, adr_parent2 parent)
{
    adr_child2 c = Lc.last;
    int i = 1;
    while (c != nullptr) {
        if (find_element_rel2(Lr, parent, c) != nullptr) {
            cout << "     " << i << ". ";
            print_data(c->info, true);
            i++;
        }
        c = c->prev;
    }
    if (i == 1) {
        cout << "     (belum ada kunjungan)\n";
    }
}
