#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <string>
using namespace std;

typedef struct elementKategori *adrKategori;
typedef struct elementSubKategori *adrSubKategori;
typedef struct elementBarang *adrBarang;

struct Kategori{
    string namaKategori;
};

struct SubKategori{
    string namaSubKategori;
};

struct Barang{
    string namaBarang;
    int stok;
    int harga;
    int kedaluwarsa;
};

struct elementKategori{
    Kategori info;
    adrKategori next;
    adrKategori prev;
    adrSubKategori firstSubKategori;
};

struct elementSubKategori{
    SubKategori info;
    adrSubKategori next;
    adrSubKategori prev;
    adrBarang firstBarang;
};

struct elementBarang{
    Barang info;
    adrBarang next;
    adrBarang prev;
};

struct ListKategori{
    adrKategori first;
    adrKategori last;
};
void tampilan();
void createListKategori(ListKategori &L);

bool isEmptyKategori(ListKategori L);
bool isEmptySubKategori(adrKategori K);
bool isEmptyBarang(adrSubKategori SK);

adrKategori createElementKategori(string namaKategori);
adrSubKategori createElementSubKategori(string namaSubKategori);
adrBarang createElementBarang(string namaBarang, int stok, int harga, int kedaluwarsa);

void addKategori(ListKategori &L, adrKategori K);
void addSubKategori(adrKategori K, adrSubKategori SK);
void addBarang(adrSubKategori SK, adrBarang B);

adrBarang searchBarang(ListKategori L, string namaBarang);
adrSubKategori searchSubKategori(adrKategori K, string namaSubKategori);
adrKategori searchKategori(ListKategori L, string namaKategori);

void displayAll(ListKategori L);
void displayKategori(adrKategori K);
void displaySubKategori(adrSubKategori SK);
void displayBarang(adrBarang B);

void updateBarang(adrBarang &B, int stok, int harga, int kedaluwarsa);
void updateSubKategori(adrSubKategori &SK, string namaSubKategori);
void updateKategori(adrKategori &K, string namaKategori);

void deleteBarang(adrSubKategori &SK, adrBarang &B);
void deleteSubKategori(adrKategori &K, adrSubKategori &SK);
void deleteKategori(ListKategori &L, adrKategori &K);


#endif // MLL_H_INCLUDED
