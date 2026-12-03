// ============================================================================
// 01_function_dan_scope.cpp (Week 7: Function, Void, Variabel Lokal & Global)
// Cara compile: g++ -std=c++17 kode/01_function_dan_scope.cpp -o bin_01
// Cara jalankan: ./bin_01
// ============================================================================

#include <iostream>
#include <string>
using namespace std;
// void -> tidak mengembalikan apa apa

// Variabel GLOBAL: bisa diakses dari semua function di file ini
int nilaiGlobal = 100;

// 1. Deklarasi (Prototype) Function
double hitungRataRata(double a, double b, double c);
void cetakGaris(int panjang);
string tentukanGrade(double nilai);

// 2. Function void (tidak mengembalikan nilai / seperti def tanpa return di Python)
void sapaMahasiswa(string nama) {
    cout << "Halo, " << nama << "! Semangat persiapan EAS!" << endl;
}

// 3. Demonstrasi Variabel Lokal vs Global & Scope Resolution Operator (::)
void demoScope() {
    int nilaiGlobal = 50; // Variabel LOKAL dengan nama sama -> menutupi global!
    cout << "Nilai variabel LOKAL  (nilaiGlobal)   : " << nilaiGlobal << endl;
    cout << "Nilai variabel GLOBAL (::nilaiGlobal) : " << ::nilaiGlobal << endl;
}

int main() {
    cetakGaris(45); // ========================
    sapaMahasiswa("Budi");
    cetakGaris(45);
    // Memanggil function yang mengembalikan nilai (non-void)
    double rata = hitungRataRata(80.0, 90.0, 85.0);
    cout << "Rata-rata nilai : " << rata << endl;
    cout << "Grade           : " << tentukanGrade(rata) << endl;

    cetakGaris(45);
    demoScope();
    cetakGaris(45);

    return 0;
}

// Implementasi (Definisi) Function yang dideklarasikan di atas
double hitungRataRata(double a, double b, double c) {
    return (a + b + c) / 3.0;
}

void cetakGaris(int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << "=";
    }
    cout << endl;
}

string tentukanGrade(double nilai) {
    if (nilai >= 86) return "A";
    else if (nilai >= 76) return "AB";
    else if (nilai >= 66) return "B";
    else if (nilai >= 61) return "BC";
    else if (nilai >= 56) return "C";
    else return "D/E";
}
