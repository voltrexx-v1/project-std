#ifndef TOKO_H
#define TOKO_H

#include "produk.h"

struct InfoToko {
    string id;
    string nama;
    string kota;
    double rating;
};

struct ElmToko {
    InfoToko info;
    ElmProduk *firstProduk;
    ElmToko *next;
};

typedef ElmToko* ListToko;

// I.S. info berisi data toko.
// F.S. Menghasilkan node toko baru dengan daftar produk kosong.
ElmToko* alokasiToko(InfoToko info);

// I.S. p menunjuk node toko yang sudah tidak digunakan.
// F.S. Memori node toko dibebaskan dan p menjadi NULL.
void dealokasiToko(ElmToko *&p);

#endif
