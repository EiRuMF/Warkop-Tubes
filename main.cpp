#include <cstdlib>
#include "Warkop.h"

string inputTeks(string pesan) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin, s)) exit(0);
        if (!s.empty()) return s;
        cout << "Tidak boleh kosong." << endl;
    }
}

int inputAngka(string pesan) {
    while (true) {
        string s = inputTeks(pesan);
        if (s.length() < 9 && s.find_first_not_of("0123456789") == string::npos) {
            return atoi(s.c_str());
        }
        cout << "Input harus berupa angka." << endl;
    }
}

// menampilkan daftar hari lalu meminta salah satunya
adrHari pilihHari(BukuKas L) {
    if (L.first == NULL) {
        cout << "Belum ada tanggal. Tambah tanggal dulu (menu 1)." << endl;
        return NULL;
    }
    printDaftarHari(L);
    cout << endl;

    string tanggal = inputTeks("Tanggal: ");
    adrHari P = findHari(L, tanggal);
    if (P == NULL) {
        cout << "Tanggal " << tanggal << " tidak ditemukan." << endl;
    }
    return P;
}

void menuTambahHari(BukuKas &L) {
    string tanggal = inputTeks("Tanggal (dd-mm-yyyy): ");
    if (findHari(L, tanggal) != NULL) {
        cout << "Tanggal " << tanggal << " sudah ada." << endl;
    } else {
        insertLastHari(L, createElmHari(tanggal));
        cout << "Tanggal berhasil ditambahkan." << endl;
    }
}

void menuTambahPesanan(BukuKas L) {
    adrHari P = pilihHari(L);
    if (P == NULL) return;

    string kode = inputTeks("Kode nota: ");
    if (findPesanan(L, kode) != NULL) {
        cout << "Kode nota " << kode << " sudah dipakai." << endl;
        return;
    }
    string menu = inputTeks("Nama menu: ");
    int qty = inputAngka("Jumlah (qty): ");
    int harga = inputAngka("Harga satuan: ");

    // dibatasi supaya subtotal tidak melebihi kapasitas int
    if (qty < 1 || qty > 1000 || harga < 1 || harga > 1000000) {
        cout << "Qty harus 1-1000 dan harga 1-1000000." << endl;
        return;
    }
    insertLastPesanan(P, createElmPesanan(kode, menu, qty, harga));
    cout << "Pesanan dicatat. Subtotal: Rp" << qty * harga << endl;
}

void menuHapusPesanan(BukuKas L) {
    adrHari P = pilihHari(L);
    if (P == NULL) return;

    cout << endl;
    printPesananHari(P);
    cout << endl;

    if (deletePesanan(P, inputTeks("Kode nota yang dihapus: "))) {
        cout << "Pesanan berhasil dihapus." << endl;
    } else {
        cout << "Kode nota tidak ada di tanggal tersebut." << endl;
    }
}

void menuHapusHari(BukuKas &L) {
    adrHari P = pilihHari(L);
    if (P == NULL) return;

    string yakin = inputTeks("Semua pesanan di tanggal itu ikut terhapus. Yakin? (y/n): ");
    if (yakin == "y" || yakin == "Y") {
        deleteHari(L, P->info.tanggal);
        cout << "Tanggal berhasil dihapus." << endl;
    } else {
        cout << "Dibatalkan." << endl;
    }
}

void isiDataContoh(BukuKas &L) {
    string tanggal[7] = {"01-12-2026", "01-12-2026", "02-12-2026", "02-12-2026",
                         "03-12-2026", "03-12-2026", "03-12-2026"};
    string kode[7] = {"N001", "N002", "N003", "N004", "N005", "N006", "N007"};
    string menu[7] = {"Kopi Hitam", "Indomie Goreng Telur", "Kopi Susu", "Pisang Bakar",
                      "Teh Manis", "Gorengan", "Kopi Hitam"};
    int qty[7] = {2, 1, 3, 2, 4, 10, 1};
    int harga[7] = {5000, 12000, 7000, 10000, 4000, 1500, 5000};

    int masuk = 0;
    for (int i = 0; i < 7; i++) {
        adrHari P = findHari(L, tanggal[i]);
        if (P == NULL) {
            P = createElmHari(tanggal[i]);
            insertLastHari(L, P);
        }
        if (findPesanan(L, kode[i]) == NULL) {
            insertLastPesanan(P, createElmPesanan(kode[i], menu[i], qty[i], harga[i]));
            masuk++;
        }
    }
    cout << "Data contoh dimuat (" << masuk << " pesanan baru)." << endl;
}

void tampilMenu() {
    cout << endl;
    cout << "=== PEMBUKUAN WARKOP ===" << endl;
    cout << "1. Tambah tanggal" << endl;
    cout << "2. Tambah pesanan" << endl;
    cout << "3. Lihat daftar tanggal dan omzet" << endl;
    cout << "4. Lihat pesanan per tanggal" << endl;
    cout << "5. Lihat semua pembukuan" << endl;
    cout << "6. Cari tanggal" << endl;
    cout << "7. Cari pesanan (kode nota / menu)" << endl;
    cout << "8. Hapus pesanan" << endl;
    cout << "9. Hapus tanggal" << endl;
    cout << "10. Isi data contoh" << endl;
    cout << "0. Keluar" << endl;
}

int main() {
    BukuKas L;
    createList(L);
    int pilih;

    do {
        tampilMenu();
        pilih = inputAngka("Pilih menu: ");
        cout << endl;

        switch (pilih) {
        case 1:
            menuTambahHari(L);
            break;
        case 2:
            menuTambahPesanan(L);
            break;
        case 3:
            printDaftarHari(L);
            break;
        case 4: {
            adrHari P = pilihHari(L);
            if (P != NULL) {
                cout << endl;
                printPesananHari(P);
            }
            break;
        }
        case 5:
            printSemuaPembukuan(L);
            break;
        case 6: {
            string tanggal = inputTeks("Tanggal yang dicari: ");
            adrHari P = findHari(L, tanggal);
            if (P == NULL) {
                cout << "Tanggal " << tanggal << " tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: " << P->info.tanggal << " | "
                     << P->info.jumlahTransaksi << " transaksi | omzet Rp"
                     << P->info.totalOmzet << endl;
            }
            break;
        }
        case 7:
            cariPesanan(L, inputTeks("Kode nota / nama menu: "));
            break;
        case 8:
            menuHapusPesanan(L);
            break;
        case 9:
            menuHapusHari(L);
            break;
        case 10:
            isiDataContoh(L);
            break;
        case 0:
            cout << "Terima kasih." << endl;
            break;
        default:
            cout << "Menu tidak tersedia." << endl;
        }

        if (pilih != 0) {
            string enter;
            cout << endl << "Tekan Enter untuk lanjut...";
            getline(cin, enter);
        }
    } while (pilih != 0);

    dealokasiList(L);
    return 0;
}
