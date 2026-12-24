#ifndef PARENT2_H_INCLUDED
#define PARENT2_H_INCLUDED

#include "../tipe_data.h"
#include "child2.h"

#include <iostream>
using namespace std;

typedef struct elm_parent2 *adr_parent2;

struct elm_parent2 {
    info_parent2 info;
    adr_parent2 next;
    List_child2 child;
};

struct List_parent2 {
    adr_parent2 first;
};

void create_list_parent2(List_parent2 &L);

adr_parent2 alokasi_parent2(info_parent2 x);
void dealokasi_parent2(adr_parent2 &P);

void insert_first_parent2(List_parent2 &L, adr_parent2 P);
void insert_last_parent2(List_parent2 &L, adr_parent2 P);

void delete_first_parent2(List_parent2 &L, adr_parent2 &P);
void delete_last_parent2(List_parent2 &L, adr_parent2 &P);
void delete_after_parent2(List_parent2 &L, adr_parent2 prec, adr_parent2 &P);

adr_parent2 search_id_parent2(List_parent2 L, string id);
adr_parent2 search_nama_parent2(List_parent2 L, string nama);

void print_list_parent2(List_parent2 L, bool all);


#endif // PARENT2_H_INCLUDED
