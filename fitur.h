#ifndef FITUR_H
#define FITUR_H

#include "mll.h"
#include "bst.h"

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Produk dihapus dari BST dan MLL jika toko serta kode produk ditemukan.
bool hapusProdukMarketplace(ListToko &L, BST &root, string idToko, string kodeProduk);

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Semua indeks produk toko dihapus dari BST, lalu toko dan seluruh produknya dihapus dari MLL.
bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko);

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Semua produk stok 0 pada toko terpilih dihapus dari MLL dan BST; mengembalikan jumlah yang dihapus.
int hapusProdukStokNolMarketplace(ListToko L, BST &root, string idToko);

// I.S. L adalah list toko.
// F.S. Mengembalikan toko dengan nilai stok tertinggi dan mengisi nilaiTerbesar.
ElmToko* tokoNilaiStokTerbesar(ListToko L, long long &nilaiTerbesar);

// I.S. root adalah BST dan L adalah list toko yang sinkron dengan BST.
// F.S. Menampilkan produk pada rentang harga beserta toko pemiliknya.
void tampilkanRentangHargaMarketplace(BST root, ListToko L, long long minHarga, long long maksHarga);

// I.S. root adalah BST.
// F.S. Mengembalikan jumlah produk yang harganya berada dalam rentang tersebut.
int hitungProdukRentangBST(BST root, long long minHarga, long long maksHarga);

#endif
