#ifndef MENU_INTEGRASI_H
#define MENU_INTEGRASI_H

#include "main_struct.h"
#include "modul_katalog/rak.h"
#include "modul_sirkulasi/anggota.h"

void seed_data_awal(List_rak &LR, List_anggota &LA);
void menu_modul_integrasi(List_rak &LR, List_anggota &LA);

#endif
