#ifndef MENU_INTEGRASI_H
#define MENU_INTEGRASI_H

#include "main_struct.h"
#include "modul_toko/toko.h"
#include "modul_pembeli/pembeli.h"
#include "modul_kurir/kurir.h"

void seed_data_awal(List_toko &LT, List_pembeli &LP, List_kurir &LK);
void menu_modul_integrasi(List_toko &LT, List_pembeli &LP, List_kurir &LK);

#endif
