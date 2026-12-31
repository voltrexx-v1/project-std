#include "MLL.h"
#include "bst.h"
#include "fitur.h"

void menuTampilkanBST(BST root) {
    int sub = -1;
    while (sub != 0) {
        cout << "\n--- TAMPILKAN BST ---";
        cout << "\n1. In-Order";
        cout << "\n2. Pre-Order";
        cout << "\n3. Post-Order";
        cout << "\n0. Kembali";
        cout << "\nPilih Menu: ";
        cin >> sub;

        if (sub == 1) {
            cout << "\n[Traversal In-Order (Harga Terkecil -> Terbesar)]\n";
            if (root == nullptr) {
                cout << "BST masih kosong (belum ada produk).\n";
            } else {
                inOrder(root);
            }
        } else if (sub == 2) {
            cout << "\n[Traversal Pre-Order (Root, Left, Right)]\n";
            if (root == nullptr) {
                cout << "BST masih kosong (belum ada produk).\n";
            } else {
                preOrder(root);
            }
        } else if (sub == 3) {
            cout << "\n[Traversal Post-Order (Left, Right, Root)]\n";
            if (root == nullptr) {
                cout << "BST masih kosong (belum ada produk).\n";
            } else {
                postOrder(root);
            }
        } else if (sub != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuCariProdukBST(BST root) {
    int sub = -1;
    while (sub != 0) {
        cout << "\n--- CARI PRODUK (BST) ---";
        cout << "\n1. Search BST (Berdasarkan Harga)";
        cout << "\n2. Search Range (Rentang Harga)";
        cout << "\n0. Kembali";
        cout << "\nPilih Menu: ";
        cin >> sub;

        if (sub == 1) {
            double harga;
            cout << "Masukkan harga yang dicari: ";
            cin >> harga;

            if (root == nullptr) {
                cout << "BST masih kosong (belum ada produk).\n";
            } else {
                cout << "\n[Hasil Pencarian Harga Rp";
                cetakHarga(harga);
                cout << "]\n";
                int jumlah = tampilkanHargaSama(root, harga);
                if (jumlah == 0) {
                    cout << "Produk dengan harga tersebut tidak ditemukan.\n";
                } else {
                    cout << "Total produk ditemukan: " << jumlah << "\n";
                }
            }
        } else if (sub == 2) {
            double minH, maxH;
            cout << "Masukkan harga minimum  : ";
            cin >> minH;
            cout << "Masukkan harga maksimum : ";
            cin >> maxH;

            if (minH > maxH) {
                cout << "Error: Harga minimum tidak boleh lebih besar daripada harga maksimum.\n";
            } else if (root == nullptr) {
                cout << "BST masih kosong (belum ada produk).\n";
            } else {
                cout << "\n[Hasil Pencarian Rentang Rp";
                cetakHarga(minH);
                cout << " - Rp";
                cetakHarga(maxH);
                cout << "]\n";
                int jumlah = tampilkanRentang(root, minH, maxH);
                if (jumlah == 0) {
                    cout << "Tidak ada produk dalam rentang harga tersebut.\n";
                } else {
                    cout << "Total produk ditemukan: " << jumlah << "\n";
                }
            }
        } else if (sub != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuTermurahTermahal(BST root) {
    cout << "\n--- PRODUK TERMURAH DAN TERMAHAL ---\n";
    if (root == nullptr) {
        cout << "BST masih kosong (belum ada produk).\n";
    } else {
        ElmBST *minNode = nodeMin(root);
        ElmBST *maxNode = nodeMax(root);

        cout << "\n[Produk Termurah (Rp";
        cetakHarga(minNode->key);
        cout << ")]\n";
        tampilkanHargaSama(root, minNode->key);

        cout << "\n[Produk Termahal (Rp";
        cetakHarga(maxNode->key);
        cout << ")]\n";
        tampilkanHargaSama(root, maxNode->key);
    }
}

void menuStatistikBST(BST root) {
    cout << "\n--- STATISTIK BST ---";
    cout << "\nTinggi BST      : " << tinggiBST(root);
    cout << "\nJumlah Node BST : " << jumlahNodeBST(root);
    cout << "\n---------------------\n";
}

void menuBST(BST root) {
    int pilihanBST = -1;
    while (pilihanBST != 0) {
        cout << "\n========================================";
        cout << "\n       KELOLA BST HARGA PRODUK";
        cout << "\n========================================\n";
        cout << "\n1. Tampilkan BST";
        cout << "\n2. Cari Produk";
        cout << "\n3. Tampilkan Produk Termurah dan Termahal";
        cout << "\n4. Tampilkan Statistik BST";
        cout << "\n0. Kembali\n";
        cout << "\nPilih Menu: ";
        cin >> pilihanBST;

        if (pilihanBST == 1) {
            menuTampilkanBST(root);
        } else if (pilihanBST == 2) {
            menuCariProdukBST(root);
        } else if (pilihanBST == 3) {
            menuTermurahTermahal(root);
        } else if (pilihanBST == 4) {
            menuStatistikBST(root);
        } else if (pilihanBST != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}

int main() {
    ListToko LT;
    ListPembeli LP;
    ListKeranjang LK;
    BST root;

    createList(LT);
    createPembeli(LP);
    createKeranjang(LK);
    createBST(root);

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
        cout << "\n19. Toko dengan Total Nilai Stok Tertinggi";
        cout << "\n20. Kelola BST Harga Produk";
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

                if (x.harga < 0 || x.stok < 0) {
                    cout << "Harga dan stok tidak boleh bernilai negatif.";
                } else if (tambahProdukMarketplace(LT, root, id, x)) {
                    cout << "Produk berhasil ditambahkan ke MLL dan BST.";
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

            if (hapusTokoMarketplace(LT, root, id)) {
                cout << "Toko dan seluruh produknya berhasil dihapus dari MLL dan BST.";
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

            if (hapusProdukMarketplace(LT, root, id, kode)) {
                cout << "Produk berhasil dihapus dari MLL dan BST.";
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
                cout << "\nHarga    : ";
                cetakHarga(P->info.harga);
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
                int terhapus = hapusProdukStokNol(LT, root, id);
                cout << "Sebanyak " << terhapus
                     << " produk dengan stok 0 berhasil dihapus dari MLL dan BST.";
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

        else if (pilihan == 19) {
            tampilkanTokoNilaiStokTertinggi(LT);
        }

        else if (pilihan == 20) {
            menuBST(root);
        }

        else if (pilihan == 0) {
            cout << "Program selesai.\n";
        }

        else {
            cout << "Pilihan tidak tersedia.";
        }
    }

    hapusSemuaBST(root);
    while (first(LT) != nullptr) {
        deleteToko(LT, first(LT)->info.id);
    }
    while (LP.first != nullptr) {
        adrPembeli hapusP = LP.first;
        LP.first = LP.first->next;
        delete hapusP;
    }
    while (LK.first != nullptr) {
        adrKeranjang hapusK = LK.first;
        LK.first = LK.first->next;
        delete hapusK;
    }

    return 0;
}
