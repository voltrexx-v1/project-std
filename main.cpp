#include "fitur.h"

// I.S. pilih adalah variabel untuk menerima pilihan menu.
// F.S. Menu utama ditampilkan dan pilihan pengguna disimpan pada pilih.
void menuUtama(int &pilih) {
    cout << "\n============================================\n";
    cout << "        MARKETPLACE TOKO DAN PRODUK\n";
    cout << "============================================\n";
    cout << "1.  Tambah toko\n";
    cout << "2.  Tambah produk ke toko\n";
    cout << "3.  Tampilkan semua toko dan produknya\n";
    cout << "4.  Tampilkan produk beserta toko pemilik\n";
    cout << "5.  Cari produk berdasarkan kode\n";
    cout << "6.  Cari produk berdasarkan rentang harga (BST)\n";
    cout << "7.  Tampilkan produk termurah dan termahal\n";
    cout << "8.  Tampilkan toko dengan nilai stok tertinggi\n";
    cout << "9.  Hapus semua produk stok 0 dari toko\n";
    cout << "10. Hapus satu produk dari toko\n";
    cout << "11. Hapus toko beserta seluruh produknya\n";
    cout << "12. Cek relasi toko dengan produk\n";
    cout << "13. Hitung jumlah produk dan pemilik produk\n";
    cout << "14. Tampilkan traversal BST\n";
    cout << "15. Tampilkan statistik BST\n";
    cout << "16. Cari semua produk dengan harga tertentu\n";
    cout << "0.  Keluar\n";
    cout << "Pilihan: ";
    cin >> pilih;
}

// I.S. info adalah variabel InfoToko.
// F.S. Data toko diinputkan ke dalam info.
void inputInfoToko(InfoToko &info) {
    cout << "ID toko       : ";
    cin >> info.id;
    cout << "Nama toko     : ";
    getline(cin >> ws, info.nama);
    cout << "Kota          : ";
    getline(cin >> ws, info.kota);
    cout << "Rating (0-5)  : ";
    cin >> info.rating;
}

// I.S. info adalah variabel InfoProduk.
// F.S. Data produk diinputkan ke dalam info.
void inputInfoProduk(InfoProduk &info) {
    cout << "Kode produk   : ";
    cin >> info.kode;
    cout << "Nama produk   : ";
    getline(cin >> ws, info.nama);
    cout << "Kategori      : ";
    getline(cin >> ws, info.kategori);
    cout << "Harga (Rp)    : ";
    cin >> info.harga;
    cout << "Stok          : ";
    cin >> info.stok;
}

// I.S. L adalah list toko dan kodeProduk adalah kode yang dicari.
// F.S. Informasi produk serta toko pemilik ditampilkan jika produk ditemukan.
void cariDanTampilkanProduk(ListToko L, string kodeProduk) {
    ElmToko *toko = cariTokoPemilikProduk(L, kodeProduk);
    if (toko != NULL) {
        ElmProduk *produk = cariProdukDiToko(toko, kodeProduk);
        cout << "\nProduk ditemukan.\n";
        tampilkanInfoProduk(produk);
        cout << "Toko pemilik: " << toko->info.nama << " (" << toko->info.id << ")\n";
    } else {
        cout << "Produk tidak ditemukan.\n";
    }
}

// I.S. root adalah BST.
// F.S. Menampilkan produk dengan harga minimum dan maksimum.
void tampilkanMinMaksBST(BST root, ListToko L) {
    ElmBST *min = nodeHargaMinimum(root);
    ElmBST *maks = nodeHargaMaksimum(root);
    if (root == NULL) {
        cout << "BST belum memiliki produk.\n";
    } else {
        cout << "\nProduk termurah:\n";
        ElmToko *tokoMin = cariTokoPemilikProduk(L, min->produk->info.kode);
        ElmToko *tokoMaks = cariTokoPemilikProduk(L, maks->produk->info.kode);
        cout << min->produk->info.kode << " - " << min->produk->info.nama
             << " | Rp" << min->key;
        if (tokoMin != NULL) {
            cout << " | Toko: " << tokoMin->info.nama;
        }
        cout << endl;
        cout << "\nProduk termahal:\n";
        cout << maks->produk->info.kode << " - " << maks->produk->info.nama
             << " | Rp" << maks->key;
        if (tokoMaks != NULL) {
            cout << " | Toko: " << tokoMaks->info.nama;
        }
        cout << endl;
    }
}

// I.S. root adalah BST.
// F.S. Menampilkan tinggi pohon dan jumlah node BST.
void tampilkanStatistikBST(BST root) {
    cout << "Jumlah node BST : " << jumlahNodeBST(root) << endl;
    cout << "Tinggi BST      : " << tinggiBST(root) << " level" << endl;
}

// I.S. root adalah BST.
// F.S. Menampilkan traversal in-order, pre-order, dan post-order.
void tampilkanSemuaTraversal(BST root) {
    cout << "\nIN-ORDER (harga kecil ke besar):\n";
    if (root == NULL) {
        cout << "BST kosong.\n";
    } else {
        tampilkanInOrder(root);
    }
    cout << "\nPRE-ORDER:\n";
    if (root == NULL) {
        cout << "BST kosong.\n";
    } else {
        tampilkanPreOrder(root);
    }
    cout << "\nPOST-ORDER:\n";
    if (root == NULL) {
        cout << "BST kosong.\n";
    } else {
        tampilkanPostOrder(root);
    }
}

// I.S. Belum ada struktur data marketplace yang diinisialisasi.
// F.S. Program menu dijalankan, seluruh data digunakan, lalu memori dibersihkan.
int main() {
    ListToko L;
    BST root;
    int pilih = -1;

    createListToko(L);
    createBST(root);

    while (pilih != 0) {
        menuUtama(pilih);

        if (pilih == 1) {
            InfoToko info;
            inputInfoToko(info);
            if (info.rating >= 0 && info.rating <= 5) {
                if (tambahToko(L, info)) {
                    cout << "Toko berhasil ditambahkan.\n";
                } else {
                    cout << "Gagal: ID toko sudah digunakan.\n";
                }
            } else {
                cout << "Rating harus berada pada rentang 0 sampai 5.\n";
            }
        } else if (pilih == 2) {
            string idToko;
            InfoProduk info;
            cout << "Masukkan ID toko tujuan: ";
            cin >> idToko;
            if (cariToko(L, idToko) != NULL) {
                inputInfoProduk(info);
                if (info.harga >= 0 && info.stok >= 0) {
                    if (tambahProdukKeToko(L, idToko, info)) {
                        ElmToko *toko = cariToko(L, idToko);
                        ElmProduk *produk = cariProdukDiToko(toko, info.kode);
                        insertBST(root, produk);
                        cout << "Produk berhasil ditambahkan ke MLL dan BST.\n";
                    } else {
                        cout << "Gagal: kode produk sudah digunakan atau produk tidak dapat ditambahkan.\n";
                    }
                } else {
                    cout << "Harga dan stok tidak boleh bernilai negatif.\n";
                }
            } else {
                cout << "Toko tidak ditemukan. Tambahkan toko terlebih dahulu.\n";
            }
        } else if (pilih == 3) {
            tampilkanTokoDanProduk(L);
        } else if (pilih == 4) {
            tampilkanProdukDanPemilik(L);
        } else if (pilih == 5) {
            string kodeProduk;
            cout << "Kode produk yang dicari: ";
            cin >> kodeProduk;
            cariDanTampilkanProduk(L, kodeProduk);
        } else if (pilih == 6) {
            long long minHarga;
            long long maksHarga;
            cout << "Harga minimum: ";
            cin >> minHarga;
            cout << "Harga maksimum: ";
            cin >> maksHarga;
            if (minHarga <= maksHarga && minHarga >= 0) {
                int jumlah = hitungProdukRentangBST(root, minHarga, maksHarga);
                if (jumlah == 0) {
                    cout << "Tidak ada produk pada rentang harga tersebut.\n";
                } else {
                    cout << "\nProduk pada rentang Rp" << minHarga << " sampai Rp" << maksHarga << ":\n";
                    tampilkanRentangHargaMarketplace(root, L, minHarga, maksHarga);
                }
            } else {
                cout << "Rentang harga tidak valid.\n";
            }
        } else if (pilih == 7) {
            tampilkanMinMaksBST(root, L);
        } else if (pilih == 8) {
            long long nilaiTerbesar = 0;
            ElmToko *toko = tokoNilaiStokTerbesar(L, nilaiTerbesar);
            if (toko == NULL) {
                cout << "Belum ada toko di marketplace.\n";
            } else {
                cout << "Toko dengan total nilai stok tertinggi:\n";
                cout << "ID Toko : " << toko->info.id << endl;
                cout << "Nama    : " << toko->info.nama << endl;
                cout << "Nilai   : Rp" << nilaiTerbesar << endl;
            }
        } else if (pilih == 9) {
            string idToko;
            cout << "ID toko yang akan dibersihkan: ";
            cin >> idToko;
            if (cariToko(L, idToko) != NULL) {
                int jumlah = hapusProdukStokNolMarketplace(L, root, idToko);
                cout << jumlah << " produk stok 0 berhasil dihapus dari MLL dan BST.\n";
            } else {
                cout << "Toko tidak ditemukan.\n";
            }
        } else if (pilih == 10) {
            string idToko;
            string kodeProduk;
            cout << "ID toko       : ";
            cin >> idToko;
            cout << "Kode produk   : ";
            cin >> kodeProduk;
            if (hapusProdukMarketplace(L, root, idToko, kodeProduk)) {
                cout << "Produk berhasil dihapus dari MLL dan BST.\n";
            } else {
                cout << "Produk tidak ditemukan atau indeks BST tidak tersedia.\n";
            }
        } else if (pilih == 11) {
            string idToko;
            cout << "ID toko yang akan dihapus: ";
            cin >> idToko;
            if (hapusTokoMarketplace(L, root, idToko)) {
                cout << "Toko beserta seluruh produknya berhasil dihapus.\n";
            } else {
                cout << "Toko tidak ditemukan.\n";
            }
        } else if (pilih == 12) {
            string idToko;
            string kodeProduk;
            cout << "ID toko       : ";
            cin >> idToko;
            cout << "Kode produk   : ";
            cin >> kodeProduk;
            if (cekRelasiTokoProduk(L, idToko, kodeProduk)) {
                cout << "Produk tersebut berelasi dengan toko yang dipilih.\n";
            } else {
                cout << "Produk tersebut tidak berelasi dengan toko yang dipilih.\n";
            }
        } else if (pilih == 13) {
            string idToko;
            string kodeProduk;
            cout << "ID toko       : ";
            cin >> idToko;
            cout << "Kode produk   : ";
            cin >> kodeProduk;
            ElmToko *toko = cariToko(L, idToko);
            if (toko != NULL) {
                cout << "Jumlah produk pada toko " << idToko << " : "
                     << hitungProdukDalamToko(toko) << endl;
            } else {
                cout << "Toko tidak ditemukan.\n";
            }
            cout << "Jumlah toko pemilik produk " << kodeProduk << " : "
                 << hitungTokoPemilikProduk(L, kodeProduk) << endl;
        } else if (pilih == 14) {
            tampilkanSemuaTraversal(root);
        } else if (pilih == 15) {
            tampilkanStatistikBST(root);
        } else if (pilih == 16) {
            long long harga;
            cout << "Harga produk yang dicari: ";
            cin >> harga;
            if (harga >= 0) {
                int jumlah = hitungProdukRentangBST(root, harga, harga);
                if (jumlah == 0) {
                    cout << "Tidak ada produk dengan harga tersebut.\n";
                } else {
                    cout << "Produk dengan harga Rp" << harga << ":\n";
                    tampilkanRentangHargaMarketplace(root, L, harga, harga);
                }
            } else {
                cout << "Harga tidak boleh negatif.\n";
            }
        } else if (pilih != 0) {
            cout << "Pilihan menu tidak tersedia.\n";
        }
    }

    // Membersihkan BST lebih dahulu agar tidak ada pointer indeks yang tertinggal.
    hapusSemuaBST(root);
    while (L != NULL) {
        string idToko = L->info.id;
        hapusTokoDariList(L, idToko);
    }
    cout << "Program selesai.\n";
    return 0;
}
