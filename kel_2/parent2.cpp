#include "parent2.h"
#include "relasi2.h"

void create_list_parent2(List_parent2 &L){
    L.first = nullptr;
}

adr_parent2 alokasi_parent2(info_parent2 x){
    adr_parent2 P = new elm_parent2;
    P->info = x;
    P->next = nullptr;
    create_list_child2(P->child);
    return P;
}

void dealokasi_parent2(adr_parent2 &P){
    if (P != nullptr){
        delete P;
        P = nullptr;
    }
}

void insert_first_parent2(List_parent2 &L, adr_parent2 P){
    if (P != nullptr){
        P->next = L.first;
        L.first = P;
    }
}

void insert_last_parent2(List_parent2 &L, adr_parent2 P){
   if (P == nullptr){
    return;
   }
   P->next = nullptr;
    if (L.first == nullptr){
     L.first = P;
    } else {
     adr_parent2 Q = L.first;
     while (Q->next != nullptr){
          Q = Q->next;
     }
     Q->next = P;
    }
}

void delete_first_parent2(List_parent2 &L, adr_parent2 &P){
    if (L.first == nullptr){
        P = nullptr;
        return;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

void delete_last_parent2(List_parent2 &L, adr_parent2 &P){
    if (L.first == nullptr){
        P = nullptr;
        return;
    } else if (L.first->next == nullptr){
        P = L.first;
        L.first = nullptr;
    } else {
        adr_parent2 Q = L.first;
        while (Q->next->next != nullptr){
            Q = Q->next;
        }
        P = Q->next;
        Q->next = nullptr;
    }
}

adr_parent2 search_id_parent2(List_parent2 L, string id){
    adr_parent2 P = L.first;
    while (P != nullptr){
        if (P->info.id == id){
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adr_parent2 search_nama_parent2(List_parent2 L, string nama){
    adr_parent2 P = L.first;
    while (P != nullptr){
        if (P->info.nama == nama){
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void delete_parent2(List_parent2 &L, adr_parent2 &P){
    if (L.first == nullptr || P == nullptr){
        return;
    }
    if (L.first == P){
        delete_first_parent2(L, P);
        return;
    } else {
        adr_parent2 Q = L.first;
        while (Q->next != nullptr && Q->next != P){
            Q = Q->next;
        }

        if (Q->next == P){
            Q->next = P->next;
            P->next = nullptr;
        } else {
            P = nullptr; // Element not found
        }
    }
}

void print_list_parent2(List_parent2 L, bool all){
    adr_parent2 P = L.first;

    if (P == nullptr){
        cout << "List kosong." << endl;
        return;
    }

    while (P != nullptr){
        print_data(P->info, all);
        P = P->next;
    }
}