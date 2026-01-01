#include <iostream>
#include "MLL.h"

using namespace std;

int main() {
    ListKategori L;
    createListKategori(L);

    int pilih;
    bool kondisi = true;

    while (kondisi) {
        tampilan();
        cin >> pilih;

        if (pilih == 0) {
            cout << "Program dihentikan.\n";
            kondisi = false;
        }


        else if (pilih == 1) {
            string namaKategori;
            cout << "Nama Kategori : ";
            cin >> namaKategori;

            adrKategori K = createElementKategori(namaKategori);
            addKategori(L, K);

            cout << "Kategori berhasil ditambahkan.\n";
        }


        else if (pilih == 2) {
            string namaKategori, namaSubKategori;
            char lanjut;

            cout << "Nama Kategori : ";
            cin >> namaKategori;

            adrKategori K = searchKategori(L, namaKategori);
            if (K == NULL) {
                cout << "Kategori tidak ditemukan.\n";
            } else {
                lanjut = 'y';
                while (lanjut == 'y') {
                    cout << "Nama SubKategori : ";
                    cin >> namaSubKategori;

                    adrSubKategori SK = createElementSubKategori(namaSubKategori);
                    addSubKategori(K, SK);

                    cout << "Subkategori ditambahkan.\n";
                    cout << "Tambah subkategori lagi? (y/n): ";
                    cin >> lanjut;
                }
            }
        }

        else if (pilih == 3) {
            string namaKategori, namaSubKategori, namaBarang;
            int stok, harga, kedaluwarsa;
            char lanjut;

            cout << "Nama Kategori : ";
            cin >> namaKategori;

            adrKategori K = searchKategori(L, namaKategori);
            if (K == NULL) {
                K = createElementKategori(namaKategori);
                addKategori(L, K);
                cout << "Kategori baru dibuat.\n";
            }

            cout << "Nama SubKategori : ";
            cin >> namaSubKategori;

            adrSubKategori SK = searchSubKategori(K, namaSubKategori);
            if (SK == NULL) {
                SK = createElementSubKategori(namaSubKategori);
                addSubKategori(K, SK);
                cout << "Subkategori baru dibuat.\n";
            }

            lanjut = 'y';
            while (lanjut == 'y') {
                cout << "Nama Barang  : ";
                cin >> namaBarang;
                cout << "Stok         : ";
                cin >> stok;
                cout << "Harga        : ";
                cin >> harga;
                cout << "Kedaluwarsa  : ";
                cin >> kedaluwarsa;

                adrBarang B = createElementBarang(namaBarang, stok, harga, kedaluwarsa);
                addBarang(SK, B);

                cout << "Barang ditambahkan.\n";
                cout << "Tambah barang lagi? (y/n): ";
                cin >> lanjut;
            }
        }


        else if (pilih == 4) {
            displayAll(L);
        }


        else if (pilih == 5) {
            string namaBarang;
            cout << "Nama Barang : ";
            cin >> namaBarang;

            adrBarang B = searchBarang(L, namaBarang);
            if (B == NULL) {
                cout << "Barang tidak ditemukan.\n";
            } else {
                displayBarang(B);
            }
        }

        else if (pilih == 6) {
            string namaBarang;
            int stok, harga, kedaluwarsa;

            cout << "Nama Barang : ";
            cin >> namaBarang;

            adrBarang B = searchBarang(L, namaBarang);
            if (B == NULL) {
                cout << "Barang tidak ditemukan.\n";
            } else {
                cout << "Stok Baru        : ";
                cin >> stok;
                cout << "Harga Baru       : ";
                cin >> harga;
                cout << "Kedaluwarsa Baru : ";
                cin >> kedaluwarsa;

                updateBarang(B, stok, harga, kedaluwarsa);
                cout << "Barang berhasil diperbarui.\n";
            }
        }

        else if (pilih == 7) {
            string namaKategori, namaSubKategori, namaBarang;

            cout << "Nama Kategori    : ";
            cin >> namaKategori;
            cout << "Nama SubKategori : ";
            cin >> namaSubKategori;
            cout << "Nama Barang      : ";
            cin >> namaBarang;

            adrKategori K = searchKategori(L, namaKategori);
            if (K == NULL) {
                cout << "Kategori tidak ditemukan.\n";
                continue;
            }

            adrSubKategori SK = searchSubKategori(K, namaSubKategori);
            if (SK == NULL) {
                cout << "Subkategori tidak ditemukan.\n";
                continue;
            }

            adrBarang B = SK->firstBarang;
            while (B != NULL && B->info.namaBarang != namaBarang) {
                B = B->next;
            }

            if (B == NULL) {
                cout << "Barang tidak ditemukan.\n";
            } else {
                deleteBarang(SK, B);
                cout << "Barang berhasil dihapus.\n";
            }
        }

        else if (pilih == 8) {
            string namaKategori, namaSubKategori;

            cout << "Nama Kategori    : ";
            cin >> namaKategori;
            cout << "Nama SubKategori : ";
            cin >> namaSubKategori;

            adrKategori K = searchKategori(L, namaKategori);
            if (K == NULL) {
                cout << "Kategori tidak ditemukan.\n";
            } else {
                adrSubKategori SK = searchSubKategori(K, namaSubKategori);
                if (SK == NULL) {
                    cout << "Subkategori tidak ditemukan.\n";
                } else {
                    deleteSubKategori(K, SK);
                    cout << "Subkategori berhasil dihapus.\n";
                }
            }
        }

        else if (pilih == 9) {
            string namaKategori;
            cout << "Nama Kategori : ";
            cin >> namaKategori;

            adrKategori K = searchKategori(L, namaKategori);
            if (K == NULL) {
                cout << "Kategori tidak ditemukan.\n";
            } else {
                deleteKategori(L, K);
                cout << "Kategori berhasil dihapus.\n";
            }
        }

        else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    cout << "Aplikasi telah ditutup.\n";
    return 0;
}
