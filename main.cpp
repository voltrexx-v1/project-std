#include "fitur.h"

// I.S. - . F.S. Menu ditampilkan dan pilihan disimpan di pilih.
void menu(int &pilih) {
    cout << "\n===== MARKETPLACE TOKO & PRODUK =====\n"
         << " --- MLL ---\n"
         << " 1. Tambah toko (insert first)\n"
         << " 2. Tambah produk ke toko (insert last)\n"
         << " 3. Hapus toko beserta produknya\n"
         << " 4. Hapus produk dari toko\n"
         << " 5. Cari toko\n"
         << " 6. Cari produk\n"
         << " 7. Cek relasi toko-produk\n"
         << " 8. Tampilkan toko beserta produknya\n"
         << " 9. Tampilkan produk beserta tokonya\n"
         << "10. Hitung produk suatu toko & toko pemilik produk\n"
         << " --- BST ---\n"
         << "11. Cari produk berdasarkan harga\n"
         << "12. Traversal in-order / pre-order / post-order\n"
         << "13. Harga termurah & termahal\n"
         << "14. Tinggi pohon & jumlah node\n"
         << " --- Fitur khusus ---\n"
         << "15. Cari produk dalam rentang harga\n"
         << "16. Toko dengan total nilai stok tertinggi\n"
         << "17. Hapus semua produk stok 0 dari toko\n"
         << " 0. Keluar\n"
         << "Pilihan: ";
    cin >> pilih;
}

int main() {
    ListToko L;
    BST root;
    int pilih = -1;
    createListToko(L);
    createBST(root);

    while (pilih != 0) {
        menu(pilih);

        if (pilih == 1) {
            InfoToko t;
            cout << "ID toko: "; cin >> t.id;
            cout << "Nama   : "; getline(cin >> ws, t.nama);
            cout << "Kota   : "; getline(cin >> ws, t.kota);
            cout << "Rating : "; cin >> t.rating;
            if (insertFirstToko(L, t)) cout << "Toko ditambahkan.\n";
            else cout << "Gagal: ID toko sudah dipakai.\n";

        } else if (pilih == 2) {
            string idToko;
            InfoProduk p;
            cout << "ID toko tujuan: "; cin >> idToko;
            cout << "Kode     : "; cin >> p.kode;
            cout << "Nama     : "; getline(cin >> ws, p.nama);
            cout << "Kategori : "; getline(cin >> ws, p.kategori);
            cout << "Harga    : "; cin >> p.harga;
            cout << "Stok     : "; cin >> p.stok;
            if (p.harga < 0 || p.stok < 0) cout << "Harga/stok tidak boleh negatif.\n";
            else if (tambahProdukMarketplace(L, root, idToko, p)) cout << "Produk ditambahkan ke MLL dan BST.\n";
            else cout << "Gagal: toko tidak ada atau kode produk sudah dipakai.\n";

        } else if (pilih == 3) {
            string idToko;
            cout << "ID toko: "; cin >> idToko;
            if (hapusTokoMarketplace(L, root, idToko)) cout << "Toko & seluruh produknya dihapus.\n";
            else cout << "Toko tidak ditemukan.\n";

        } else if (pilih == 4) {
            string idToko, kode;
            cout << "ID toko: "; cin >> idToko;
            cout << "Kode produk: "; cin >> kode;
            if (hapusProdukMarketplace(L, root, idToko, kode)) cout << "Produk dihapus.\n";
            else cout << "Produk tidak ditemukan di toko tersebut.\n";

        } else if (pilih == 5) {
            string idToko;
            cout << "ID toko: "; cin >> idToko;
            ElmToko *t = cariToko(L, idToko);
            if (t != NULL) cout << t->info.id << " | " << t->info.nama << " | " << t->info.kota
                                << " | Rating " << t->info.rating << endl;
            else cout << "Toko tidak ditemukan.\n";

        } else if (pilih == 6) {
            string kode;
            cout << "Kode produk: "; cin >> kode;
            ElmToko *t = cariTokoPemilik(L, kode);
            if (t != NULL) {
                ElmProduk *p = cariProduk(t, kode);
                cout << p->info.kode << " | " << p->info.nama << " | " << p->info.kategori
                     << " | Rp" << p->info.harga << " | Stok " << p->info.stok
                     << " | Toko " << t->info.nama << " (" << t->info.id << ")\n";
            } else cout << "Produk tidak ditemukan.\n";

        } else if (pilih == 7) {
            string idToko, kode;
            cout << "ID toko: "; cin >> idToko;
            cout << "Kode produk: "; cin >> kode;
            if (cekRelasi(L, idToko, kode)) cout << "Berelasi.\n";
            else cout << "Tidak berelasi.\n";

        } else if (pilih == 8) {
            tampilkanTokoDanProduk(L);

        } else if (pilih == 9) {
            tampilkanProdukDanToko(L);

        } else if (pilih == 10) {
            string idToko, kode;
            cout << "ID toko: "; cin >> idToko;
            cout << "Kode produk: "; cin >> kode;
            ElmToko *t = cariToko(L, idToko);
            if (t != NULL) cout << "Jumlah produk toko " << idToko << ": " << hitungProdukToko(t) << endl;
            else cout << "Toko tidak ditemukan.\n";
            cout << "Jumlah toko pemilik produk " << kode << ": " << hitungTokoPemilik(L, kode) << endl;

        } else if (pilih == 11) {
            long long harga;
            cout << "Harga: "; cin >> harga;
            ElmBST *n = cariBST(root, harga);
            if (n != NULL) tampilkanNode(n);
            else cout << "Tidak ada produk dengan harga tersebut.\n";

        } else if (pilih == 12) {
            cout << "\nIN-ORDER:\n";   inOrder(root);
            cout << "\nPRE-ORDER:\n";  preOrder(root);
            cout << "\nPOST-ORDER:\n"; postOrder(root);

        } else if (pilih == 13) {
            if (root == NULL) cout << "BST kosong.\n";
            else {
                cout << "Termurah : "; tampilkanNode(nodeMin(root));
                cout << "Termahal : "; tampilkanNode(nodeMax(root));
            }

        } else if (pilih == 14) {
            cout << "Tinggi BST  : " << tinggiBST(root) << endl;
            cout << "Jumlah node : " << jumlahNodeBST(root) << endl;

        } else if (pilih == 15) {
            long long a, b;
            cout << "Harga minimum: "; cin >> a;
            cout << "Harga maksimum: "; cin >> b;
            if (tampilkanRentang(root, a, b) == 0) cout << "Tidak ada produk pada rentang tersebut.\n";

        } else if (pilih == 16) {
            long long nilai;
            ElmToko *t = tokoNilaiStokTertinggi(L, nilai);
            if (t != NULL) cout << t->info.id << " | " << t->info.nama << " | Total nilai stok Rp" << nilai << endl;
            else cout << "Belum ada toko.\n";

        } else if (pilih == 17) {
            string idToko;
            cout << "ID toko: "; cin >> idToko;
            if (cariToko(L, idToko) == NULL) cout << "Toko tidak ditemukan.\n";
            else cout << hapusProdukStokNol(L, root, idToko) << " produk stok 0 dihapus (MLL & BST).\n";

        } else if (pilih != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
    return 0;
}
