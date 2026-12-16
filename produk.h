#ifndef PRODUK_H
#define PRODUK_H

#include <iostream>
#include <string>

using namespace std;

struct InfoProduk {
    string kode;
    string nama;
    string kategori;
    long long harga;
    int stok;
};

struct ElmProduk {
    InfoProduk info;
    ElmProduk *next;
};

// I.S. info berisi data produk.
// F.S. Menghasilkan node produk baru atau NULL jika alokasi gagal.
ElmProduk* alokasiProduk(InfoProduk info);

// I.S. p menunjuk node produk yang sudah tidak digunakan.
// F.S. Memori node produk dibebaskan dan p menjadi NULL.
void dealokasiProduk(ElmProduk *&p);

// I.S. p boleh NULL atau menunjuk node produk yang valid.
// F.S. Informasi produk ditampilkan jika p tidak NULL.
void tampilkanInfoProduk(ElmProduk *p);

#endif
