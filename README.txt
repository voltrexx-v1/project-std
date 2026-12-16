TUGAS BESAR STRUKTUR DATA
Topik 2: Marketplace Toko dan Produk (MLL-00, BST key Harga Produk)

FILE PROGRAM
- produk.h / produk.cpp : ADT node produk dan informasi produk.
- toko.h / toko.cpp     : ADT node toko yang memiliki pointer ke child list produk.
- mll.h / mll.cpp       : operasi Multi Linked-List MLL-00.
- bst.h / bst.cpp       : operasi Binary Search Tree berdasarkan harga produk.
- fitur.h / fitur.cpp   : operasi yang harus menjaga sinkronisasi MLL dan BST.
- main.cpp              : menu utama program.

CARA COMPILE (g++)
Buka terminal pada folder ini, lalu jalankan:

g++ -std=c++11 main.cpp toko.cpp produk.cpp mll.cpp bst.cpp fitur.cpp -o marketplace.exe

Jalankan di Windows PowerShell:
.\marketplace.exe

Jika memakai Linux/macOS, compile dengan:
g++ -std=c++11 main.cpp toko.cpp produk.cpp mll.cpp bst.cpp fitur.cpp -o marketplace

Lalu jalankan:
./marketplace

Jalankan di Linux/macOS:
./marketplace

RANCANGAN STRUKTUR
MLL-00:
- List parent adalah list toko.
- Setiap node toko memiliki pointer firstProduk ke list child.
- List child adalah list produk.
- Setiap produk hanya dimasukkan ke satu toko.
- Penambahan toko memakai insert first.
- Penambahan produk memakai insert last.
- Relasi toko-produk direpresentasikan oleh pointer firstProduk di node toko; tidak ada list relasi terpisah pada model MLL-00.

BST:
- Key setiap node BST adalah harga produk.
- Node BST menyimpan pointer ke node produk pada MLL.
- Harga yang sama diperbolehkan. Untuk menjaga aturan BST, harga yang sama dimasukkan ke subtree kanan.
- Pencarian rentang harga menampilkan produk dari seluruh toko beserta toko pemiliknya.
- Penghapusan produk dilakukan berdasarkan alamat node produk agar produk yang harganya sama tidak tertukar.
- Penghapusan toko dan penghapusan produk stok 0 selalu memperbarui BST terlebih dahulu.

FUNGSI TOPIK KHUSUS
1. Pencarian rentang harga melalui BST.
2. Produk termurah dan termahal dari BST.
3. Toko dengan total nilai stok tertinggi, yaitu jumlah (harga x stok) semua produknya.
4. Menghapus semua produk stok 0 dari toko yang dipilih serta menghapus indeksnya dari BST.

CATATAN
- Kode produk dibuat unik untuk seluruh marketplace.
- ID toko dibuat unik.
- Harga menggunakan bilangan bulat rupiah (long long).
- Tinggi BST dihitung dalam satuan level: pohon kosong = 0 dan satu node = 1.
- Nama toko, nama produk, dan kategori dapat berisi spasi.
- Program menggunakan iostream dan string, tanpa vector, algorithm, atau container STL.
- Tidak ada break atau return di dalam perulangan.
- Sebelum dikumpulkan, sesuaikan penamaan serta bentuk ADT dengan template List yang secara resmi digunakan dosen di kelas, apabila berbeda. File ADT standar dari perkuliahan belum disertakan pada bahan yang diunggah.
