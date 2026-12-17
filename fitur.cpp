#include "fitur.h"

bool tambahProdukMarketplace(ListToko L, BST &root, string idToko, InfoProduk info) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL && cariTokoPemilik(L, info.kode) == NULL) {
        ElmProduk *baru = insertLastProduk(toko, info);
        insertBST(root, baru, toko);
        berhasil = true;
    }
    return berhasil;
}

bool hapusProdukMarketplace(ListToko L, BST &root, string idToko, string kode) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    ElmProduk *produk = cariProduk(toko, kode);
    if (produk != NULL) {
        hapusBST(root, produk);
        berhasil = hapusProdukDariToko(toko, kode);
    }
    return berhasil;
}

bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            hapusBST(root, p);
            p = p->next;
        }
        berhasil = hapusTokoDariList(L, idToko);
    }
    return berhasil;
}

int hapusProdukStokNol(ListToko L, BST &root, string idToko) {
    int jumlah = 0;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            ElmProduk *berikut = p->next;
            if (p->info.stok == 0) {
                hapusProdukMarketplace(L, root, idToko, p->info.kode);
                jumlah = jumlah + 1;
            }
            p = berikut;
        }
    }
    return jumlah;
}

ElmToko* tokoNilaiStokTertinggi(ListToko L, long long &nilaiMax) {
    ElmToko *hasil = NULL;
    nilaiMax = 0;
    ElmToko *t = L;
    while (t != NULL) {
        long long nilai = hitungNilaiStok(t);
        if (hasil == NULL || nilai > nilaiMax) {
            hasil = t;
            nilaiMax = nilai;
        }
        t = t->next;
    }
    return hasil;
}
