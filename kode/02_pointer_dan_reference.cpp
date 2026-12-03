// ============================================================================
// 02_pointer_dan_reference.cpp (Week 8: Pointer, Pass by Reference, Array)
// Cara compile: g++ -std=c++17 kode/02_pointer_dan_reference.cpp -o bin_02
// Cara jalankan: ./bin_02
// ============================================================================

#include <iostream>
using namespace std;

// Pass by VALUE: hanya mengirim SALINAN -> variabel asli TIDAK berubah
void tambahByValue(int x) {
    x += 10;
}

// Pass by REFERENCE (&): mengirim ALIAS variabel asli -> variabel asli BERUBAH
void tambahByReference(int &x) {
    x += 10;
}

// Pass by POINTER (*): mengirim ALAMAT memori -> ubah nilai via dereference (*p)
void tukarDenganPointer(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function menerima array (otomatis dikirim sebagai pointer ke elemen pertama)
double hitungMeanArray(const double arr[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += arr[i];
    }
    return total / n;
}

// Function yang mengembalikan array menggunakan pointer (alokasi dinamis new[])
// Catatan: pemanggil WAJIB memanggil delete[] setelah selesai dipakai!
int* buatArrayKuadrat(int n) {
    int* hasil = new int[n];
    for (int i = 0; i < n; i++) {
        hasil[i] = (i + 1) * (i + 1);
    }
    return hasil;
}

int main() {
    // --- BAGIAN 1: Dasar Pointer (* dan &) ---
    int angka = 42;
    int *ptr = &angka; // & = address-of (ambil alamat memori variabel)

    cout << "=== 1. Dasar Pointer ===" << endl;
    cout << "Nilai angka        : " << angka << endl;
    cout << "Alamat angka (&)   : " << &angka << endl;
    cout << "Isi ptr (alamat)   : " << ptr << endl;
    cout << "Nilai di *ptr      : " << *ptr << endl; // * = dereference

    *ptr = 99; // Mengubah nilai variabel asli lewat pointer
    cout << "Setelah *ptr = 99, angka = " << angka << endl;

    // --- BAGIAN 2: Pass by Value vs Reference vs Pointer ---
    cout << "\n=== 2. Pass by Value vs Reference ===" << endl;
    int skor = 50;
    tambahByValue(skor);
    cout << "Setelah tambahByValue     : " << skor << " (tetap!)" << endl;

    tambahByReference(skor);
    cout << "Setelah tambahByReference : " << skor << " (berubah!)" << endl;

    int p = 10, q = 25;
    tukarDenganPointer(&p, &q);
    cout << "Setelah tukar(&p, &q)     : p=" << p << ", q=" << q << endl;

    // --- BAGIAN 3: Function & Array ---
    cout << "\n=== 3. Function & Array ===" << endl;
    double data[] = {70.5, 80.0, 85.5, 90.0};
    int n = 4;
    cout << "Mean array = " << hitungMeanArray(data, n) << endl;

    int* kuadrat = buatArrayKuadrat(5);
    cout << "Array kuadrat: ";
    for (int i = 0; i < 5; i++) {
        cout << kuadrat[i] << " ";
    }
    cout << endl;
    delete[] kuadrat; // Bebaskan memori dinamis!

    return 0;
}
