#ifndef BST_H
#define BST_H

#include "mll.h"

// Node BST tidak menyalin data: hanya menunjuk produk dan toko pemiliknya di MLL.
// Key = harga produk. Aturan: subtree kiri < key <= subtree kanan (harga sama masuk ke kanan).
struct ElmBST {
    long long key;
    ElmProduk *produk;
    ElmToko *toko;
    ElmBST *left, *right;
};
typedef ElmBST* BST;

// I.S. sembarang. F.S. root menjadi pohon kosong.
void createBST(BST &root);

// I.S. root terdefinisi. F.S. Node baru (key = harga produk) dimasukkan ke BST.
void insertBST(BST &root, ElmProduk *produk, ElmToko *toko);

// I.S. root terdefinisi. F.S. Mengembalikan node pertama dengan key = harga, atau NULL.
ElmBST* cariBST(BST root, long long harga);

// I.S. root terdefinisi. F.S. Node yang menunjuk produk tersebut dihapus (kasus daun, satu anak, dua anak).
bool hapusBST(BST &root, ElmProduk *produk);

// I.S. p tidak NULL. F.S. Satu baris data produk beserta tokonya ditampilkan.
void tampilkanNode(ElmBST *p);

// I.S. root terdefinisi. F.S. Isi BST ditampilkan secara in-order / pre-order / post-order.
void inOrder(BST root);
void preOrder(BST root);
void postOrder(BST root);

// I.S. root terdefinisi. F.S. Mengembalikan node harga terkecil / terbesar, atau NULL jika kosong.
ElmBST* nodeMin(BST root);
ElmBST* nodeMax(BST root);

// I.S. root terdefinisi. F.S. Mengembalikan tinggi pohon (kosong = 0, satu node = 1).
int tinggiBST(BST root);

// I.S. root terdefinisi. F.S. Mengembalikan jumlah node.
int jumlahNodeBST(BST root);

// I.S. root terdefinisi. F.S. Produk berharga minH..maxH ditampilkan (terurut naik, dengan pruning);
//       mengembalikan jumlah produk yang ditampilkan.
int tampilkanRentang(BST root, long long minH, long long maxH);

#endif
