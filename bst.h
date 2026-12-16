#ifndef BST_H
#define BST_H

#include "produk.h"

struct ElmBST {
    long long key;
    ElmProduk *produk;
    ElmBST *left;
    ElmBST *right;
};

typedef ElmBST* BST;

// I.S. root boleh berisi pohon BST atau NULL.
// F.S. root menjadi pohon BST kosong.
void createBST(BST &root);

// I.S. root adalah pohon BST dan produk menunjuk data produk yang valid.
// F.S. Node indeks produk dimasukkan berdasarkan harga; harga sama ditempatkan ke subtree kanan.
void insertBST(BST &root, ElmProduk *produk);

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node pertama yang memiliki key harga yang dicari atau NULL.
ElmBST* cariBSTHarga(BST root, long long harga);

// I.S. root adalah pohon BST dan produk menunjuk node produk yang akan dihapus.
// F.S. Node indeks yang menunjuk produk tersebut dihapus dari BST.
bool hapusBSTProduk(BST &root, ElmProduk *produk);

// I.S. root adalah pohon BST.
// F.S. Satu node dengan key harga tersebut dihapus jika ditemukan.
bool hapusBSTHarga(BST &root, long long harga);

// I.S. root adalah pohon BST.
// F.S. Semua produk dengan harga dalam rentang min sampai maks ditampilkan.
void tampilkanRentangHargaBST(BST root, long long minHarga, long long maksHarga);

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal in-order ditampilkan dari harga kecil ke besar.
void tampilkanInOrder(BST root);

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal pre-order ditampilkan.
void tampilkanPreOrder(BST root);

// I.S. root adalah pohon BST.
// F.S. Produk pada traversal post-order ditampilkan.
void tampilkanPostOrder(BST root);

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node dengan key terkecil atau NULL.
ElmBST* nodeHargaMinimum(BST root);

// I.S. root adalah pohon BST.
// F.S. Mengembalikan node dengan key terbesar atau NULL.
ElmBST* nodeHargaMaksimum(BST root);

// I.S. root adalah pohon BST.
// F.S. Mengembalikan tinggi pohon dalam satuan level; pohon kosong memiliki tinggi 0.
int tinggiBST(BST root);

// I.S. root adalah pohon BST.
// F.S. Mengembalikan jumlah seluruh node BST.
int jumlahNodeBST(BST root);

// I.S. root adalah pohon BST.
// F.S. Seluruh node BST dihapus dan root menjadi NULL.
void hapusSemuaBST(BST &root);

#endif
