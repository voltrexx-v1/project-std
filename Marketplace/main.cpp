
#include "MLL.h"

int main() {
    ListToko LT;
    ListPembeli LP;
    ListKeranjang LK;

    createList(LT);
    createPembeli(LP);
    createKeranjang(LK);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n\n===== MARKETPLACE TOKO DAN PRODUK =====";
        cout << "\n1. Tambah Toko";
        cout << "\n2. Tambah Produk";
        cout << "\n3. Hapus Toko";
        cout << "\n4. Hapus Produk";
        cout << "\n5. Cari Toko";
        cout << "\n6. Cari Produk";
        cout << "\n7. Cek Relasi Toko dan Produk";
        cout << "\n8. Tampilkan Semua Toko";
        cout << "\n9. Tampilkan Semua Produk";
        cout << "\n10. Tampilkan Produk Beserta Tokonya";
        cout << "\n11. Hitung Produk dalam Toko";
        cout << "\n12. Hapus Produk Stok 0";
        cout << "\n13. Tambah Pembeli";
        cout << "\n14. Tampilkan Pembeli";
        cout << "\n15. Tambah Keranjang Belanja";
        cout << "\n16. Tampilkan Keranjang";
        cout << "\n17. Produk Berdasarkan Kategori";
        cout << "\n18. Statistik Marketplace";
        cout << "\n0. Keluar";
        cout << "\nPilih Menu : ";
        cin >> pilihan;

        if (pilihan == 1) {
            Toko x;

            cout << "ID Toko : ";
            cin >> x.id;

            cout << "Nama Toko : ";
            cin.ignore();
            getline(cin, x.nama);

            cout << "Kota : ";
            getline(cin, x.kota);

            cout << "Rating : ";
            cin >> x.rating;

            if (searchToko(LT, x.id) == nullptr) {
                adrToko P = createToko(x);
                insertToko(LT, P);

                cout << "Toko berhasil ditambahkan.";
            } else {
                cout << "ID toko sudah digunakan.";
            }
        }

        else if (pilihan == 2) {
            string id;
            Produk x;

            cout << "Masukkan ID Toko : ";
            cin >> id;

            adrToko T = searchToko(LT, id);

            if (T != nullptr) {
                cout << "Kode Produk : ";
                cin >> x.kode;

                cout << "Nama Produk : ";
                cin.ignore();
                getline(cin, x.nama);

                cout << "Kategori : ";
                getline(cin, x.kategori);

                cout << "Harga : ";
                cin >> x.harga;

                cout << "Stok : ";
                cin >> x.stok;

                if (searchProduk(LT, x.kode) == nullptr) {
                    adrProduk P = createProduk(x);
                    insertProduk(T, P);

                    cout << "Produk berhasil ditambahkan.";
                } else {
                    cout << "Kode produk sudah digunakan.";
                }
            } else {
                cout << "Toko tidak ditemukan.";
            }
        }

        else if (pilihan == 3) {
            string id;

            cout << "ID Toko yang dihapus : ";
            cin >> id;

            if (searchToko(LT, id) != nullptr) {
                deleteToko(LT, id);
                cout << "Toko dan seluruh produknya berhasil dihapus.";
            } else {
                cout << "Toko tidak ditemukan.";
            }
        }

        else if (pilihan == 4) {
            string id, kode;

            cout << "ID Toko : ";
            cin >> id;

            cout << "Kode Produk : ";
            cin >> kode;

            adrToko T = searchToko(LT, id);

            if (searchRelasi(T, kode)) {
                deleteProduk(T, kode);
                cout << "Produk berhasil dihapus.";
            } else {
                cout << "Produk tidak ditemukan pada toko tersebut.";
            }
        }

        else if (pilihan == 5) {
            string id;

            cout << "Masukkan ID Toko : ";
            cin >> id;

            adrToko T = searchToko(LT, id);

            if (T != nullptr) {
                cout << "\nNama Toko : " << T->info.nama;
                cout << "\nKota      : " << T->info.kota;
                cout << "\nRating    : " << T->info.rating;
            } else {
                cout << "Toko tidak ditemukan.";
            }
        }

        else if (pilihan == 6) {
            string kode;

            cout << "Kode Produk : ";
            cin >> kode;

            adrProduk P = searchProduk(LT, kode);

            if (P != nullptr) {
                cout << "\nNama     : " << P->info.nama;
                cout << "\nKategori : " << P->info.kategori;
                cout << "\nHarga    : " << P->info.harga;
                cout << "\nStok     : " << P->info.stok;
            } else {
                cout << "Produk tidak ditemukan.";
            }
        }

        else if (pilihan == 7) {
            string id, kode;

            cout << "ID Toko : ";
            cin >> id;

            cout << "Kode Produk : ";
            cin >> kode;

            adrToko T = searchToko(LT, id);

            if (searchRelasi(T, kode)) {
                cout << "Produk merupakan milik toko tersebut.";
            } else {
                cout << "Relasi tidak ditemukan.";
            }
        }

        else if (pilihan == 8) {
            displayToko(LT);
        }

        else if (pilihan == 9) {
            displayProduk(LT);
        }

        else if (pilihan == 10) {
            displayProdukToko(LT);
        }

        else if (pilihan == 11) {
            string id;

            cout << "ID Toko : ";
            cin >> id;

            adrToko T = searchToko(LT, id);

            if (T != nullptr) {
                cout << "Jumlah Produk : "
                     << countProduk(T);
            } else {
                cout << "Toko tidak ditemukan.";
            }
        }

        else if (pilihan == 12) {
            string id;

            cout << "ID Toko : ";
            cin >> id;

            if (searchToko(LT, id) != nullptr) {
                hapusStokKosong(LT, id);
                cout << "Produk dengan stok 0 berhasil dihapus.";
            } else {
                cout << "Toko tidak ditemukan.";
            }
        }

        else if (pilihan == 13) {
            Pembeli x;

            cout << "ID Pembeli : ";
            cin >> x.id;

            cout << "Nama Pembeli : ";
            cin.ignore();
            getline(cin, x.nama);

            if (searchPembeli(LP, x.id) == nullptr) {
                tambahPembeli(LP, x);
                cout << "Pembeli berhasil ditambahkan.";
            } else {
                cout << "ID pembeli sudah digunakan.";
            }
        }

        else if (pilihan == 14) {
            displayPembeli(LP);
        }

        else if (pilihan == 15) {
            string id, kode;
            int jumlah;

            cout << "ID Pembeli : ";
            cin >> id;

            cout << "Kode Produk : ";
            cin >> kode;

            cout << "Jumlah : ";
            cin >> jumlah;

            tambahKeranjang(
                LK, LP, LT, id, kode, jumlah
            );
        }

        else if (pilihan == 16) {
            string id;

            cout << "ID Pembeli : ";
            cin >> id;

            displayKeranjang(LK, id);
        }

        else if (pilihan == 17) {
            string kategori;

            cout << "Masukkan Kategori : ";
            cin.ignore();
            getline(cin, kategori);

            displayKategori(LT, kategori);
        }

        else if (pilihan == 18) {
            statistik(LT);
        }

        else if (pilihan == 0) {
            cout << "Program selesai.";
        }

        else {
            cout << "Pilihan tidak tersedia.";
        }
    }

    return 0;
}