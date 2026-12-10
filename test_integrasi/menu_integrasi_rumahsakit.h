#ifndef MENU_INTEGRASI_H
#define MENU_INTEGRASI_H

#include "main_struct.h"
#include "modul_poli/poli.h"
#include "modul_pasien/pasien.h"
#include "modul_apotek/obat.h"

void seed_data_awal(List_poli &LP, List_pasien &LPas, List_obat &LO);
void menu_modul_integrasi(List_poli &LP, List_pasien &LPas, List_obat &LO);

#endif
