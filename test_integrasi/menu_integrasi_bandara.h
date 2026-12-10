#ifndef MENU_INTEGRASI_H
#define MENU_INTEGRASI_H

#include "main_struct.h"
#include "modul_rute/rute.h"
#include "modul_armada/pesawat.h"
#include "modul_reservasi/booking.h"

void seed_data_awal(List_rute &LR, List_pesawat &LP, List_booking &LB);
void menu_modul_integrasi(List_rute &LR, List_pesawat &LP, List_booking &LB);

#endif


