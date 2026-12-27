#include "child3.h"

void create_list_child3(List_child3 &L) {
    L.first = nullptr;
}

adr_child3 alokasi_child3(info_child3 x) {
    adr_child3 P = new elm_child3;
    P->info = x;
    P->next = nullptr;
    return P;
}

void insert_last_child3(List_child3 &L, adr_child3 P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adr_child3 Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void delete_first_child3(List_child3 &L, adr_child3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

void delete_last_child3(List_child3 &L, adr_child3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adr_child3 Q = L.first;
        while (Q->next->next != nullptr) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = nullptr;
    }
}

void delete_child3(List_child3 &L, adr_child3 &P) {
    if (P == nullptr || L.first == nullptr) {
        P = nullptr;
    } else if (P == L.first) {
        delete_first_child3(L, P);
    } else {
        adr_child3 Q = L.first;
        while (Q->next != nullptr && Q->next != P) {
            Q = Q->next;
        }
        if (Q->next == P) {
            Q->next = P->next;
            P->next = nullptr;
        } else {
            P = nullptr;
        }
    }
}

void print_list_child3(List_child3 L, bool all) {
    if (L.first == nullptr) {
        cout << "   (belum ada obat)" << endl;
    } else {
        adr_child3 P = L.first;
        while (P != nullptr) {
            print_data(P->info, all);
            P = P->next;
        }
    }
}

adr_child3 find_element_child3(List_child3 L, info_child3 x) {
    adr_child3 P = L.first;
    while (P != nullptr && P->info.id != x.id) {
        P = P->next;
    }
    return P;
}

