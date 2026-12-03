#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct items {
    int ID;
    string name;
    int price;
};

int main() {
    string path_to_file = "data/vending.csv";
    ifstream fileIn(path_to_file);

    if (!fileIn.is_open()) {
        cout << "Gagal membuka file: " << path_to_file << endl;
        return 1;
    }

    // 1. Baca semua item dari file CSV ke vector
    vector<items> daftar;
    string baris;

    while (getline(fileIn, baris)) {
        if (baris.empty()) continue;

        stringstream ss(baris);
        string strID, strPrice;
        items item;

        getline(ss, strID, ',');
        getline(ss, item.name, ',');
        getline(ss, strPrice, ',');

        // Hapus spasi di depan nama (karena di CSV ada "1, apel, 2000")
        if (!item.name.empty() && item.name[0] == ' ') {
            item.name.erase(0, 1);
        }

        item.ID = stoi(strID);
        item.price = stoi(strPrice);
        daftar.push_back(item);
    }
    fileIn.close();

    // 2. Tampilkan menu vending machine
    cout << "=== VENDING MACHINE ===" << endl;
    for (int i = 0; i < (int)daftar.size(); i++) {
        cout << daftar[i].ID << ". " << daftar[i].name
             << " - Rp" << daftar[i].price << endl;
    }

    // 3. Minta user pilih barang dan masukkan uang
    int pilihID, uang;
    cout << "\nPilih ID barang : ";
    cin >> pilihID;

    // Cari barang berdasarkan ID
    int indeks = -1;
    for (int i = 0; i < (int)daftar.size(); i++) {
        if (daftar[i].ID == pilihID) {
            indeks = i;
            break;
        }
    }

    if (indeks == -1) {
        cout << "ID tidak ditemukan!" << endl;
        return 0;
    }

    cout << "Masukkan uang   : Rp";
    cin >> uang;

    // 4. Proses pembayaran
    if (uang < daftar[indeks].price) {
        cout << "Uang kurang! Kurang Rp" << (daftar[indeks].price - uang) << endl;
    } else {
        int kembalian = uang - daftar[indeks].price;
        cout << "Berhasil membeli " << daftar[indeks].name << "!" << endl;
        cout << "Kembalian: Rp" << kembalian << endl;
    }

    return 0;
}
