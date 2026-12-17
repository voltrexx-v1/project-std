#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

// ===== Child: Produk =====
struct InfoProduk {
    string kode, nama, kategori;
    long long harga;
    int stok;
};
struct ElmProduk {
    InfoProduk info;
    ElmProduk *next;
};

// ===== Parent: Toko (MLL-00: list child langsung di dalam parent) =====
struct InfoToko {
    string id, nama, kota;
    double rating;
};
struct ElmToko {
    InfoToko info;
    ElmProduk *firstProduk;
    ElmToko *next;
};
typedef ElmToko* ListToko;

// I.S. sembarang. F.S. L menjadi list toko kosong.
void createListToko(ListToko &L);

// I.S. L terdefinisi. F.S. Mengembalikan alamat toko dengan id tersebut, atau NULL.
ElmToko* cariToko(ListToko L, string idToko);

// I.S. toko boleh NULL. F.S. Mengembalikan alamat produk di toko tersebut, atau NULL.
ElmProduk* cariProduk(ElmToko *toko, string kode);

// I.S. L terdefinisi. F.S. Mengembalikan toko pemilik produk dengan kode tersebut, atau NULL.
ElmToko* cariTokoPemilik(ListToko L, string kode);

// I.S. L terdefinisi. F.S. Toko dimasukkan di AWAL list (insert first) jika id belum dipakai.
bool insertFirstToko(ListToko &L, InfoToko info);

// I.S. toko tidak NULL. F.S. Produk dimasukkan di AKHIR list child (insert last); mengembalikan alamat produk baru.
ElmProduk* insertLastProduk(ElmToko *toko, InfoProduk info);

// I.S. toko boleh NULL. F.S. Produk berkode tertentu dihapus dari child list toko.
bool hapusProdukDariToko(ElmToko *toko, string kode);

// I.S. L terdefinisi. F.S. Toko beserta seluruh produknya dihapus dari list.
bool hapusTokoDariList(ListToko &L, string idToko);

// I.S. L terdefinisi. F.S. Semua toko ditampilkan beserta produk-produknya.
void tampilkanTokoDanProduk(ListToko L);

// I.S. L terdefinisi. F.S. Semua produk ditampilkan beserta toko pemiliknya.
void tampilkanProdukDanToko(ListToko L);

// I.S. L terdefinisi. F.S. Mengembalikan true jika produk berada pada toko tersebut.
bool cekRelasi(ListToko L, string idToko, string kode);

// I.S. toko boleh NULL. F.S. Mengembalikan jumlah produk milik toko.
int hitungProdukToko(ElmToko *toko);

// I.S. L terdefinisi. F.S. Mengembalikan jumlah toko pemilik produk (pada MLL-00: 0 atau 1).
int hitungTokoPemilik(ListToko L, string kode);

// I.S. toko boleh NULL. F.S. Mengembalikan total (harga x stok) semua produk toko.
long long hitungNilaiStok(ElmToko *toko);

#endif
