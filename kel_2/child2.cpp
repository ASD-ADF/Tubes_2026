#include "child2.h"

void create_list_child2(List_child2 &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adr_child2 alokasi_child2(info_child2 x) {
    adr_child2 P = new elm_child2;
    P->info = x;
    P->buku = nullptr;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasi_child2(adr_child2 &P) {
    delete P;
    P = nullptr;
}

void insert_first_child2(List_child2 &L, adr_child2 P) {
    if (find_element_child2(L, P->info) != nullptr) {
        cout << "ID sudah ada!" << endl;
        return;
    }
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insert_last_child2(List_child2 &L, adr_child2 P) {
    if (find_element_child2(L, P->info) != nullptr) {
        cout << "ID sudah ada!" << endl;
        return;
    }
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delete_first_child2(List_child2 &L, adr_child2 &P) {
    P = L.first;
    if (P != nullptr) {
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.first = P->next;
            L.first->prev = nullptr;
            P->next = nullptr;
        }
    }
}

void delete_last_child2(List_child2 &L, adr_child2 &P) {
    P = L.last;
    if (P != nullptr) {
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.last = P->prev;
            L.last->next = nullptr;
            P->prev = nullptr;
        }
    }
}

void delete_child2(List_child2 &L, adr_child2 &P) {
    if (P == L.first) {
        delete_first_child2(L, P);
    } else if (P == L.last) {
        delete_last_child2(L, P);
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void print_list_child2(List_child2 L, bool all) {
    adr_child2 P = L.first;
    if (P == nullptr) {
        cout << "List kosong" << endl;
    }
    while (P != nullptr) {
        print_data(P->info, all);
        P = P->next;
    }
}

void print_list_mundur_child2(List_child2 L, bool all) {
    adr_child2 P = L.last;
    if (P == nullptr) {
        cout << "List kosong" << endl;
    }
    while (P != nullptr) {
        print_data(P->info, all);
        P = P->prev;
    }
}

adr_child2 find_element_child2(List_child2 L, info_child2 x) {
    adr_child2 P = L.first;
    while (P != nullptr) {
        if (P->info.id == x.id) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}