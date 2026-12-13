#include "parent3.h"
#include "child3.h"

void create_list_parent3(List_parent3 &L) {
    L.first = NULL;
}
adr_parent3 alokasi_parent3(info_parent3 x) {
    adr_parent3 p = new elm_parent3;
    p->info.id_penumpang = x.id_penumpang;
    p->info.nama_penumpang = x.nama_penumpang;
    p->info.umur = x.umur;
    p->info.nomor_kursi = x.nomor_kursi;
    p->info.kelas = x.kelas;
    p->next = NULL;
    p->child = NULL;
    p->pesawat = NULL; // Initialize the pointer to the corresponding parent in kel_2 to NULL
    return p;
}

void insert_last_parent3(List_parent3 &L, adr_parent3 P) {
    adr_parent3 q;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = P;
    }
}

void delete_first_parent3(List_parent3 &L, adr_parent3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
    delete P;
}
void delete_last_parent3(List_parent3 &L, adr_parent3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adr_parent3 q = L.first;
        while (q->next->next != nullptr) {
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
    delete P;
}
void delete_parent3(List_parent3 &L, adr_parent3 &P) {
    if (L.first == nullptr || P == nullptr) {
        return;
    }
    if (L.first == P) {
        L.first = P->next;
        P->next = nullptr;
    } else {
        adr_parent3 q = L.first;
        while (q->next != nullptr && q->next != P) {
            q = q->next;
        }
        if (q->next == P) {
            q->next = P->next;
            P->next = nullptr;
        }
    }
    delete P;
}

void print_list_parent3(List_parent3 L, bool all) {
    if (L.first == nullptr) {
        cout << "  (tidak ada parent)" << endl;
        return;
    }
    adr_parent3 q = L.first;
    while (q != nullptr) {
        print_data(q->info, all);
        q = q->next;
    }
    cin.ignore(); // Clear the input buffer after printing the list
    cin.get(); // Wait for user input before returning to the menu
}

adr_parent3 find_element_parent3(List_parent3 L, info_parent3 x) {
    adr_parent3 p = L.first;
    while (p != nullptr && p->info.id_penumpang != x.id_penumpang) {
        p = p->next;
    }
    return p;
}

void add_child3(adr_parent3 &R, adr_child3 K) {
    
    if (R->child == nullptr) {
        R->child = K;
    } else {
        adr_child3 q;
        q = R->child;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = K;
    }
}
void remove_child3(adr_parent3 &R, adr_child3 &K) {
    if (R->child == nullptr) {
        K = nullptr;
    } else if (R->child == K) {
        R->child = K->next;
        K->next = nullptr;
    } else {
        adr_child3 q = R->child;
        while (q->next != nullptr && q->next != K) {
            q = q->next;
        }
        if (q->next == K) {
            q->next = K->next;
            K->next = nullptr;
        }
    }
}

void set_pesawat_parent3(adr_parent3 &P, adr_parent2 pesawat) {
    if (P != nullptr) {
        P->pesawat = pesawat;
    }
}