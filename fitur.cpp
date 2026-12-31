#include "fitur.h"

adrProduk searchProdukDiToko(adrToko T, string kode) {
    adrProduk p = nullptr;
    if (T != nullptr) {
        p = T->firstProduk;
        while (p != nullptr && p->info.kode != kode) {
            p = p->next;
        }
    }
    return p;
}

double hitungNilaiStok(adrToko T) {
    double total = 0;
    if (T != nullptr) {
        adrProduk p = T->firstProduk;
        while (p != nullptr) {
            total = total + (p->info.harga * p->info.stok);
            p = p->next;
        }
    }
    return total;
}

bool tambahProdukMarketplace(ListToko &L, BST &root, string idToko, Produk info) {
    bool berhasil = false;
    adrToko toko = searchToko(L, idToko);
    if (toko != nullptr && searchProduk(L, info.kode) == nullptr) {
        adrProduk baru = createProduk(info);
        insertProduk(toko, baru);
        insertBST(root, baru, toko);
        berhasil = true;
    }
    return berhasil;
}

bool hapusProdukMarketplace(ListToko &L, BST &root, string idToko, string kode) {
    bool berhasil = false;
    adrToko toko = searchToko(L, idToko);
    adrProduk produk = searchProdukDiToko(toko, kode);
    if (produk != nullptr) {
        hapusBST(root, produk);
        deleteProduk(toko, kode);
        berhasil = true;
    }
    return berhasil;
}

bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko) {
    bool berhasil = false;
    adrToko toko = searchToko(L, idToko);
    if (toko != nullptr) {
        adrProduk p = toko->firstProduk;
        while (p != nullptr) {
            hapusBST(root, p);
            p = p->next;
        }
        deleteToko(L, idToko);
        berhasil = true;
    }
    return berhasil;
}

int hapusProdukStokNol(ListToko &L, BST &root, string idToko) {
    int jumlah = 0;
    adrToko toko = searchToko(L, idToko);
    if (toko != nullptr) {
        adrProduk p = toko->firstProduk;
        while (p != nullptr) {
            adrProduk berikut = p->next;
            if (p->info.stok == 0) {
                hapusBST(root, p);
                deleteProduk(toko, p->info.kode);
                jumlah = jumlah + 1;
            }
            p = berikut;
        }
    }
    return jumlah;
}

adrToko tokoNilaiStokTertinggi(ListToko L, double &nilaiMax) {
    adrToko hasil = nullptr;
    nilaiMax = 0;
    adrToko t = first(L);
    while (t != nullptr) {
        double nilai = hitungNilaiStok(t);
        if (hasil == nullptr || nilai > nilaiMax) {
            hasil = t;
            nilaiMax = nilai;
        }
        t = t->next;
    }
    return hasil;
}

void tampilkanTokoNilaiStokTertinggi(ListToko L) {
    double nilaiMax = 0;
    adrToko pemenang = tokoNilaiStokTertinggi(L, nilaiMax);
    if (pemenang == nullptr) {
        cout << "\nBelum ada toko di marketplace." << endl;
    } else {
        cout << "\n===== TOKO DENGAN TOTAL NILAI STOK TERTINGGI =====";
        adrToko t = first(L);
        while (t != nullptr) {
            double nilai = hitungNilaiStok(t);
            if (nilai == nilaiMax) {
                cout << "\nID Toko          : " << t->info.id;
                cout << "\nNama Toko        : " << t->info.nama;
                cout << "\nKota             : " << t->info.kota;
                cout << "\nRating           : " << t->info.rating;
                cout << "\nJumlah Produk    : " << countProduk(t);
                cout << "\nTotal Nilai Stok : Rp";
                cetakHarga(nilai);
                cout << "\n--------------------------------------------------";
            }
            t = t->next;
        }
        cout << endl;
    }
}
