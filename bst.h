#ifndef BST_H
#define BST_H

#include "MLL.h"

struct ElmBST {
    double key;
    adrProduk produk;
    adrToko toko;
    ElmBST *left;
    ElmBST *right;
};

typedef ElmBST* BST;

void createBST(BST &root);
void insertBST(BST &root, adrProduk produk, adrToko toko);
ElmBST* cariBST(BST root, double harga);
bool hapusBST(BST &root, adrProduk produk);

void cetakHarga(double nilai);
void tampilkanNode(ElmBST *p);

void inOrder(BST root);
void preOrder(BST root);
void postOrder(BST root);

ElmBST* nodeMin(BST root);
ElmBST* nodeMax(BST root);

int tinggiBST(BST root);
int jumlahNodeBST(BST root);

int tampilkanRentang(BST root, double minH, double maxH);
int tampilkanHargaSama(BST root, double harga);
void hapusSemuaBST(BST &root);

#endif
