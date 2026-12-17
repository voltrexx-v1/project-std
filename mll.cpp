#include "mll.h"

void createListToko(ListToko &L) {
    L = NULL;
}

ElmToko* cariToko(ListToko L, string idToko) {
    ElmToko *p = L;
    while (p != NULL && p->info.id != idToko) {
        p = p->next;
    }
    return p;
}

ElmProduk* cariProduk(ElmToko *toko, string kode) {
    ElmProduk *p = NULL;
    if (toko != NULL) {
        p = toko->firstProduk;
        while (p != NULL && p->info.kode != kode) {
            p = p->next;
        }
    }
    return p;
}

ElmToko* cariTokoPemilik(ListToko L, string kode) {
    ElmToko *t = L;
    while (t != NULL && cariProduk(t, kode) == NULL) {
        t = t->next;
    }
    return t;
}

bool insertFirstToko(ListToko &L, InfoToko info) {
    bool berhasil = false;
    if (cariToko(L, info.id) == NULL) {
        ElmToko *p = new ElmToko;
        p->info = info;
        p->firstProduk = NULL;
        p->next = L;
        L = p;
        berhasil = true;
    }
    return berhasil;
}

ElmProduk* insertLastProduk(ElmToko *toko, InfoProduk info) {
    ElmProduk *baru = new ElmProduk;
    baru->info = info;
    baru->next = NULL;
    if (toko->firstProduk == NULL) {
        toko->firstProduk = baru;
    } else {
        ElmProduk *q = toko->firstProduk;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = baru;
    }
    return baru;
}

bool hapusProdukDariToko(ElmToko *toko, string kode) {
    bool berhasil = false;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        ElmProduk *prev = NULL;
        while (p != NULL && p->info.kode != kode) {
            prev = p;
            p = p->next;
        }
        if (p != NULL) {
            if (prev == NULL) {
                toko->firstProduk = p->next;
            } else {
                prev->next = p->next;
            }
            delete p;
            berhasil = true;
        }
    }
    return berhasil;
}

bool hapusTokoDariList(ListToko &L, string idToko) {
    bool berhasil = false;
    ElmToko *p = L;
    ElmToko *prev = NULL;
    while (p != NULL && p->info.id != idToko) {
        prev = p;
        p = p->next;
    }
    if (p != NULL) {
        if (prev == NULL) {
            L = p->next;
        } else {
            prev->next = p->next;
        }
        while (p->firstProduk != NULL) {
            ElmProduk *hapus = p->firstProduk;
            p->firstProduk = hapus->next;
            delete hapus;
        }
        delete p;
        berhasil = true;
    }
    return berhasil;
}

void tampilkanTokoDanProduk(ListToko L) {
    ElmToko *t = L;
    if (t == NULL) {
        cout << "Belum ada toko.\n";
    }
    while (t != NULL) {
        cout << "\nToko " << t->info.id << " | " << t->info.nama << " | "
             << t->info.kota << " | Rating " << t->info.rating << endl;
        ElmProduk *p = t->firstProduk;
        if (p == NULL) {
            cout << "   (belum ada produk)\n";
        }
        while (p != NULL) {
            cout << "   " << p->info.kode << " | " << p->info.nama << " | " << p->info.kategori
                 << " | Rp" << p->info.harga << " | Stok " << p->info.stok << endl;
            p = p->next;
        }
        t = t->next;
    }
}

void tampilkanProdukDanToko(ListToko L) {
    bool ada = false;
    ElmToko *t = L;
    while (t != NULL) {
        ElmProduk *p = t->firstProduk;
        while (p != NULL) {
            ada = true;
            cout << p->info.kode << " | " << p->info.nama << " | Rp" << p->info.harga
                 << " -> Toko " << t->info.nama << " (" << t->info.id << ")\n";
            p = p->next;
        }
        t = t->next;
    }
    if (!ada) {
        cout << "Belum ada produk.\n";
    }
}

bool cekRelasi(ListToko L, string idToko, string kode) {
    return cariProduk(cariToko(L, idToko), kode) != NULL;
}

int hitungProdukToko(ElmToko *toko) {
    int n = 0;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            n = n + 1;
            p = p->next;
        }
    }
    return n;
}

int hitungTokoPemilik(ListToko L, string kode) {
    int n = 0;
    ElmToko *t = L;
    while (t != NULL) {
        if (cariProduk(t, kode) != NULL) {
            n = n + 1;
        }
        t = t->next;
    }
    return n;
}

long long hitungNilaiStok(ElmToko *toko) {
    long long total = 0;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            total = total + p->info.harga * p->info.stok;
            p = p->next;
        }
    }
    return total;
}
