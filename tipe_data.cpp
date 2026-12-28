#include "tipe_data.h"

void print_data(info_parent2 x, bool all)
{
    cout << "ID: " << x.id << endl;
}

void terima_data(info_parent2& x, bool all)
{
    cout << "Masukkan ID parent: " << endl;
    cin >> x.id;
}

void print_data(info_child2 x, bool all)
{
    cout << "ID: " << x.id << endl;
}

void terima_data(info_child2& x, bool all)
{
    cout << "Masukkan ID child: " << endl;
    cin >> x.id;
}
