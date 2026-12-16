#include "produk.h"

// I.S. info berisi data produk.
// F.S. Menghasilkan node produk baru atau NULL jika alokasi gagal.
ElmProduk* alokasiProduk(InfoProduk info) {
    ElmProduk *p = new ElmProduk;
    if (p != NULL) {
        p->info = info;
        p->next = NULL;
    }
    return p;
}

// I.S. p menunjuk node produk yang sudah tidak digunakan.
// F.S. Memori node produk dibebaskan dan p menjadi NULL.
void dealokasiProduk(ElmProduk *&p) {
    if (p != NULL) {
        delete p;
        p = NULL;
    }
}

// I.S. p boleh NULL atau menunjuk node produk yang valid.
// F.S. Informasi produk ditampilkan jika p tidak NULL.
void tampilkanInfoProduk(ElmProduk *p) {
    if (p != NULL) {
        cout << "Kode     : " << p->info.kode << endl;
        cout << "Nama     : " << p->info.nama << endl;
        cout << "Kategori : " << p->info.kategori << endl;
        cout << "Harga    : Rp" << p->info.harga << endl;
        cout << "Stok     : " << p->info.stok << endl;
    }
}
