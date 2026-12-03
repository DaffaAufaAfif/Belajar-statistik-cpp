# Belajar Statistik C++

Kumpulan rangkuman materi, contoh kode C++, dan dataset latihan untuk belajar pemrograman C++ dan pengolahan data statistik (Week 7 – Week 15).

## Isi Repository

- [`RANGKUMAN_MATERI.md`](RANGKUMAN_MATERI.md) — Ringkasan materi C++ (function, pointer & reference, struct/union, file I/O, parsing CSV/TXT, serta simulasi analisis statistika deskriptif).
- `kode/` — Contoh program C++ dan latihan:
  - [`kode/01_function_dan_scope.cpp`](kode/01_function_dan_scope.cpp) — Function, `void`, prototype, variabel lokal vs global.
  - [`kode/02_pointer_dan_reference.cpp`](kode/02_pointer_dan_reference.cpp) — Pointer (`*`, `&`), pass by reference, function & array.
  - [`kode/03_struct_union_typedef.cpp`](kode/03_struct_union_typedef.cpp) — `struct`, `union`, dan `typedef`.
  - [`kode/04_fstream_dasar.cpp`](kode/04_fstream_dasar.cpp) — File handling dasar (`ifstream`, `ofstream`, `fstream`).
  - [`kode/05_sstream_vector_csv.cpp`](kode/05_sstream_vector_csv.cpp) — Parsing CSV/TXT dengan `<vector>` dan `<sstream>`.
  - [`kode/06_simulasi_eas_lengkap.cpp`](kode/06_simulasi_eas_lengkap.cpp) — Integrasi penuh statistika deskriptif + file I/O.
  - [`kode/coba.cpp`](kode/coba.cpp) & [`kode/test_vending-machine.cpp`](kode/test_vending-machine.cpp) — Latihan tambahan.
- `kode/data/` — Dataset latihan (`.txt` dan `.csv`).

## Cara Compile & Menjalankan

Masuk ke folder `kode/` terlebih dahulu agar path relatif `data/...` terbaca dengan benar:

```bash
cd kode
g++ -std=c++17 06_simulasi_eas_lengkap.cpp -o simulasi_eas
./simulasi_eas
```

Ganti nama file sesuai program yang ingin dijalankan.
