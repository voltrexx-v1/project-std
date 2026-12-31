#ifndef FITUR_H
#define FITUR_H

#include "bst.h"

adrProduk searchProdukDiToko(adrToko T, string kode);
double hitungNilaiStok(adrToko T);

bool tambahProdukMarketplace(ListToko &L, BST &root, string idToko, Produk info);
bool hapusProdukMarketplace(ListToko &L, BST &root, string idToko, string kode);
bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko);
int hapusProdukStokNol(ListToko &L, BST &root, string idToko);

adrToko tokoNilaiStokTertinggi(ListToko L, double &nilaiMax);
void tampilkanTokoNilaiStokTertinggi(ListToko L);

#endif
