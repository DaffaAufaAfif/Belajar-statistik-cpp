// ============================================================================
// 05_sstream_vector_csv.cpp (Week 11: <fstream> + <sstream> + <vector> + struct)
// Membaca file CSV dengan pemisah koma (,) dan jumlah baris yang tidak pasti!
// Jalankan dari folder 1.o/
// Cara compile : g++ -std=c++17 kode/05_sstream_vector_csv.cpp -o bin_05
// Cara jalankan: ./bin_05
// ============================================================================

#include <iostream>
#include <fstream>
#include <sstream>   // WAJIB untuk stringstream (parsing CSV & konversi tipe)
#include <vector>    // WAJIB untuk array dinamis (mirip list di Python)
#include <string>
#include <iomanip>
using namespace std;

struct Film {
    string judul;
    string genre;
    int tahun;
    double rating;
    int durasi;
};

int main() {
    ifstream file("data/data_film.csv");
    if (!file.is_open()) {
        cerr << "ERROR: Gagal membuka 'data/data_film.csv'!" << endl;
        return 1;
    }
    vector<Film> daftarFilm;
    string baris;

    // 1. Lewati baris pertama (HEADER: Judul,Genre,Tahun,Rating,Durasi_Menit)
    getline(file, baris);

    // 2. Baca setiap baris data sampai akhir file
    while (getline(file, baris)) {
        if (baris.empty()) continue; // Abaikan baris kosong

        // Masukkan 1 baris ke stringstream agar bisa dipecah per koma
        stringstream ss(baris);
        string strTahun, strRating, strDurasi;
        Film f;

        // getline(ss, variabel, ',') membaca sampai ketemu koma!
        getline(ss, f.judul, ',');
        getline(ss, f.genre, ',');
        getline(ss, strTahun, ',');
        getline(ss, strRating, ',');
        getline(ss, strDurasi, ',');

        // Konversi string -> int / double (bisa pakai stoi/stod atau stringstream)
        f.tahun  = stoi(strTahun);
        f.rating = stod(strRating);
        f.durasi = stoi(strDurasi);

        // Tambahkan struct ke vector (seperti list.append() di Python)
        daftarFilm.push_back(f);
    }
    file.close();

    // 3. Tampilkan isi vector<Film>
    cout << "Berhasil membaca " << daftarFilm.size() << " film dari CSV:\n\n";
    cout << left << setw(20) << "Judul"
         << setw(10) << "Genre"
         << setw(8)  << "Tahun"
         << setw(8)  << "Rating"
         << "Durasi" << endl;
    cout << string(55, '-') << endl;
    for (size_t i = 0; i < daftarFilm.size(); i++) {
        cout << left << setw(20) << daftarFilm[i].judul
             << setw(10) << daftarFilm[i].genre
             << setw(8)  << daftarFilm[i].tahun
             << setw(8)  << fixed << setprecision(1) << daftarFilm[i].rating
             << daftarFilm[i].durasi << " mnt" << endl;
    }

    // 4. Contoh filter: tampilkan film Sci-Fi dengan rating >= 8.5
    cout << "\nFilm Sci-Fi dengan rating >= 8.5:" << endl;
    for (const Film &f : daftarFilm) { // range-based for (seperti 'for f in list:')
        if (f.genre == "Sci-Fi" && f.rating >= 8.5) {
            cout << "- " << f.judul << " (" << f.tahun << ") -> " << f.rating << endl;
        }
    }

    return 0;
}
