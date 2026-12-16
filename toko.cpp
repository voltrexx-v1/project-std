#include "toko.h"

// I.S. info berisi data toko.
// F.S. Menghasilkan node toko baru dengan daftar produk kosong.
ElmToko* alokasiToko(InfoToko info) {
    ElmToko *p = new ElmToko;
    if (p != NULL) {
        p->info = info;
        p->firstProduk = NULL;
        p->next = NULL;
    }
    return p;
}

// I.S. p menunjuk node toko yang sudah tidak digunakan.
// F.S. Memori node toko dibebaskan dan p menjadi NULL.
void dealokasiToko(ElmToko *&p) {
    if (p != NULL) {
        delete p;
        p = NULL;
    }
}
