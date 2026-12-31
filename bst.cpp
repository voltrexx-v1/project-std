#include "bst.h"

void createBST(BST &root) {
    root = nullptr;
}

void insertBST(BST &root, adrProduk produk, adrToko toko) {
    if (produk != nullptr && toko != nullptr) {
        if (root == nullptr) {
            root = new ElmBST;
            root->key = produk->info.harga;
            root->produk = produk;
            root->toko = toko;
            root->left = nullptr;
            root->right = nullptr;
        } else if (produk->info.harga < root->key) {
            insertBST(root->left, produk, toko);
        } else {
            insertBST(root->right, produk, toko);
        }
    }
}

ElmBST* cariBST(BST root, double harga) {
    ElmBST *hasil = nullptr;
    if (root != nullptr) {
        if (harga == root->key) {
            hasil = root;
        } else if (harga < root->key) {
            hasil = cariBST(root->left, harga);
        } else {
            hasil = cariBST(root->right, harga);
        }
    }
    return hasil;
}

bool hapusBST(BST &root, adrProduk produk) {
    bool ditemukan = false;
    if (root != nullptr && produk != nullptr) {
        if (produk->info.harga < root->key) {
            ditemukan = hapusBST(root->left, produk);
        } else if (root->produk != produk) {
            ditemukan = hapusBST(root->right, produk);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                ElmBST *hapus = root;
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                ElmBST *hapus = root;
                root = root->left;
                delete hapus;
            } else {
                ElmBST *successor = nodeMin(root->right);
                root->key = successor->key;
                root->produk = successor->produk;
                root->toko = successor->toko;
                hapusBST(root->right, successor->produk);
            }
            ditemukan = true;
        }
    }
    return ditemukan;
}

void cetakHarga(double nilai) {
    ios::fmtflags flagsLama = cout.flags();
    streamsize presisiLama = cout.precision();
    cout.setf(ios::fixed);
    if (nilai >= -9000000000000000000.0 && nilai <= 9000000000000000000.0
        && nilai == static_cast<long long>(nilai)) {
        cout.precision(0);
    } else {
        cout.precision(2);
    }
    cout << nilai;
    cout.flags(flagsLama);
    cout.precision(presisiLama);
}

void tampilkanNode(ElmBST *p) {
    if (p != nullptr && p->produk != nullptr && p->toko != nullptr) {
        cout << "Kode: " << p->produk->info.kode
             << " | Nama: " << p->produk->info.nama
             << " | Kategori: " << p->produk->info.kategori
             << " | Harga: Rp";
        cetakHarga(p->key);
        cout << " | Stok: " << p->produk->info.stok
             << " | Toko: " << p->toko->info.nama
             << " (" << p->toko->info.id << ")\n";
    }
}

void inOrder(BST root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilkanNode(root);
        inOrder(root->right);
    }
}

void preOrder(BST root) {
    if (root != nullptr) {
        tampilkanNode(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(BST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilkanNode(root);
    }
}

ElmBST* nodeMin(BST root) {
    ElmBST *hasil = root;
    if (root != nullptr && root->left != nullptr) {
        hasil = nodeMin(root->left);
    }
    return hasil;
}

ElmBST* nodeMax(BST root) {
    ElmBST *hasil = root;
    if (root != nullptr && root->right != nullptr) {
        hasil = nodeMax(root->right);
    }
    return hasil;
}

int tinggiBST(BST root) {
    int hasil = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            hasil = 1 + kiri;
        } else {
            hasil = 1 + kanan;
        }
    }
    return hasil;
}

int jumlahNodeBST(BST root) {
    int n = 0;
    if (root != nullptr) {
        n = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return n;
}

int tampilkanRentang(BST root, double minH, double maxH) {
    int n = 0;
    if (root != nullptr) {
        if (root->key > minH) {
            n = n + tampilkanRentang(root->left, minH, maxH);
        }
        if (root->key >= minH && root->key <= maxH) {
            tampilkanNode(root);
            n = n + 1;
        }
        if (root->key <= maxH) {
            n = n + tampilkanRentang(root->right, minH, maxH);
        }
    }
    return n;
}

int tampilkanHargaSama(BST root, double harga) {
    int jumlah = 0;
    ElmBST *p = cariBST(root, harga);
    while (p != nullptr) {
        tampilkanNode(p);
        jumlah = jumlah + 1;
        p = cariBST(p->right, harga);
    }
    return jumlah;
}

void hapusSemuaBST(BST &root) {
    if (root != nullptr) {
        hapusSemuaBST(root->left);
        hapusSemuaBST(root->right);
        delete root;
        root = nullptr;
    }
}
