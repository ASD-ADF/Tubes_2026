#include "child2.h"

void create_list_child2(List_child2 &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adr_child2 alokasi_child2(info_child2 x) {
    adr_child2 P = new elm_child2;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    P->dokter = nullptr;
    return P;
}

void insert_last_child2(List_child2 &L, adr_child2 P) {
    if (find_element_child2(L, P->info) != nullptr) {
        cout << "ID kunjungan sudah dipakai" << endl;
    } else {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            P->prev = L.last;
            L.last->next = P;
        }
        L.last = P;
    }
}

void delete_first_child2(List_child2 &L, adr_child2 &P) {
    P = L.first;
    if (P != nullptr) {
        delete_child2(L, P);
    }
}

void delete_last_child2(List_child2 &L, adr_child2 &P) {
    P = L.last;
    if (P != nullptr) {
        delete_child2(L, P);
    }
}

void delete_child2(List_child2 &L, adr_child2 &P) {
    if (P != nullptr && L.first != nullptr) {
        if (P->prev != nullptr) {
            P->prev->next = P->next;
        } else {
            L.first = P->next;
        }
        if (P->next != nullptr) {
            P->next->prev = P->prev;
        } else {
            L.last = P->prev;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void print_list_child2(List_child2 L, bool all) {
    for (adr_child2 P = L.first; P != nullptr; P = P->next) {
        print_data(P->info, all);
    }
}

void print_mundur_child2(List_child2 L, bool all) {
    for (adr_child2 P = L.last; P != nullptr; P = P->prev) {
        print_data(P->info, all);
    }
}

adr_child2 find_element_child2(List_child2 L, info_child2 x) {
    adr_child2 P = L.first;
    while (P != nullptr && P->info.id != x.id) {
        P = P->next;
    }
    return P;
}

void hubungkan_dokter_child2(adr_child2 P, adr_dokter D) {
    if (P != nullptr && D != nullptr) {
        P->dokter = D;
    }
}
