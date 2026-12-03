# Rangkuman Materi EAS — Pemrograman Komputer (C++)

> **Catatan Penting:** Berdasarkan silabus Pemrograman Komputer (B) ITS, bahasa yang digunakan adalah **C++** (bukan C murni), sehingga menggunakan `iostream`, `string`, `vector`, `fstream`, dan `sstream`.
>
> **Format EAS Statistika ITS (referensi EAS 2023/2024 & 2024/2025):**
> - Durasi: **120 menit**, sifat: **Open Cheatsheet A4 2 sisi**.
> - Output yang biasanya dikumpulkan: kode `.cpp`, file hasil analisis `.txt`, dan laporan `.docx`.
> - Pola soal utama: **Baca dataset `.txt`/`.csv` $\rightarrow$ simpan ke `vector<struct>` $\rightarrow$ olah dengan `function` (statistik deskriptif, filter, sorting) $\rightarrow$ tulis laporan ke file `.txt`**.

---

## Peta Materi (Week 7 – Week 15)

| Week | Topik Utama | File Contoh di Folder Ini |
| :--- | :--- | :--- |
| **Week 7** | Function & `void`, Prototype, Variabel Lokal vs Global (`::`) | [`kode/01_function_dan_scope.cpp`](kode/01_function_dan_scope.cpp) |
| **Week 8** | Pointer (`*`, `&`), Pass by Reference (`&`), Function & Array | [`kode/02_pointer_dan_reference.cpp`](kode/02_pointer_dan_reference.cpp) |
| **Week 9** | `struct`, `union`, Union vs Struct, `typedef` | [`kode/03_struct_union_typedef.cpp`](kode/03_struct_union_typedef.cpp) |
| **Week 10** | File Handling Dasar (`<fstream>`: `ifstream`, `ofstream`, `fstream`) | [`kode/04_fstream_dasar.cpp`](kode/04_fstream_dasar.cpp) |
| **Week 11** | `<vector>` + `<sstream>` (`stringstream`) untuk parsing CSV/TXT | [`kode/05_sstream_vector_csv.cpp`](kode/05_sstream_vector_csv.cpp) |
| **Week 12–15** | Integrasi Penuh & Simulasi EAS (Statistika Deskriptif + File I/O) | [`kode/06_simulasi_eas_lengkap.cpp`](kode/06_simulasi_eas_lengkap.cpp) |

---

## 1. Quick Overview: C++ vs Python (Biar Langsung Ingat!)

| Konsep | Python | C++ |
| :--- | :--- | :--- |
| Print & Input | `print(x)` / `input()` | `cout << x << endl;` / `cin >> x;` |
| Tipe data | Dinamis (`x = 5`) | Statis (`int x = 5;`, `double y = 3.14;`, `string s = "hi";`) |
| Function | `def f(a, b): return a+b` | `int f(int a, int b) { return a + b; }` |
| Function tanpa return | `def cetak(s): print(s)` | `void cetak(string s) { cout << s; }` |
| Ubah argumen asli | List/dict mutable; int immutable | **Pass by reference**: `void ubah(int &x)` |
| List dinamis | `arr = []`; `arr.append(x)`; `len(arr)` | `vector<int> arr;`; `arr.push_back(x);`; `arr.size()` |
| Record / Data terstruktur | `dict` atau `@dataclass` | `struct Mahasiswa { string nama; double ipk; };` |
| Baca file | `with open("a.txt", "r") as f:` | `ifstream f("a.txt"); ... f.close();` |
| Tulis file (timpa) | `with open("b.txt", "w") as f:` | `ofstream f("b.txt"); ... f.close();` |
| Tambah isi file (append) | `with open("b.txt", "a") as f:` | `ofstream f("b.txt", ios::app);` |
| Baca 1 baris | `for line in f:` | `while (getline(f, line))` |
| Split CSV koma | `line.split(",")` | `stringstream ss(line); getline(ss, col, ',');` |
| String $\rightarrow$ Angka | `int(s)` / `float(s)` | `stoi(s)` / `stod(s)` (atau `ss >> angka`) |
| Format 2 desimal | `f"{x:.2f}"` | `cout << fixed << setprecision(2) << x;` (`<iomanip>`) |
| Akar & Pangkat | `math.sqrt(x)` / `x ** 2` | `sqrt(x)` / `pow(x, 2)` (`<cmath>`) |

---

## 2. Ringkasan Tiap Materi & Fungsi Penting

### Week 7: Function, `void`, dan Scope
- **Non-void function** mengembalikan nilai sesuai tipe return (`int`, `double`, `string`, `bool`, `struct`, `vector`).
- **`void` function** hanya menjalankan aksi (misal cetak tabel/menu), tidak mengembalikan nilai.
- **Function Prototype**: deklarasi header function di atas `main()`, implementasinya di bawah `main()`.
- **Variabel Lokal vs Global**: jika nama sama, compiler memilih variabel lokal. Pakai **scope resolution operator** `::namaVariabel` untuk mengakses variabel global.

### Week 8: Pointer (`*`, `&`), Pass by Reference, dan Array
- **`&` (Address-of)**: mengambil alamat memori variabel (`int *p = &x;`).
- **`*` (Dereference)**: mengambil/mengubah nilai di alamat yang ditunjuk pointer (`*p = 99;`).
- **Pass by Value** (`void f(int x)`): mengirim salinan; variabel asli aman/tidak berubah.
- **Pass by Reference** (`void f(int &x)`): mengirim alias variabel asli; perubahan di dalam fungsi langsung mengubah variabel asli.
- **Tips EAS**: saat mengirim `vector` atau `struct` besar ke function untuk dibaca saja, gunakan `const vector<T> &data` (cepat tanpa copy, dan aman tidak terubah).
- **Array ke Function**: `void f(double arr[], int n)` — array otomatis dikirim sebagai pointer ke elemen pertama, jadi wajib sertakan ukuran `n`.
- **Return Array dari Function**: pakai alokasi dinamis `int* arr = new int[n];` dan bebaskan dengan `delete[] arr;` (di EAS lebih aman pakai `vector<T>`).

### Week 9: `struct`, `union`, dan `typedef`
- **`struct`**: menggabungkan beberapa variabel beda tipe dalam 1 tipe baru (seperti 1 baris tabel / record). Akses field pakai titik (`.`), misal `m.nama`, `m.ipk`.
  - **Jangan lupa titik koma `;` di akhir blok `struct { ... };`!**
- **`union`**: mirip `struct`, tetapi **semua anggotanya berbagi 1 alamat memori yang sama**. Mengisi anggota baru akan menimpa/merusak nilai anggota lama.
  - Ukuran `struct` $\approx$ jumlah ukuran semua anggota; ukuran `union` = ukuran anggota terbesar.
- **`typedef`**: membuat alias nama tipe data agar kode lebih mudah dibaca.
  ```cpp
  typedef double Nilai;
  typedef unsigned int uint;
  ```

### Week 10: File Handling (`<fstream>`) — *Fokus Utama!*
Library `#include <fstream>` menyediakan 3 kelas:

| Kelas | Kepanjangan | Kegunaan | Operator Utama |
| :--- | :--- | :--- | :--- |
| `ifstream` | Input File Stream | **Membaca** data dari file | `>>` atau `getline()` |
| `ofstream` | Output File Stream | **Menulis** data ke file | `<<` |
| `fstream` | File Stream | Membaca **dan** menulis file | `>>` dan `<<` (perlu mode `ios::in` / `ios::out`) |

**4 Langkah Wajib File Handling:**
1. **Deklarasi & Buka**: `ifstream file("data.txt");` (atau `file.open("data.txt");`).
2. **Cek apakah berhasil dibuka**:
   ```cpp
   if (!file.is_open()) {
       cerr << "Gagal membuka file!" << endl;
       return 1;
   }
   ```
3. **Baca / Tulis data**:
   - Baca per kata/angka (dipisah spasi/tab/newline): `while (file >> a >> b)`
   - Baca per baris penuh (aman untuk teks berspasi): `while (getline(file, baris))`
   - Tulis ke file: `out << "Rata-rata: " << mean << endl;`
4. **Tutup file**: `file.close();`

**Mode Pembukaan File Penting:**
- `ios::out` — menulis (default `ofstream`, menimpa isi lama).
- `ios::app` — *append* (menambahkan di akhir file tanpa menghapus isi lama).
- `ios::in` — membaca (default `ifstream`).

### Week 11: `<vector>` dan `<sstream>` (`stringstream`)
Digunakan saat **jumlah baris file tidak diketahui** dan tiap baris memiliki **banyak kolom** (misal dipisah koma `,` pada CSV atau spasi/tab pada TXT).

- **Fungsi penting `<vector>`**:
  - `vector<Film> data;` — deklarasi list kosong.
  - `data.push_back(item);` — tambah elemen di akhir (seperti `.append()`).
  - `data.size()` — jumlah elemen (seperti `len()`).
  - `data[i]` — akses elemen ke-`i`.
  - `data.empty()` — cek apakah kosong.
- **Fungsi penting `<sstream>`**:
  - `stringstream ss(baris);` — ubah `string` menjadi stream (bisa dipakai seperti `cin`/`cout`).
  - `getline(ss, kolom, ',')` — baca 1 kolom sampai ketemu delimiter koma `,`.
  - `ss >> var` — ekstrak token dipisah spasi dan otomatis konversi ke `int`/`double`.
  - `ss << "Nilai: " << 90;` lalu `ss.str()` — gabung data jadi `string`.
- **Konversi String $\leftrightarrow$ Angka (`<string>`)**:
  - `stoi(str)` $\rightarrow$ `int`
  - `stod(str)` $\rightarrow$ `double`
  - `to_string(angka)` $\rightarrow$ `string`

---

## 3. Template Cheatsheet EAS (Siap Tulis di Kertas A4!)

### A. Template Baca File CSV ke `vector<struct>`
```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct Data {
    string nama;
    double nilai;
};

int main() {
    ifstream file("data.csv");
    if (!file.is_open()) { cerr << "File tidak ketemu!\n"; return 1; }

    vector<Data> list;
    string baris;
    getline(file, baris); // Skip header (hapus baris ini jika file tanpa header)

    while (getline(file, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string strNilai;
        Data d;
        getline(ss, d.nama, ',');
        getline(ss, strNilai, ',');
        d.nilai = stod(strNilai);
        list.push_back(d);
    }
    file.close();
}
```

### B. Template Baca File Dipisah Spasi/Tab (TXT)
```cpp
string baris;
getline(file, baris); // Skip header
while (getline(file, baris)) {
    if (baris.empty()) continue;
    stringstream ss(baris);
    Data d;
    if (ss >> d.nama >> d.nilai) {
        list.push_back(d);
    }
}
```

### C. Template Menulis Output Terformat ke File `.txt`
```cpp
ofstream out("hasil_analisis.txt");
out << fixed << setprecision(2);
out << "Jumlah data : " << n << endl;
out << "Rata-rata   : " << mean << endl;
out << "Std Deviasi : " << sd << endl;
out.close();
```
