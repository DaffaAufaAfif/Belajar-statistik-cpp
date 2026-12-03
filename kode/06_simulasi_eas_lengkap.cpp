// ============================================================================
// 06_simulasi_eas_lengkap.cpp (Week 15: Simulasi EAS Statistika ITS)
// Menggabungkan SEMUA materi EAS:
//   - Struct & Vector (menyimpan dataset dari file)
//   - File Handling: ifstream (baca data_mikrobiom.txt) & ofstream (tulis laporan)
//   - Function & Pass by Reference (modularisasi perhitungan statistik)
//   - Statistika Deskriptif: Mean, Standar Deviasi Sampel, Min, Max, Filter Kelompok
//
// Cara compile : g++ -std=c++17 kode/06_simulasi_eas_lengkap.cpp -o bin_06
// Cara jalankan: ./bin_06
// ============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>     // sqrt(), pow()
#include <iomanip>   // fixed, setprecision, setw
using namespace std;

struct Pasien {
    string id;
    string kelompok;     // "Sehat" atau "Infeksi"
    double bakteriBaik;
    double bakteriJahat;
    double phUsus;
};

struct HasilStatistik {
    int n;
    double mean;
    double stdDev;
    double minVal;
    double maxVal;
};

// 1. Function membaca dataset dari file ke vector<Pasien>
bool bacaData(const string &namaFile, vector<Pasien> &data) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        return false;
    }

    string baris;
    getline(file, baris); // Lewati header

    while (getline(file, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        Pasien p;
        if (ss >> p.id >> p.kelompok >> p.bakteriBaik >> p.bakteriJahat >> p.phUsus) {
            data.push_back(p);
        }
    }
    file.close();
    return true;
}

// 2. Function menghitung statistik deskriptif (Mean, SD sampel, Min, Max)
HasilStatistik hitungStatistik(const vector<double> &nilai) {
    HasilStatistik h = {0, 0.0, 0.0, 0.0, 0.0};
    h.n = static_cast<int>(nilai.size());
    if (h.n == 0) return h;
    // 11.2
    double sum = 0.0;
    h.minVal = nilai[0];
    h.maxVal = nilai[0];

    for (double x : nilai) {
        sum += x;
        if (x < h.minVal) h.minVal = x;
        if (x > h.maxVal) h.maxVal = x;
    }
    h.mean = sum / h.n;

    // Standar deviasi sampel: sqrt( sum((x - mean)^2) / (n - 1) )
    if (h.n > 1) {
        double sumSq = 0.0;
        for (double x : nilai) {
            sumSq += pow(x - h.mean, 2);
        }
        h.stdDev = sqrt(sumSq / (h.n - 1));
    }
    return h;
}

// 3. Function mengambil kolom tertentu berdasarkan filter kelompok ("Semua", "Sehat", "Infeksi")
vector<double> ambilBakteriJahat(const vector<Pasien> &data, const string &filterKelompok) {
    vector<double> hasil;
    for (const Pasien &p : data) {
        if (filterKelompok == "Semua" || p.kelompok == filterKelompok) {
            hasil.push_back(p.bakteriJahat);
        }
    }
    return hasil;
}

// 4. Function menulis laporan ke stream (bisa ke cout ATAU ke ofstream sekaligus!)
// Trik keren: parameter ostream &out bisa menerima cout maupun file ofstream!
void cetakLaporan(ostream &out, const vector<Pasien> &data,
                  const HasilStatistik &stSemua,
                  const HasilStatistik &stSehat,
                  const HasilStatistik &stInfeksi) {
    out << "=========================================================" << endl;
    out << "        LAPORAN ANALISIS MIKROBIOM USUS (SIMULASI EAS)   " << endl;
    out << "=========================================================" << endl;
    out << "Total Pasien Terbaca: " << data.size() << endl << endl;

    out << fixed << setprecision(2);
    out << left << setw(14) << "Kelompok"
        << right << setw(6) << "n"
        << setw(10) << "Mean"
        << setw(10) << "StdDev"
        << setw(10) << "Min"
        << setw(10) << "Max" << endl;
    out << string(60, '-') << endl;

    auto cetakBaris = [&](const string &label, const HasilStatistik &s) {
        out << left << setw(14) << label
            << right << setw(6) << s.n
            << setw(10) << s.mean
            << setw(10) << s.stdDev
            << setw(10) << s.minVal
            << setw(10) << s.maxVal << endl;
    };

    cetakBaris("Semua", stSemua);
    cetakBaris("Sehat", stSehat);
    cetakBaris("Infeksi", stInfeksi);

    out << "\nDaftar Pasien dengan Rasio Bakteri Jahat > 40%:" << endl;
    for (const Pasien &p : data) {
        if (p.bakteriJahat > 40.0) {
            out << " - " << p.id << " (" << p.kelompok
                << ") | Jahat: " << p.bakteriJahat
                << "% | pH: " << p.phUsus << endl;
        }
    }
    out << "=========================================================" << endl;
}

int main() {
    vector<Pasien> dataPasien;
    string fileInput = "data/data_mikrobiom.txt";
    string fileOutput = "hasil_analisis_mikrobiom.txt";

    if (!bacaData(fileInput, dataPasien)) {
        cerr << "ERROR: Gagal membuka " << fileInput << endl;
        return 1;
    }

    HasilStatistik stSemua   = hitungStatistik(ambilBakteriJahat(dataPasien, "Semua"));
    HasilStatistik stSehat   = hitungStatistik(ambilBakteriJahat(dataPasien, "Sehat"));
    HasilStatistik stInfeksi = hitungStatistik(ambilBakteriJahat(dataPasien, "Infeksi"));

    // Cetak ke layar (cout)
    cetakLaporan(cout, dataPasien, stSemua, stSehat, stInfeksi);

    // Tulis laporan yang sama persis ke file output (ofstream)
    ofstream outFile(fileOutput);
    if (!outFile.is_open()) {
        cerr << "ERROR: Gagal menulis ke " << fileOutput << endl;
        return 1;
    }
    cetakLaporan(outFile, dataPasien, stSemua, stSehat, stInfeksi);
    outFile.close();

    cout << "\nLaporan berhasil disimpan ke '" << fileOutput << "'!" << endl;
    return 0;
}
