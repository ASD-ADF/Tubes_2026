#include "child1.h"
void create_list_child1(List_child1 &L) {
    L.first = nullptr;
}

adr_child1 alokasi_child1(info_child1 x) {
    adr_child1 P = new elm_child1;
    if (P != nullptr) {
        P->info = x;
        P->next = nullptr;
    }
    return P;
}

void insert_last_child1(List_child1 &L, adr_child1 P) {
    if (P != nullptr && find_element_child1(L, P->info) == nullptr) {
        if (L.first == nullptr) {
            L.first = P;
        } else {
            adr_child1 Q = L.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

void delete_first_child1(List_child1 &L, adr_child1 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

void delete_last_child1(List_child1 &L, adr_child1 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adr_child1 prec = L.first;
        while (prec->next->next != nullptr) {
            prec = prec->next;
        }
        P = prec->next;
        prec->next = nullptr;
    }
}

void delete_child1(List_child1 &L, adr_child1 &P) {
    if (L.first != nullptr && P != nullptr) {
        if (L.first == P) {
            delete_first_child1(L, P);
        } else {
            adr_child1 prec = L.first;
            while (prec->next != nullptr && prec->next != P) {
                prec = prec->next;
            }
            if (prec->next == P) {
                prec->next = P->next;
                P->next = nullptr;
            } else {
                P = nullptr;
            }
        }
    }
}

void print_list_child1(List_child1 L, bool all) {
    adr_child1 P = L.first;
    while (P != nullptr) {
        print_data(P->info, all);
        P = P->next;
    }
}

adr_child1 find_element_child1(List_child1 L, info_child1 x) {
    adr_child1 P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.id == x.id) {
            found = true;
        } else {
            P = P->next;
        }
    }
    if (!found) {
        P = nullptr;
    }
    return P;
}