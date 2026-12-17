#include "bst.h"

void createBST(BST &root) {
    root = NULL;
}

void insertBST(BST &root, ElmProduk *produk, ElmToko *toko) {
    ElmBST *baru = new ElmBST;
    baru->key = produk->info.harga;
    baru->produk = produk;
    baru->toko = toko;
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

ElmBST* cariBST(BST root, long long harga) {
    ElmBST *p = root;
    while (p != NULL && p->key != harga) {
        if (harga < p->key) {
            p = p->left;
        } else {
            p = p->right;
        }
    }
    return p;
}

// Navigasi memakai key; bila key sama, node dicocokkan lewat alamat produk
// (karena harga yang sama selalu berada di kanan).
bool hapusBST(BST &root, ElmProduk *produk) {
    bool ditemukan = false;
    if (root != NULL) {
        if (produk->info.harga < root->key) {
            ditemukan = hapusBST(root->left, produk);
        } else if (root->produk != produk) {
            ditemukan = hapusBST(root->right, produk);
        } else {
            if (root->left == NULL && root->right == NULL) {      // kasus daun
                delete root;
                root = NULL;
            } else if (root->left == NULL) {                      // satu anak (kanan)
                ElmBST *hapus = root;
                root = root->right;
                delete hapus;
            } else if (root->right == NULL) {                     // satu anak (kiri)
                ElmBST *hapus = root;
                root = root->left;
                delete hapus;
            } else {                                              // dua anak: ganti dgn successor
                ElmBST *s = nodeMin(root->right);
                root->key = s->key;
                root->produk = s->produk;
                root->toko = s->toko;
                hapusBST(root->right, s->produk);
            }
            ditemukan = true;
        }
    }
    return ditemukan;
}

void tampilkanNode(ElmBST *p) {
    if (p != NULL) {
        cout << p->produk->info.kode << " | " << p->produk->info.nama << " | "
             << p->produk->info.kategori << " | Rp" << p->key << " | Stok "
             << p->produk->info.stok << " | Toko " << p->toko->info.nama
             << " (" << p->toko->info.id << ")\n";
    }
}

void inOrder(BST root) {
    if (root != NULL) {
        inOrder(root->left);
        tampilkanNode(root);
        inOrder(root->right);
    }
}

void preOrder(BST root) {
    if (root != NULL) {
        tampilkanNode(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(BST root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        tampilkanNode(root);
    }
}

ElmBST* nodeMin(BST root) {
    ElmBST *p = root;
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

ElmBST* nodeMax(BST root) {
    ElmBST *p = root;
    while (p != NULL && p->right != NULL) {
        p = p->right;
    }
    return p;
}

int tinggiBST(BST root) {
    int hasil = 0;
    if (root != NULL) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        hasil = 1 + (kiri > kanan ? kiri : kanan);
    }
    return hasil;
}

int jumlahNodeBST(BST root) {
    int n = 0;
    if (root != NULL) {
        n = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return n;
}

int tampilkanRentang(BST root, long long minH, long long maxH) {
    int n = 0;
    if (root != NULL) {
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
