// ============================================================================
// 04_fstream_dasar.cpp (Week 10: File Handling Dasar dengan <fstream>)
// Jalankan dari folder kode/ agar path "data/nilai_mahasiswa.txt" terbaca!
// Cara compile : g++ -std=c++17 kode/04_fstream_dasar.cpp -o bin_04
// Cara jalankan: ./bin_04
// ============================================================================

#include <iostream>
#include <fstream>   // WAJIB untuk ifstream, ofstream, fstream
#include <iomanip>   // Untuk setprecision, fixed
#include <string>
using namespace std;

int main() {
    // ------------------------------------------------------------------------
    // BAGIAN 1: Membaca file dengan ifstream (Input File Stream)
    // Pola: buka -> cek is_open() -> baca dengan while -> close()
    // ------------------------------------------------------------------------
    ifstream fileIn;
    fileIn.open("data/nilai_mahasiswa.txt");

    // WAJIB dicek! Kesalahan paling sering: file tidak ketemu / salah path
    if (!fileIn.is_open()) {
        cerr << "ERROR: Gagal membuka 'data/nilai_mahasiswa.txt'!" << endl;
        cerr << "Pastikan program dijalankan dari folder root (1.o/)." << endl;
        return 1;
    }

    cout << "=== 1. Membaca per token (operator >>) ===" << endl;
    string nama;
    double nilai;
    double total = 0.0;
    int jumlah = 0;
    // Loop berhenti otomatis ketika mencapai akhir file (EOF)
    while (fileIn >> nama >> nilai) {
        cout << "Nama: " << setw(8) << left << nama << " | Nilai: " << nilai << endl;
        total += nilai;
        jumlah++;
    }
    fileIn.close(); // Jangan lupa tutup file!

    double rataRata = (jumlah > 0) ? (total / jumlah) : 0.0;
    cout << fixed << setprecision(2);
    cout << "Total data: " << jumlah << " | Rata-rata: " << rataRata << endl;

    // ------------------------------------------------------------------------
    // BAGIAN 2: Membaca per baris penuh dengan getline()
    // Penting jika satu baris mengandung SPASI (misal nama lengkap / kalimat)
    // ------------------------------------------------------------------------
    cout << "\n=== 2. Membaca per baris (getline) ===" << endl;
    ifstream fileBaris("data/nilai_mahasiswa.txt");
    string baris;
    int nomorBaris = 1;
    while (getline(fileBaris, baris)) {
        cout << "Baris " << nomorBaris++ << ": " << baris << endl;
    }
    fileBaris.close();

    // ------------------------------------------------------------------------
    // BAGIAN 3: Menulis file baru dengan ofstream (Output File Stream)
    // Default mode: menimpa (overwrite) jika file sudah ada
    // ------------------------------------------------------------------------
    ofstream fileOut("output_ringkasan.txt");
    if (!fileOut.is_open()) {
        cerr << "ERROR: Gagal membuat file output_ringkasan.txt!" << endl;
        return 1;
    }

    fileOut << "=== RINGKASAN NILAI MAHASISWA ===" << endl;
    fileOut << fixed << setprecision(2);
    fileOut << "Jumlah Mahasiswa : " << jumlah << endl;
    fileOut << "Rata-rata Nilai  : " << rataRata << endl;
    fileOut.close();

    // ------------------------------------------------------------------------
    // BAGIAN 4: Menambah teks di akhir file (Append Mode: ios::app)
    // ------------------------------------------------------------------------
    ofstream fileAppend("output_ringkasan.txt", ios::app);
    fileAppend << "Catatan          : Ditambahkan dengan mode ios::app" << endl;
    fileAppend.close();

    cout << "\nBerhasil menulis hasil ke 'output_ringkasan.txt'!" << endl;
    return 0;
}
