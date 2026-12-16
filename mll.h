#ifndef MLL_H
#define MLL_H

#include "toko.h"

// I.S. L boleh berisi list toko atau NULL.
// F.S. L menjadi list toko kosong.
void createListToko(ListToko &L);

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika list kosong.
bool listTokoKosong(ListToko L);

// I.S. L adalah list toko.
// F.S. Mengembalikan alamat toko dengan ID yang dicari atau NULL.
ElmToko* cariToko(ListToko L, string idToko);

// I.S. toko boleh NULL atau menunjuk node toko.
// F.S. Mengembalikan alamat produk dengan kode yang dicari pada toko tersebut atau NULL.
ElmProduk* cariProdukDiToko(ElmToko *toko, string kodeProduk);

// I.S. L adalah list toko.
// F.S. Mengembalikan alamat toko pemilik produk dengan kode tersebut atau NULL.
ElmToko* cariTokoPemilikProduk(ListToko L, string kodeProduk);

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika kode produk sudah dipakai di marketplace.
bool kodeProdukSudahAda(ListToko L, string kodeProduk);

// I.S. L adalah list toko dan info berisi data toko baru.
// F.S. Toko ditambahkan di awal list jika ID belum digunakan.
bool tambahToko(ListToko &L, InfoToko info);

// I.S. toko menunjuk node toko dan info berisi data produk baru.
// F.S. Produk ditambahkan di akhir list child jika kode produk belum ada pada toko.
bool tambahProdukLast(ElmToko *toko, InfoProduk info);

// I.S. L adalah list toko dan info berisi data produk baru.
// F.S. Produk ditambahkan ke toko yang dipilih jika ID toko dan kode produk valid.
bool tambahProdukKeToko(ListToko L, string idToko, InfoProduk info);

// I.S. toko menunjuk node toko atau NULL.
// F.S. Produk dengan kode tertentu dihapus dari child list toko.
bool hapusProdukDariToko(ElmToko *toko, string kodeProduk);

// I.S. L adalah list toko.
// F.S. Toko dengan ID tertentu dihapus beserta seluruh produk di dalamnya.
bool hapusTokoDariList(ListToko &L, string idToko);

// I.S. L adalah list toko.
// F.S. Menampilkan seluruh toko dan seluruh produk pada masing-masing toko.
void tampilkanTokoDanProduk(ListToko L);

// I.S. L adalah list toko.
// F.S. Menampilkan setiap produk beserta toko pemiliknya.
void tampilkanProdukDanPemilik(ListToko L);

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika produk tersebut berada pada toko yang disebutkan.
bool cekRelasiTokoProduk(ListToko L, string idToko, string kodeProduk);

// I.S. toko menunjuk node toko atau NULL.
// F.S. Mengembalikan jumlah produk pada toko tersebut.
int hitungProdukDalamToko(ElmToko *toko);

// I.S. L adalah list toko.
// F.S. Mengembalikan jumlah toko yang memiliki produk dengan kode tersebut (MLL-00 maksimal satu).
int hitungTokoPemilikProduk(ListToko L, string kodeProduk);

// I.S. toko menunjuk node toko atau NULL.
// F.S. Mengembalikan total nilai stok toko (jumlah harga dikali stok setiap produk).
long long hitungNilaiStokToko(ElmToko *toko);

#endif
