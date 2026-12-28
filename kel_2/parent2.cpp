#include "parent2.h"
#include "relasi2.h"

void create_list_parent2(List_parent2 &L)
{
    L.first = nullptr;
}

adr_parent2 alokasi_parent2(info_parent2 x)
{
    adr_parent2 P = new elm_parent2;
    P->info = x;
    P->next = nullptr;
    return P;
}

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

void delete_last_parent2(List_parent2& L, adr_parent2(&P)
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

adr_parent2 find_element_parent2(List_parent2 L, info_parent2 x)
{
    adr_parent2 P = L.first;
    while (P != nullptr && P->info.id != x.id) {
        P = P->next;
    }
    return P;
}
