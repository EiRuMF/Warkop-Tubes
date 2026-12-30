#ifndef WARKOP_H_INCLUDED
#define WARKOP_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct NodeHari *adrHari;
typedef struct NodePesanan *adrPesanan;

struct infotypeHari {
    string tanggal;
    int totalOmzet;
    int jumlahTransaksi;
};

struct infotypePesanan {
    string kodeNota;
    string namaMenu;
    int qty;
    int harga;
    int subtotal;
};

struct NodePesanan {
    infotypePesanan info;
    adrPesanan next;
};

struct NodeHari {
    infotypeHari info;
    adrPesanan firstPesanan;
    adrHari next;
};

struct BukuKas {
    adrHari first;
};

void createList(BukuKas &L);
void dealokasiList(BukuKas &L);

// hari
adrHari createElmHari(string tanggal);
void insertLastHari(BukuKas &L, adrHari P);
adrHari findHari(BukuKas L, string tanggal);
bool deleteHari(BukuKas &L, string tanggal);
void printDaftarHari(BukuKas L);

// pesanan
adrPesanan createElmPesanan(string kodeNota, string namaMenu, int qty, int harga);
void insertLastPesanan(adrHari P, adrPesanan Q);
adrPesanan findPesanan(BukuKas L, string kodeNota);
void cariPesanan(BukuKas L, string kataKunci);
bool deletePesanan(adrHari P, string kodeNota);
void printPesananHari(adrHari P);

void printSemuaPembukuan(BukuKas L);

#endif // WARKOP_H_INCLUDED
