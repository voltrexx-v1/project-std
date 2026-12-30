
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

#define first(L) (L).first
#define last(L) (L).last

typedef struct elmProduk *adrProduk;
typedef struct elmToko *adrToko;
typedef struct elmPembeli *adrPembeli;
typedef struct elmKeranjang *adrKeranjang;

struct Produk {
    string kode;
    string nama;
    string kategori;
    double harga;
    int stok;
};

struct Toko {
    string id;
    string nama;
    string kota;
    double rating;
};

struct Pembeli {
    string id;
    string nama;
};

struct Keranjang {
    string idPembeli;
    string kodeProduk;
    string namaProduk;
    double harga;
    int jumlah;
};

struct elmProduk {
    Produk info;
    adrProduk next;
    adrProduk prev;
};

struct elmToko {
    Toko info;
    adrToko next;
    adrToko prev;
    adrProduk firstProduk;
};

struct elmPembeli {
    Pembeli info;
    adrPembeli next;
};

struct elmKeranjang {
    Keranjang info;
    adrKeranjang next;
};

struct ListToko {
    adrToko first;
    adrToko last;
};

struct ListPembeli {
    adrPembeli first;
};

struct ListKeranjang {
    adrKeranjang first;
};

void createList(ListToko &L);
void createPembeli(ListPembeli &L);
void createKeranjang(ListKeranjang &L);

bool isEmpty(ListToko L);

adrToko createToko(Toko x);
adrProduk createProduk(Produk x);
adrPembeli createElmPembeli(Pembeli x);
adrKeranjang createElmKeranjang(Keranjang x);

void insertToko(ListToko &L, adrToko P);
void insertProduk(adrToko T, adrProduk P);

adrToko searchToko(ListToko L, string id);
adrProduk searchProduk(ListToko L, string kode);

bool searchRelasi(adrToko T, string kode);

void deleteToko(ListToko &L, string id);
void deleteProduk(adrToko T, string kode);

void displayToko(ListToko L);
void displayProduk(ListToko L);
void displayProdukToko(ListToko L);

int countProduk(adrToko T);
int countToko(ListToko L);
int countSemuaProduk(ListToko L);

void hapusStokKosong(ListToko &L, string id);
void displayKategori(ListToko L, string kategori);
void statistik(ListToko L);

void tambahPembeli(ListPembeli &L, Pembeli x);
adrPembeli searchPembeli(ListPembeli L, string id);
void displayPembeli(ListPembeli L);

void tambahKeranjang(
    ListKeranjang &L,
    ListPembeli LP,
    ListToko LT,
    string idPembeli,
    string kodeProduk,
    int jumlah
);

void displayKeranjang(ListKeranjang L, string idPembeli);

#endif