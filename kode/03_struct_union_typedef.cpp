// ============================================================================
// 03_struct_union_typedef.cpp (Week 9: Struct, Union vs Struct, Typedef)
// Cara compile: g++ -std=c++17 kode/03_struct_union_typedef.cpp -o bin_03
// Cara jalankan: ./bin_03
// ============================================================================

#include <iostream>
#include <string>
using namespace std;

// 1. typedef: membuat alias nama tipe data agar lebih ringkas/deskriptif
typedef double Nilai;
typedef unsigned int Jumlah;

// 2. struct: mengelompokkan beberapa variabel berbeda tipe (memori TERPISAH)
struct Mahasiswa {
    string nama;
    string nrp;
    Nilai ipk; // pakai alias typedef
};

// 3. union: beberapa field BERBAGI 1 lokasi memori yang sama!
// Hanya SATU field yang valid pada satu waktu.
union DataSensor {
    int kodeStatus;
    double suhu;
    char grade;
};

// Function menerima struct (pakai const & agar hemat memori dan tidak terubah)
void cetakMahasiswa(const Mahasiswa &m) {
    cout << m.nrp << " | " << m.nama << " | IPK: " << m.ipk << endl;
}

int main() {
    // --- BAGIAN 1: Struct & Array of Struct ---
    cout << "=== 1. Struct & Array of Struct ===" << endl;
    Jumlah n = 3;
    Mahasiswa kelas[3] = {
        {"Andi", "5003251001", 3.75},
        {"Budi", "5003251002", 3.40},
        {"Citra", "5003251003", 3.92}
    };

    for (Jumlah i = 0; i < n; i++) {
        cetakMahasiswa(kelas[i]);
    }

    // --- BAGIAN 2: Union (berbagi memori) ---
    cout << "\n=== 2. Union vs Struct ===" << endl;
    DataSensor s;
    s.kodeStatus = 200;
    cout << "Isi kodeStatus : " << s.kodeStatus << endl;

    s.suhu = 36.7; // MENIMPA memori kodeStatus!
    cout << "Isi suhu       : " << s.suhu << endl;
    cout << "kodeStatus skrg: " << s.kodeStatus << " (RUSAK/TERTIMPA!)" << endl;

    cout << "\nUkuran sizeof(Mahasiswa)  = " << sizeof(Mahasiswa) << " byte (jumlah semua field)" << endl;
    cout << "Ukuran sizeof(DataSensor) = " << sizeof(DataSensor) << " byte (ukuran field terbesar)" << endl;

    return 0;
}
