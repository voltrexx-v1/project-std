#include "fitur.h"

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Produk dihapus dari BST dan MLL jika toko serta kode produk ditemukan.
bool hapusProdukMarketplace(ListToko &L, BST &root, string idToko, string kodeProduk) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    ElmProduk *produk = cariProdukDiToko(toko, kodeProduk);
    if (produk != NULL) {
        bool indeksTerhapus = hapusBSTProduk(root, produk);
        if (indeksTerhapus) {
            berhasil = hapusProdukDariToko(toko, kodeProduk);
        }
    }
    return berhasil;
}

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Semua indeks produk toko dihapus dari BST, lalu toko dan seluruh produknya dihapus dari MLL.
bool hapusTokoMarketplace(ListToko &L, BST &root, string idToko) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            ElmProduk *berikut = p->next;
            hapusBSTProduk(root, p);
            p = berikut;
        }
        berhasil = hapusTokoDariList(L, idToko);
    }
    return berhasil;
}

// I.S. L dan root menyimpan data marketplace yang saling terhubung.
// F.S. Semua produk stok 0 pada toko terpilih dihapus dari MLL dan BST; mengembalikan jumlah yang dihapus.
int hapusProdukStokNolMarketplace(ListToko L, BST &root, string idToko) {
    int jumlahHapus = 0;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        ElmProduk *prev = NULL;
        while (p != NULL) {
            ElmProduk *berikut = p->next;
            if (p->info.stok == 0) {
                hapusBSTProduk(root, p);
                if (prev == NULL) {
                    toko->firstProduk = berikut;
                } else {
                    prev->next = berikut;
                }
                dealokasiProduk(p);
                jumlahHapus = jumlahHapus + 1;
                p = berikut;
            } else {
                prev = p;
                p = p->next;
            }
        }
    }
    return jumlahHapus;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan toko dengan nilai stok tertinggi dan mengisi nilaiTerbesar.
ElmToko* tokoNilaiStokTerbesar(ListToko L, long long &nilaiTerbesar) {
    ElmToko *p = L;
    ElmToko *hasil = NULL;
    nilaiTerbesar = 0;
    while (p != NULL) {
        long long nilai = hitungNilaiStokToko(p);
        if (hasil == NULL || nilai > nilaiTerbesar) {
            hasil = p;
            nilaiTerbesar = nilai;
        }
        p = p->next;
    }
    return hasil;
}


// Fungsi bantu untuk menampilkan hasil pencarian harga sekaligus nama toko.
// I.S. root adalah subtree BST dan L adalah list toko marketplace.
// F.S. Produk yang harganya masuk rentang ditampilkan bersama pemiliknya.
void tampilkanRentangBantu(BST root, ListToko L, long long minHarga, long long maksHarga) {
    if (root != NULL) {
        if (root->key > minHarga) {
            tampilkanRentangBantu(root->left, L, minHarga, maksHarga);
        }
        if (root->key >= minHarga && root->key <= maksHarga) {
            ElmToko *toko = cariTokoPemilikProduk(L, root->produk->info.kode);
            cout << root->produk->info.kode << " | " << root->produk->info.nama
                 << " | " << root->produk->info.kategori << " | Rp" << root->key
                 << " | Stok: " << root->produk->info.stok;
            if (toko != NULL) {
                cout << " | Toko: " << toko->info.nama << " (" << toko->info.id << ")";
            }
            cout << endl;
        }
        if (root->key <= maksHarga) {
            tampilkanRentangBantu(root->right, L, minHarga, maksHarga);
        }
    }
}

// I.S. root adalah BST dan L adalah list toko yang sinkron dengan BST.
// F.S. Menampilkan produk pada rentang harga beserta toko pemiliknya.
void tampilkanRentangHargaMarketplace(BST root, ListToko L, long long minHarga, long long maksHarga) {
    if (minHarga <= maksHarga) {
        tampilkanRentangBantu(root, L, minHarga, maksHarga);
    }
}

// I.S. root adalah BST.
// F.S. Mengembalikan jumlah produk yang harganya berada dalam rentang tersebut.
int hitungProdukRentangBST(BST root, long long minHarga, long long maksHarga) {
    int jumlah = 0;
    if (root != NULL && minHarga <= maksHarga) {
        if (root->key > minHarga) {
            jumlah = jumlah + hitungProdukRentangBST(root->left, minHarga, maksHarga);
        }
        if (root->key >= minHarga && root->key <= maksHarga) {
            jumlah = jumlah + 1;
        }
        if (root->key <= maksHarga) {
            jumlah = jumlah + hitungProdukRentangBST(root->right, minHarga, maksHarga);
        }
    }
    return jumlah;
}
