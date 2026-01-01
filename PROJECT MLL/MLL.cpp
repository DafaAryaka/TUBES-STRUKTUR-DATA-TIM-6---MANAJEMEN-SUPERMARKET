#include "MLL.h"
#include <iostream>

using namespace std;


void tampilan(){
    cout << "\n========================================\n";
    cout << "  APLIKASI MANAJEMEN BARANG SUPERMARKET\n";
    cout << "========================================\n";
    cout << "1. Tambah Kategori\n";
    cout << "2. Tambah SubKategori\n";
    cout << "3. Tambah Barang\n";
    cout << "4. Tampilkan Semua Data\n";
    cout << "5. Cari Barang\n";
    cout << "6. Update Barang\n";
    cout << "7. Hapus Barang\n";
    cout << "8. Hapus SubKategori\n";
    cout << "9. Hapus Kategori\n";
    cout << "0. Keluar\n";
    cout << "========================================\n";
    cout << "Pilih menu : ";
}

/* ================= CREATE LIST ================= */
void createListKategori(ListKategori &L) {
    L.first = nullptr;
    L.last = nullptr;
}



/* ================= IS EMPTY ================= */
bool isEmptyKategori(ListKategori L) {
    return L.first == nullptr;
}

bool isEmptySubKategori(adrKategori K) {
    return K->firstSubKategori == nullptr;
}

bool isEmptyBarang(adrSubKategori SK) {
    return SK->firstBarang == nullptr;
}




/* ================= CREATE NODE ================= */
adrKategori createElementKategori(string namaKategori) {
    adrKategori K = new elementKategori;
    K->info.namaKategori = namaKategori;
    K->firstSubKategori = nullptr;
    K->next = nullptr;
    K->prev = nullptr;
    return K;
}

adrSubKategori createElementSubKategori(string namaSubKategori) {
    adrSubKategori SK = new elementSubKategori;
    SK->info.namaSubKategori = namaSubKategori;
    SK->firstBarang = nullptr;
    SK->next = nullptr;
    SK->prev = nullptr;
    return SK;
}

adrBarang createElementBarang(string namaBarang, int stok, int harga, int kedaluwarsa) {
    adrBarang B = new elementBarang;
    B->info.namaBarang = namaBarang;
    B->info.stok = stok;
    B->info.harga = harga;
    B->info.kedaluwarsa = kedaluwarsa;
    B->next = nullptr;
    B->prev = nullptr;
    return B;
}



/* ================= ADD ================= */
void addKategori(ListKategori &L, adrKategori K) {
    if (isEmptyKategori(L)) {
        L.first = K;
        L.last = K;
    } else {
        L.last->next = K;
        K->prev = L.last;
        L.last = K;
    }
}

void addSubKategori(adrKategori K, adrSubKategori SK) {
    if (isEmptySubKategori(K)) {
        K->firstSubKategori = SK;
    } else {
        adrSubKategori temp = K->firstSubKategori;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = SK;
        SK->prev = temp;
    }
}

void addBarang(adrSubKategori SK, adrBarang B) {
    if (isEmptyBarang(SK)) {
        SK->firstBarang = B;
    } else {
        adrBarang temp = SK->firstBarang;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = B;
        B->prev = temp;
    }
}



/* ================= SEARCH ================= */
adrKategori searchKategori(ListKategori L, string namaKategori) {
    adrKategori K = L.first;
    while (K != nullptr) {
        if (K->info.namaKategori == namaKategori) {
            return K;
        }
        K = K->next;
    }
    return nullptr;
}

adrSubKategori searchSubKategori(adrKategori K, string namaSubKategori) {
    if (K == nullptr) return nullptr;

    adrSubKategori SK = K->firstSubKategori;
    while (SK != nullptr) {
        if (SK->info.namaSubKategori == namaSubKategori) {
            return SK;
        }
        SK = SK->next;
    }
    return nullptr;
}

adrBarang searchBarang(ListKategori L, string namaBarang) {
    adrKategori K = L.first;
    while (K != nullptr) {
        adrSubKategori SK = K->firstSubKategori;
        while (SK != nullptr) {
            adrBarang B = SK->firstBarang;
            while (B != nullptr) {
                if (B->info.namaBarang == namaBarang) {
                    return B;
                }
                B = B->next;
            }
            SK = SK->next;
        }
        K = K->next;
    }
    return nullptr;
}



/* ================= DISPLAY ================= */
void displayAll(ListKategori L) {
     adrKategori K = L.first;

    if (K == NULL) {
        cout << "Data kosong.\n";
        return;
    }

    while (K != NULL) {
        cout << "========================================================\n";
        cout << "KATEGORI : " << K->info.namaKategori << endl;

        adrSubKategori SK = K->firstSubKategori;
        if (SK == NULL) {
            cout << "  (Tidak ada subkategori)\n";
        }

        while (SK != NULL) {
            cout << "--------------------------------------------------------\n";
            cout << "  Subkategori : " << SK->info.namaSubKategori << endl;
            cout << "  ------------------------------------------------------\n";
            cout << "  No | Nama Barang   | Stok | Harga   | Kedaluwarsa\n";
            cout << "  ------------------------------------------------------\n";

            adrBarang B = SK->firstBarang;
            int no = 1;

            if (B == NULL) {
                cout << "  -  | (Tidak ada barang)\n";
            }

            while (B != NULL) {
                cout << "  " << no << "  | "
                     << B->info.namaBarang;

                // spasi manual biar rapi
                int sisa = 14 - B->info.namaBarang.length();
                for (int i = 0; i < sisa; i++) cout << " ";

                cout << "| " << B->info.stok
                     << "   | " << B->info.harga
                     << "   | " << B->info.kedaluwarsa << endl;

                no++;
                B = B->next;
            }

            cout << "  ------------------------------------------------------\n";
            SK = SK->next;
        }

        K = K->next;
    }
    cout << "========================================================\n";
    }


void displayKategori(adrKategori K) {
    cout << "Kategori: " << K->info.namaKategori << endl;
    adrSubKategori SK = K->firstSubKategori;
    while (SK != nullptr) {
        displaySubKategori(SK);
        SK = SK->next;
    }
}

void displaySubKategori(adrSubKategori SK) {
    cout << "  SubKategori: " << SK->info.namaSubKategori << endl;
    adrBarang B = SK->firstBarang;
    while (B != nullptr) {
        displayBarang(B);
        B = B->next;
    }
}

void displayBarang(adrBarang B) {
    cout << "    Barang: " << B->info.namaBarang
         << ", Stok: " << B->info.stok
         << ", Harga: " << B->info.harga
         << ", Kedaluwarsa: " << B->info.kedaluwarsa << endl;
}



/* ================= UPDATE ================= */
void updateKategori(adrKategori K, string namaKategori) {
    if (K != nullptr) {
        K->info.namaKategori = namaKategori;
    }
}

void updateSubKategori(adrSubKategori SK, string namaSubKategori) {
    if (SK != nullptr) {
        SK->info.namaSubKategori = namaSubKategori;
    }
}

void updateBarang(adrBarang &B, int stok, int harga, int kedaluwarsa) {
    if (B != nullptr) {
        B->info.stok = stok;
        B->info.harga = harga;
        B->info.kedaluwarsa = kedaluwarsa;
    }
}

/* ================= DELETE ================= */
void deleteBarang(adrSubKategori &SK, adrBarang &B) {
    if (B == nullptr || SK == nullptr) return;

    if (B->prev != nullptr) {
        B->prev->next = B->next;
    } else {
        SK->firstBarang = B->next;
    }

    if (B->next != nullptr) {
        B->next->prev = B->prev;
    }

    delete B;
    B = nullptr;
}

void deleteSubKategori(adrKategori &K, adrSubKategori &SK) {
    if (SK == nullptr || K == nullptr) return;

    while (SK->firstBarang != nullptr) {
        deleteBarang(SK, SK->firstBarang);
    }

    if (SK->prev != nullptr) {
        SK->prev->next = SK->next;
    } else {
        K->firstSubKategori = SK->next;
    }

    if (SK->next != nullptr) {
        SK->next->prev = SK->prev;
    }

    delete SK;
    SK = nullptr;
}

void deleteKategori(ListKategori &L, adrKategori &K) {
    if (K == nullptr) return;

    while (K->firstSubKategori != nullptr) {
        deleteSubKategori(K, K->firstSubKategori);
    }

    if (K->prev != nullptr) {
        K->prev->next = K->next;
    } else {
        L.first = K->next;
    }

    if (K->next != nullptr) {
        K->next->prev = K->prev;
    } else {
        L.last = K->prev;
    }

    delete K;
    K = nullptr;
}
