#include "bst.h"

// I.S. root boleh berisi pohon BST atau NULL.
// F.S. root menjadi pohon BST kosong.
void createBST(BST &root) {
    root = NULL;
}

// I.S. root adalah pohon BST dan produk menunjuk data produk yang valid.
// F.S. Node indeks produk dimasukkan berdasarkan harga; harga sama ditempatkan ke subtree kanan.
void insertBST(BST &root, ElmProduk *produk) {
    if (produk != NULL) {
        ElmBST *baru = new ElmBST;
        baru->key = produk->info.harga;
        baru->produk = produk;
        baru->left = NULL;
        baru->right = NULL;

        ElmBST *p = root;
        ElmBST *prev = NULL;
        while (p != NULL) {
            prev = p;
            if (baru->key < p->key) {
                p = p->left;
            } else {
                p = p->right;
            }
        }
        if (prev == NULL) {
            root = baru;
        } else if (baru->key < prev->key) {
            prev->left = baru;
        } else {
            prev->right = baru;
        }
    }
}

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node pertama yang memiliki key harga yang dicari atau NULL.
ElmBST* cariBSTHarga(BST root, long long harga) {
    ElmBST *p = root;
    ElmBST *hasil = NULL;
    while (p != NULL && hasil == NULL) {
        if (harga < p->key) {
            p = p->left;
        } else if (harga > p->key) {
            p = p->right;
        } else {
            hasil = p;
        }
    }
    return hasil;
}

// Fungsi bantu: menghapus node BST yang menunjuk produk tertentu.
// I.S. root adalah subtree BST.
// F.S. Node yang menunjuk produk dihapus jika ditemukan.
bool hapusNodeProduk(BST &root, ElmProduk *produk) {
    bool ditemukan = false;
    if (root != NULL) {
        if (root->produk == produk) {
            ElmBST *hapus = root;
            if (root->left == NULL) {
                root = root->right;
                delete hapus;
            } else if (root->right == NULL) {
                root = root->left;
                delete hapus;
            } else {
                ElmBST *p = root->right;
                while (p->left != NULL) {
                    p = p->left;
                }
                ElmProduk *produkPengganti = p->produk;
                root->produk = produkPengganti;
                root->key = produkPengganti->info.harga;
                hapusNodeProduk(root->right, produkPengganti);
            }
            ditemukan = true;
        } else {
            ditemukan = hapusNodeProduk(root->left, produk);
            if (!ditemukan) {
                ditemukan = hapusNodeProduk(root->right, produk);
            }
        }
    }
    return ditemukan;
}

// I.S. root adalah pohon BST dan produk menunjuk node produk yang akan dihapus.
// F.S. Node indeks yang menunjuk produk tersebut dihapus dari BST.
bool hapusBSTProduk(BST &root, ElmProduk *produk) {
    return hapusNodeProduk(root, produk);
}

// I.S. root adalah pohon BST.
// F.S. Satu node dengan key harga tersebut dihapus jika ditemukan.
bool hapusBSTHarga(BST &root, long long harga) {
    bool berhasil = false;
    ElmBST *p = cariBSTHarga(root, harga);
    if (p != NULL) {
        ElmProduk *produk = p->produk;
        berhasil = hapusBSTProduk(root, produk);
    }
    return berhasil;
}

// I.S. root adalah pohon BST.
// F.S. Semua produk dengan harga dalam rentang min sampai maks ditampilkan.
void tampilkanRentangHargaBST(BST root, long long minHarga, long long maksHarga) {
    if (root != NULL && minHarga <= maksHarga) {
        if (root->key > minHarga) {
            tampilkanRentangHargaBST(root->left, minHarga, maksHarga);
        }
        if (root->key >= minHarga && root->key <= maksHarga) {
            cout << root->produk->info.kode << " | " << root->produk->info.nama
                 << " | " << root->produk->info.kategori << " | Rp" << root->key
                 << " | Stok: " << root->produk->info.stok << endl;
        }
        if (root->key <= maksHarga) {
            tampilkanRentangHargaBST(root->right, minHarga, maksHarga);
        }
    }
}

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal in-order ditampilkan dari harga kecil ke besar.
void tampilkanInOrder(BST root) {
    if (root != NULL) {
        tampilkanInOrder(root->left);
        cout << root->produk->info.kode << " | " << root->produk->info.nama
             << " | Rp" << root->key << endl;
        tampilkanInOrder(root->right);
    }
}

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal pre-order ditampilkan.
void tampilkanPreOrder(BST root) {
    if (root != NULL) {
        cout << root->produk->info.kode << " | " << root->produk->info.nama
             << " | Rp" << root->key << endl;
        tampilkanPreOrder(root->left);
        tampilkanPreOrder(root->right);
    }
}

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal post-order ditampilkan.
void tampilkanPostOrder(BST root) {
    if (root != NULL) {
        tampilkanPostOrder(root->left);
        tampilkanPostOrder(root->right);
        cout << root->produk->info.kode << " | " << root->produk->info.nama
             << " | Rp" << root->key << endl;
    }
}

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node dengan key terkecil atau NULL.
ElmBST* nodeHargaMinimum(BST root) {
    ElmBST *p = root;
    if (p != NULL) {
        while (p->left != NULL) {
            p = p->left;
        }
    }
    return p;
}

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node dengan key terbesar atau NULL.
ElmBST* nodeHargaMaksimum(BST root) {
    ElmBST *p = root;
    if (p != NULL) {
        while (p->right != NULL) {
            p = p->right;
        }
    }
    return p;
}

// I.S. root adalah pohon BST.
// F.S. Mengembalikan tinggi pohon dalam satuan level; pohon kosong memiliki tinggi 0.
int tinggiBST(BST root) {
    int kiri = 0;
    int kanan = 0;
    int hasil = 0;
    if (root != NULL) {
        kiri = tinggiBST(root->left);
        kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            hasil = kiri + 1;
        } else {
            hasil = kanan + 1;
        }
    }
    return hasil;
}

// I.S. root adalah pohon BST.
// F.S. Mengembalikan jumlah seluruh node BST.
int jumlahNodeBST(BST root) {
    int jumlah = 0;
    if (root != NULL) {
        jumlah = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return jumlah;
}

// I.S. root adalah pohon BST.
// F.S. Seluruh node BST dihapus dan root menjadi NULL.
void hapusSemuaBST(BST &root) {
    if (root != NULL) {
        hapusSemuaBST(root->left);
        hapusSemuaBST(root->right);
        delete root;
        root = NULL;
    }
}
