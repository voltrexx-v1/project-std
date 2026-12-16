#include "mll.h"

// I.S. L boleh berisi list toko atau NULL.
// F.S. L menjadi list toko kosong.
void createListToko(ListToko &L) {
    L = NULL;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika list kosong.
bool listTokoKosong(ListToko L) {
    return L == NULL;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan alamat toko dengan ID yang dicari atau NULL.
ElmToko* cariToko(ListToko L, string idToko) {
    ElmToko *p = L;
    while (p != NULL && p->info.id != idToko) {
        p = p->next;
    }
    return p;
}

// I.S. toko boleh NULL atau menunjuk node toko.
// F.S. Mengembalikan alamat produk dengan kode yang dicari pada toko tersebut atau NULL.
ElmProduk* cariProdukDiToko(ElmToko *toko, string kodeProduk) {
    ElmProduk *p = NULL;
    if (toko != NULL) {
        p = toko->firstProduk;
        while (p != NULL && p->info.kode != kodeProduk) {
            p = p->next;
        }
    }
    return p;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan alamat toko pemilik produk dengan kode tersebut atau NULL.
ElmToko* cariTokoPemilikProduk(ListToko L, string kodeProduk) {
    ElmToko *toko = L;
    ElmToko *hasil = NULL;
    while (toko != NULL && hasil == NULL) {
        if (cariProdukDiToko(toko, kodeProduk) != NULL) {
            hasil = toko;
        } else {
            toko = toko->next;
        }
    }
    return hasil;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika kode produk sudah dipakai di marketplace.
bool kodeProdukSudahAda(ListToko L, string kodeProduk) {
    return cariTokoPemilikProduk(L, kodeProduk) != NULL;
}

// I.S. L adalah list toko dan info berisi data toko baru.
// F.S. Toko ditambahkan di awal list jika ID belum digunakan.
bool tambahToko(ListToko &L, InfoToko info) {
    bool berhasil = false;
    if (cariToko(L, info.id) == NULL) {
        ElmToko *p = alokasiToko(info);
        if (p != NULL) {
            p->next = L;
            L = p;
            berhasil = true;
        }
    }
    return berhasil;
}

// I.S. toko menunjuk node toko dan info berisi data produk baru.
// F.S. Produk ditambahkan di akhir list child jika kode produk belum ada pada toko.
bool tambahProdukLast(ElmToko *toko, InfoProduk info) {
    bool berhasil = false;
    if (toko != NULL && cariProdukDiToko(toko, info.kode) == NULL) {
        ElmProduk *p = alokasiProduk(info);
        if (p != NULL) {
            if (toko->firstProduk == NULL) {
                toko->firstProduk = p;
            } else {
                ElmProduk *q = toko->firstProduk;
                while (q->next != NULL) {
                    q = q->next;
                }
                q->next = p;
            }
            berhasil = true;
        }
    }
    return berhasil;
}

// I.S. L adalah list toko dan info berisi data produk baru.
// F.S. Produk ditambahkan ke toko yang dipilih jika ID toko dan kode produk valid.
bool tambahProdukKeToko(ListToko L, string idToko, InfoProduk info) {
    bool berhasil = false;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL && !kodeProdukSudahAda(L, info.kode)) {
        berhasil = tambahProdukLast(toko, info);
    }
    return berhasil;
}

// I.S. toko menunjuk node toko atau NULL.
// F.S. Produk dengan kode tertentu dihapus dari child list toko.
bool hapusProdukDariToko(ElmToko *toko, string kodeProduk) {
    bool berhasil = false;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        ElmProduk *prev = NULL;
        while (p != NULL && p->info.kode != kodeProduk) {
            prev = p;
            p = p->next;
        }
        if (p != NULL) {
            if (prev == NULL) {
                toko->firstProduk = p->next;
            } else {
                prev->next = p->next;
            }
            dealokasiProduk(p);
            berhasil = true;
        }
    }
    return berhasil;
}

// I.S. L adalah list toko.
// F.S. Toko dengan ID tertentu dihapus beserta seluruh produk di dalamnya.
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
        ElmProduk *q = p->firstProduk;
        while (q != NULL) {
            ElmProduk *hapus = q;
            q = q->next;
            dealokasiProduk(hapus);
        }
        p->firstProduk = NULL;
        dealokasiToko(p);
        berhasil = true;
    }
    return berhasil;
}

// I.S. L adalah list toko.
// F.S. Menampilkan seluruh toko dan seluruh produk pada masing-masing toko.
void tampilkanTokoDanProduk(ListToko L) {
    ElmToko *toko = L;
    if (toko == NULL) {
        cout << "Belum ada data toko.\n";
    }
    while (toko != NULL) {
        cout << "\n========================================\n";
        cout << "ID Toko : " << toko->info.id << endl;
        cout << "Nama    : " << toko->info.nama << endl;
        cout << "Kota    : " << toko->info.kota << endl;
        cout << "Rating  : " << toko->info.rating << endl;
        cout << "Produk  :\n";
        ElmProduk *produk = toko->firstProduk;
        if (produk == NULL) {
            cout << "  Belum ada produk.\n";
        }
        while (produk != NULL) {
            cout << "  " << produk->info.kode << " | " << produk->info.nama
                 << " | " << produk->info.kategori << " | Rp" << produk->info.harga
                 << " | Stok: " << produk->info.stok << endl;
            produk = produk->next;
        }
        toko = toko->next;
    }
}

// I.S. L adalah list toko.
// F.S. Menampilkan setiap produk beserta toko pemiliknya.
void tampilkanProdukDanPemilik(ListToko L) {
    ElmToko *toko = L;
    bool adaProduk = false;
    while (toko != NULL) {
        ElmProduk *produk = toko->firstProduk;
        while (produk != NULL) {
            adaProduk = true;
            cout << "Produk: " << produk->info.kode << " - " << produk->info.nama
                 << " | Toko: " << toko->info.nama << " (" << toko->info.id << ")\n";
            produk = produk->next;
        }
        toko = toko->next;
    }
    if (!adaProduk) {
        cout << "Belum ada produk di marketplace.\n";
    }
}

// I.S. L adalah list toko.
// F.S. Mengembalikan true jika produk tersebut berada pada toko yang disebutkan.
bool cekRelasiTokoProduk(ListToko L, string idToko, string kodeProduk) {
    bool berelasi = false;
    ElmToko *toko = cariToko(L, idToko);
    if (toko != NULL) {
        berelasi = cariProdukDiToko(toko, kodeProduk) != NULL;
    }
    return berelasi;
}

// I.S. toko menunjuk node toko atau NULL.
// F.S. Mengembalikan jumlah produk pada toko tersebut.
int hitungProdukDalamToko(ElmToko *toko) {
    int jumlah = 0;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            jumlah = jumlah + 1;
            p = p->next;
        }
    }
    return jumlah;
}

// I.S. L adalah list toko.
// F.S. Mengembalikan jumlah toko yang memiliki produk dengan kode tersebut (MLL-00 maksimal satu).
int hitungTokoPemilikProduk(ListToko L, string kodeProduk) {
    int jumlah = 0;
    ElmToko *p = L;
    while (p != NULL) {
        if (cariProdukDiToko(p, kodeProduk) != NULL) {
            jumlah = jumlah + 1;
        }
        p = p->next;
    }
    return jumlah;
}

// I.S. toko menunjuk node toko atau NULL.
// F.S. Mengembalikan total nilai stok toko (jumlah harga dikali stok setiap produk).
long long hitungNilaiStokToko(ElmToko *toko) {
    long long total = 0;
    if (toko != NULL) {
        ElmProduk *p = toko->firstProduk;
        while (p != NULL) {
            total = total + (p->info.harga * p->info.stok);
            p = p->next;
        }
    }
    return total;
}
