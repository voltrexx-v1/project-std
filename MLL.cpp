
#include "MLL.h"

void createList(ListToko &L) {
    first(L) = nullptr;
    last(L) = nullptr;
}

void createPembeli(ListPembeli &L) {
    L.first = nullptr;
}

void createKeranjang(ListKeranjang &L) {
    L.first = nullptr;
}

bool isEmpty(ListToko L) {
    return first(L) == nullptr;
}

adrToko createToko(Toko x) {
    adrToko P = new elmToko;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstProduk = nullptr;
    return P;
}

adrProduk createProduk(Produk x) {
    adrProduk P = new elmProduk;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

adrPembeli createElmPembeli(Pembeli x) {
    adrPembeli P = new elmPembeli;
    P->info = x;
    P->next = nullptr;
    return P;
}

adrKeranjang createElmKeranjang(Keranjang x) {
    adrKeranjang P = new elmKeranjang;
    P->info = x;
    P->next = nullptr;
    return P;
}

void insertToko(ListToko &L, adrToko P) {
    if (isEmpty(L)) {
        first(L) = P;
        last(L) = P;
    } else {
        P->prev = last(L);
        last(L)->next = P;
        last(L) = P;
    }
}

void insertProduk(adrToko T, adrProduk P) {
    if (T != nullptr) {
        if (T->firstProduk == nullptr) {
            T->firstProduk = P;
        } else {
            P->next = T->firstProduk;
            T->firstProduk->prev = P;
            T->firstProduk = P;
        }
    }
}

adrToko searchToko(ListToko L, string id) {
    adrToko P = first(L);

    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }

    return P;
}

adrProduk searchProduk(ListToko L, string kode) {
    adrToko T = first(L);
    adrProduk P = nullptr;

    while (T != nullptr && P == nullptr) {
        adrProduk Q = T->firstProduk;

        while (Q != nullptr && Q->info.kode != kode) {
            Q = Q->next;
        }

        if (Q != nullptr) {
            P = Q;
        }

        T = T->next;
    }

    return P;
}

bool searchRelasi(adrToko T, string kode) {
    adrProduk P = nullptr;

    if (T != nullptr) {
        P = T->firstProduk;

        while (P != nullptr && P->info.kode != kode) {
            P = P->next;
        }
    }

    return P != nullptr;
}

void deleteProduk(adrToko T, string kode) {
    if (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr && P->info.kode != kode) {
            P = P->next;
        }

        if (P != nullptr) {
            if (P->prev == nullptr) {
                T->firstProduk = P->next;

                if (P->next != nullptr) {
                    P->next->prev = nullptr;
                }
            } else {
                P->prev->next = P->next;

                if (P->next != nullptr) {
                    P->next->prev = P->prev;
                }
            }

            delete P;
        }
    }
}

void deleteToko(ListToko &L, string id) {
    adrToko P = searchToko(L, id);

    if (P != nullptr) {
        adrProduk Q = P->firstProduk;

        while (Q != nullptr) {
            adrProduk R = Q;
            Q = Q->next;
            delete R;
        }

        if (P->prev == nullptr) {
            first(L) = P->next;

            if (P->next != nullptr) {
                P->next->prev = nullptr;
            } else {
                last(L) = nullptr;
            }
        } else {
            P->prev->next = P->next;

            if (P->next != nullptr) {
                P->next->prev = P->prev;
            } else {
                last(L) = P->prev;
            }
        }

        delete P;
    }
}

void displayToko(ListToko L) {
    adrToko P = first(L);

    while (P != nullptr) {
        cout << "\nID Toko : " << P->info.id;
        cout << "\nNama    : " << P->info.nama;
        cout << "\nKota    : " << P->info.kota;
        cout << "\nRating  : " << P->info.rating;
        cout << "\nJumlah Produk : "
             << countProduk(P);
        cout << "\n-----------------------------";

        P = P->next;
    }
}

void displayProduk(ListToko L) {
    adrToko T = first(L);

    while (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr) {
            cout << "\nKode     : " << P->info.kode;
            cout << "\nNama     : " << P->info.nama;
            cout << "\nKategori : " << P->info.kategori;
            cout << "\nHarga    : " << P->info.harga;
            cout << "\nStok     : " << P->info.stok;
            cout << "\nToko     : " << T->info.nama;
            cout << "\n-----------------------------";

            P = P->next;
        }

        T = T->next;
    }
}

void displayProdukToko(ListToko L) {
    adrProduk P = nullptr;
    adrToko T = first(L);

    while (T != nullptr) {
        P = T->firstProduk;

        while (P != nullptr) {
            cout << "\nProduk : " << P->info.nama;
            cout << "\nDimiliki Toko : " << T->info.nama;
            cout << "\n-----------------------------";

            P = P->next;
        }

        T = T->next;
    }
}

int countProduk(adrToko T) {
    int jumlah = 0;

    if (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr) {
            jumlah++;
            P = P->next;
        }
    }

    return jumlah;
}

int countToko(ListToko L) {
    int jumlah = 0;
    adrToko P = first(L);

    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

int countSemuaProduk(ListToko L) {
    int jumlah = 0;
    adrToko T = first(L);

    while (T != nullptr) {
        jumlah += countProduk(T);
        T = T->next;
    }

    return jumlah;
}

void hapusStokKosong(ListToko &L, string id) {
    adrToko T = searchToko(L, id);

    if (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr) {
            adrProduk Q = P->next;

            if (P->info.stok == 0) {
                deleteProduk(T, P->info.kode);
            }

            P = Q;
        }
    }
}

void displayKategori(ListToko L, string kategori) {
    adrToko T = first(L);
    int jumlah = 0;

    while (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr) {
            if (P->info.kategori == kategori) {
                cout << "\nNama Produk : " << P->info.nama;
                cout << "\nHarga       : " << P->info.harga;
                cout << "\nStok        : " << P->info.stok;
                cout << "\nToko        : " << T->info.nama;
                cout << "\n-----------------------------";

                jumlah++;
            }

            P = P->next;
        }

        T = T->next;
    }

    cout << "\nTotal produk kategori " << kategori
         << " : " << jumlah << endl;
}

void statistik(ListToko L) {
    adrToko T = first(L);
    int totalStok = 0;
    double nilaiStok = 0;
    int totalProduk = 0;

    while (T != nullptr) {
        adrProduk P = T->firstProduk;

        while (P != nullptr) {
            totalProduk++;
            totalStok += P->info.stok;
            nilaiStok += P->info.harga * P->info.stok;

            P = P->next;
        }

        T = T->next;
    }

    cout << "\n===== STATISTIK MARKETPLACE =====";
    cout << "\nTotal Toko       : "
         << countToko(L);
    cout << "\nTotal Produk     : " << totalProduk;
    cout << "\nTotal Stok       : " << totalStok;
    cout << "\nNilai Seluruh Stok : Rp " << nilaiStok;
    cout << "\n=================================" << endl;
}

void tambahPembeli(ListPembeli &L, Pembeli x) {
    adrPembeli P = createElmPembeli(x);

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrPembeli Q = L.first;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

adrPembeli searchPembeli(ListPembeli L, string id) {
    adrPembeli P = L.first;

    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }

    return P;
}

void displayPembeli(ListPembeli L) {
    adrPembeli P = L.first;

    while (P != nullptr) {
        cout << "\nID Pembeli : " << P->info.id;
        cout << "\nNama       : " << P->info.nama;
        cout << "\n-----------------------------";

        P = P->next;
    }
}

void tambahKeranjang(
    ListKeranjang &L,
    ListPembeli LP,
    ListToko LT,
    string idPembeli,
    string kodeProduk,
    int jumlah
) {
    adrPembeli B = searchPembeli(LP, idPembeli);
    adrProduk P = searchProduk(LT, kodeProduk);

    if (B != nullptr && P != nullptr && jumlah > 0
        && P->info.stok >= jumlah) {

        Keranjang x;
        x.idPembeli = idPembeli;
        x.kodeProduk = kodeProduk;
        x.namaProduk = P->info.nama;
        x.harga = P->info.harga;
        x.jumlah = jumlah;

        adrKeranjang Q = L.first;
        bool ditemukan = false;

        while (Q != nullptr) {
            if (Q->info.idPembeli == idPembeli &&
                Q->info.kodeProduk == kodeProduk) {
                Q->info.jumlah += jumlah;
                ditemukan = true;
            }

            Q = Q->next;
        }

        if (!ditemukan) {
            adrKeranjang R = createElmKeranjang(x);
            R->next = L.first;
            L.first = R;
        }

        cout << "\nProduk berhasil ditambahkan ke keranjang.";
    } else {
        cout << "\nData pembeli atau produk tidak valid.";
    }
}

void displayKeranjang(
    ListKeranjang L, string idPembeli
) {
    adrKeranjang P = L.first;
    double total = 0;

    cout << "\n===== KERANJANG BELANJA =====";

    while (P != nullptr) {
        if (P->info.idPembeli == idPembeli) {
            double subtotal = P->info.harga * P->info.jumlah;

            cout << "\nProduk   : " << P->info.namaProduk;
            cout << "\nHarga    : " << P->info.harga;
            cout << "\nJumlah   : " << P->info.jumlah;
            cout << "\nSubtotal : " << subtotal;
            cout << "\n-----------------------------";

            total += subtotal;
        }

        P = P->next;
    }

    cout << "\nTotal Belanja : Rp " << total << endl;
}