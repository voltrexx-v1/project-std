#ifndef FITUR_H
#define FITUR_H

#include "bst.h"

// Operasi yang harus menjaga MLL dan BST tetap sinkron.

// I.S. L dan root sinkron. F.S. Produk ditambahkan ke toko (insert last) dan ke BST,
//      jika toko ada dan kode produk belum dipakai di seluruh marketplace.
bool tambahProdukMarketplace(ListToko L, BST &root, string idToko, InfoProduk info);

// I.S. L dan root sinkron. F.S. Produk dihapus dari BST dan dari child list toko.
bool hapusProdukMarketplace(ListToko L, BST &root, string idToko, string kode);

// I.S. L dan root sinkron. F.S. Semua produk toko dihapus dari BST, lalu toko dihapus dari MLL.
bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko);

// I.S. L dan root sinkron. F.S. Semua produk stok 0 milik toko dihapus dari MLL dan BST;
//      mengembalikan jumlah produk yang dihapus.
int hapusProdukStokNol(ListToko L, BST &root, string idToko);

// I.S. L terdefinisi. F.S. Mengembalikan toko dengan total nilai stok tertinggi (NULL jika kosong),
//      nilaiMax berisi nilainya.
ElmToko* tokoNilaiStokTertinggi(ListToko L, long long &nilaiMax);

#endif
