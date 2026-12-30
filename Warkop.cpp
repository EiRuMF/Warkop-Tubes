#include "Warkop.h"

void createList(BukuKas &L) {
    L.first = NULL;
}

adrHari createElmHari(string tanggal) {
    adrHari P = new NodeHari;
    P->info.tanggal = tanggal;
    P->info.totalOmzet = 0;
    P->info.jumlahTransaksi = 0;
    P->firstPesanan = NULL;
    P->next = NULL;
    return P;+
}

void insertLastHari(BukuKas &L, adrHari P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrHari Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrHari findHari(BukuKas L, string tanggal) {
    adrHari P = L.first;
    while (P != NULL && P->info.tanggal != tanggal) {
        P = P->next;
    }
    return P;
}

static void dealokasiPesananHari(adrHari P) {
    while (P->firstPesanan != NULL) {
        adrPesanan Q = P->firstPesanan;
        P->firstPesanan = Q->next;
        delete Q;
    }
}

bool deleteHari(BukuKas &L, string tanggal) {
    adrHari P = L.first;
    adrHari prec = NULL;

    while (P != NULL && P->info.tanggal != tanggal) {
        prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }

    if (prec == NULL) {
        L.first = P->next;
    } else {
        prec->next = P->next;
    }
    dealokasiPesananHari(P);
    delete P;
    return true;
}

void dealokasiList(BukuKas &L) {
    while (L.first != NULL) {
        adrHari P = L.first;
        L.first = P->next;
        dealokasiPesananHari(P);
        delete P;
    }
}

void printDaftarHari(BukuKas L) {
    if (L.first == NULL) {
        cout << "Buku kas masih kosong." << endl;
        return;
    }

    cout << "No\tTanggal\t\tTransaksi\tTotal Omzet" << endl;

    int no = 1;
    for (adrHari P = L.first; P != NULL; P = P->next) {
        cout << no << "\t" << P->info.tanggal << "\t"
             << P->info.jumlahTransaksi << "\t\tRp" << P->info.totalOmzet << endl;
        no++;
    }
}

adrPesanan createElmPesanan(string kodeNota, string namaMenu, int qty, int harga) {
    adrPesanan Q = new NodePesanan;
    Q->info.kodeNota = kodeNota;
    Q->info.namaMenu = namaMenu;
    Q->info.qty = qty;
    Q->info.harga = harga;
    Q->info.subtotal = qty * harga;
    Q->next = NULL;
    return Q;
}

// P adalah hari tempat pesanan Q dicatat
void insertLastPesanan(adrHari P, adrPesanan Q) {
    if (P->firstPesanan == NULL) {
        P->firstPesanan = Q;
    } else {
        adrPesanan R = P->firstPesanan;
        while (R->next != NULL) {
            R = R->next;
        }
        R->next = Q;
    }
    P->info.totalOmzet += Q->info.subtotal;
    P->info.jumlahTransaksi++;
}

adrPesanan findPesanan(BukuKas L, string kodeNota) {
    for (adrHari P = L.first; P != NULL; P = P->next) {
        for (adrPesanan Q = P->firstPesanan; Q != NULL; Q = Q->next) {
            if (Q->info.kodeNota == kodeNota) {
                return Q;
            }
        }
    }
    return NULL;
}

static string hurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;   // selisih huruf besar dan kecil di ASCII
        }
    }
    return s;
}

void cariPesanan(BukuKas L, string kataKunci) {
    string kunci = hurufKecil(kataKunci);
    bool ketemu = false;

    for (adrHari P = L.first; P != NULL; P = P->next) {
        for (adrPesanan Q = P->firstPesanan; Q != NULL; Q = Q->next) {
            if (hurufKecil(Q->info.kodeNota) == kunci ||
                hurufKecil(Q->info.namaMenu).find(kunci) != string::npos) {
                cout << "[" << P->info.tanggal << "] " << Q->info.kodeNota << " - "
                     << Q->info.namaMenu << " (" << Q->info.qty << " x Rp"
                     << Q->info.harga << " = Rp" << Q->info.subtotal << ")" << endl;
                ketemu = true;
            }
        }
    }

    if (!ketemu) {
        cout << "Pesanan \"" << kataKunci << "\" tidak ditemukan." << endl;
    }
}

bool deletePesanan(adrHari P, string kodeNota) {
    adrPesanan Q = P->firstPesanan;
    adrPesanan prec = NULL;

    while (Q != NULL && Q->info.kodeNota != kodeNota) {
        prec = Q;
        Q = Q->next;
    }
    if (Q == NULL) {
        return false;
    }

    if (prec == NULL) {
        P->firstPesanan = Q->next;
    } else {
        prec->next = Q->next;
    }
    P->info.totalOmzet -= Q->info.subtotal;
    P->info.jumlahTransaksi--;
    delete Q;
    return true;
}

void printPesananHari(adrHari P) {
    cout << "Tanggal: " << P->info.tanggal << endl;

    if (P->firstPesanan == NULL) {
        cout << "  (belum ada pesanan)" << endl;
    } else {
        // nama menu ditaruh paling kanan supaya kolom tetap rata
        cout << "  Nota\tQty\tHarga\tSubtotal\tMenu" << endl;
        for (adrPesanan Q = P->firstPesanan; Q != NULL; Q = Q->next) {
            cout << "  " << Q->info.kodeNota << "\t" << Q->info.qty << "\t"
                 << Q->info.harga << "\t" << Q->info.subtotal << "\t\t"
                 << Q->info.namaMenu << endl;
        }
    }

    cout << "  Jumlah transaksi : " << P->info.jumlahTransaksi << endl;
    cout << "  Total omzet      : Rp" << P->info.totalOmzet << endl;
}

void printSemuaPembukuan(BukuKas L) {
    if (L.first == NULL) {
        cout << "Buku kas masih kosong." << endl;
        return;
    }

    int omzet = 0;
    int transaksi = 0;
    for (adrHari P = L.first; P != NULL; P = P->next) {
        printPesananHari(P);
        cout << endl;
        omzet += P->info.totalOmzet;
        transaksi += P->info.jumlahTransaksi;
    }

    cout << "Total seluruh transaksi : " << transaksi << endl;
    cout << "Total seluruh omzet     : Rp" << omzet << endl;
}
