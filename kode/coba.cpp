#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Penjualan{
    string kode_cabang;
    string kota;
    int jual[6];
    double rata_rata;
    double pertumbuhan;
};
double rata_rata(int sum, int n){
    return sum/n;
}
double pertumbuhan(double awal,  double akhir){
    return (akhir-awal)/awal;
}
int main() {
    string path_to_file = "data/data_penjualan.txt";
    ifstream fileIn(path_to_file);

    if (!fileIn.is_open()) {
        cout << "Gagal membuka file: " << path_to_file << endl;
        return 1;
    }

    // 1. Baca semua item dari file CSV ke vector
    vector<Penjualan> daftar;
    string baris;
    getline(fileIn, baris);
    int n = stoi(baris);
    Penjualan p;
    getline(fileIn, baris);
    while (fileIn>>p.kode_cabang>>p.kota)
    {
        int sum=0;
        for (int i=0;i<6;i++){
            fileIn>>p.jual[i];
            sum +=p.jual[i];
        }
        p.rata_rata = rata_rata(sum,n);
        p.pertumbuhan = pertumbuhan(p.jual[0], p.jual[5]);
        daftar.push_back(p);
    }
    sort(daftar.begin(), daftar.end(), [](const Penjualan& a, const Penjualan& b) {
        if (a.pertumbuhan != b.pertumbuhan) {
            return a.pertumbuhan > b.pertumbuhan; // Higher score comes first
        }
        return a.kode_cabang < b.kode_cabang; // Alphabetical order for ties
    });
    for (auto i: daftar){
        cout<<i.pertumbuhan<<" "<<i.kode_cabang<<" "<<i.kota<<endl;
    }
    
    return 0;
}
