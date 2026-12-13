#include "child3.h"
#include "parent3.h"

adr_child3 alokasi_child3(info_child3 x){
    adr_child3 p = new elm_child3;
    p->info.berat_bagasi = x.berat_bagasi;
    p->info.deskripsi_bagasi = x.deskripsi_bagasi;
    p->info.id_bagasi = x.id_bagasi;
    p->info.jenis_bagasi = x.jenis_bagasi;
    p->next = nullptr;
    return p;
}

void insert_last_child3(adr_parent3 &R, adr_child3 P){
    if (R == nullptr || P == nullptr) {
        return;
    }
    if (R->child == nullptr) {
        R->child = P;
    } else {
        adr_child3 q = R->child;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = P;
    }
}

void delete_first_child3(adr_parent3 &R, adr_child3 &P){
    P = nullptr;
    if (R == nullptr || R->child == nullptr) {
        return;
    }
    P = R->child;
    R->child = P->next;
    P->next = nullptr;
    delete P;
}

void delete_last_child3(adr_parent3 &R, adr_child3 &P){
    P = nullptr;
    if (R == nullptr || R->child == nullptr) {
        return;
    }
    if (R->child->next == nullptr) {
        P = R->child;
        R->child = nullptr;
    } else {
        adr_child3 q = R->child;
        while (q->next->next != nullptr) {
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
    delete P;
}
void delete_child3(adr_parent3 &R, adr_child3 &P){
        if (R == nullptr || R->child == nullptr || P == nullptr) {
        P = nullptr;
        return;
    }
    if (R->child == P) {
        delete_first_child3(R, P);
        return;
    } else {
        adr_child3 q = R->child;
        while (q->next != nullptr && q->next != P) {
            q = q->next;
        }
        if (q->next == P) {
            q->next = P->next;
            P->next = nullptr;
            delete P;
        } else {
            P = nullptr;
        }
    }
}

void print_list_child3(adr_parent3 R, bool all){
    if (R == nullptr || R->child == nullptr) {
        cout << "  (tidak ada child)" << endl;
        return;
    }
    adr_child3 q = R->child;
    while (q != nullptr) {
        print_data(q->info, all);
        q = q->next;
    }
    cin.ignore(); // Clear the input buffer after printing the list
    cin.get(); // Wait for user input before returning to the menu
}

adr_child3 find_element_child3(adr_parent3 R, info_child3 x){
    if (R == nullptr) {
        return nullptr;
    }
    adr_child3 q = R->child;
    while (q != nullptr && q->info.id_bagasi != x.id_bagasi) {
        q = q->next;
    }
    return q;
}