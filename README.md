# Vehicle Rental Management MLL

**Vehicle Rental Management** adalah aplikasi berbasis C++ untuk mengelola data kendaraan dan transaksi penyewaan menggunakan konsep **Multi Linked List (MLL)**.

Proyek ini dibuat untuk memenuhi tugas mata kuliah Struktur Data sekaligus menerapkan konsep Parent List dan Child List dalam pengelolaan data yang saling berhubungan.

## Deskripsi Proyek

Aplikasi ini merupakan program berbasis Command Line Interface (CLI) yang digunakan untuk mengelola penyewaan kendaraan.

Struktur data yang digunakan adalah Multi Linked List, dengan pembagian:

- **Parent:** Data kendaraan (*Vehicle*).
- **Child:** Data transaksi penyewaan (*Rental*).

Setiap kendaraan dapat memiliki beberapa transaksi penyewaan yang terhubung melalui Child List.

## Fitur Program

Program memiliki 12 fitur utama:

| No. | Fitur | Deskripsi |
|---|---|---|
| 1 | Tambah Kendaraan | Menambahkan data kendaraan baru. |
| 2 | Tampilkan Kendaraan | Menampilkan seluruh data kendaraan. |
| 3 | Cari Kendaraan | Mencari kendaraan berdasarkan ID. |
| 4 | Hapus Kendaraan | Menghapus data kendaraan. |
| 5 | Tambah Transaksi | Menambahkan transaksi penyewaan kendaraan. |
| 6 | Riwayat Penyewaan | Menampilkan riwayat penyewaan kendaraan. |
| 7 | Cari Transaksi | Mencari transaksi penyewaan. |
| 8 | Hapus Transaksi | Menghapus transaksi penyewaan. |
| 9 | Ubah Status | Memperbarui status transaksi penyewaan. |
| 10 | Kendaraan Tersedia | Menampilkan kendaraan yang tersedia. |
| 11 | Tampilkan Seluruh MLL | Menampilkan seluruh data kendaraan beserta riwayat penyewaannya. |
| 12 | Statistik dan Pendapatan | Menampilkan statistik penyewaan dan total pendapatan. |

## Struktur Data Multi Linked List

Hubungan Parent List dan Child List pada program:

```text
ListVehicle
    |
    v
+------------------+
|    Vehicle 1     | -----> Vehicle 2 -----> NULL
|------------------|
| idKendaraan      |
| merek            |
| model            |
| nomorPolisi      |
| tarifPerHari     |
| status           |
| firstRental      |
+--------|---------+
         |
         v
    +-----------+
    | Rental 1  |
    +-----|-----+
          |
          v
    +-----------+
    | Rental 2  |
    +-----|-----+
          |
          v
         NULL
```

**Penjelasan:**
- `ListVehicle` merupakan list utama yang menyimpan kumpulan kendaraan.
- Setiap node `Vehicle` memiliki pointer `firstRental`.
- `firstRental` menunjuk ke awal daftar transaksi penyewaan kendaraan tersebut.
- Setiap node `Rental` terhubung melalui pointer `next`.

Dengan struktur ini, satu kendaraan dapat memiliki banyak transaksi penyewaan.

## Teknologi dan Tools

- **Programming Language:** C++
- **Data Structure:** Multi Linked List
- **IDE:** Code::Blocks
- **Compiler:** GNU GCC / G++
- **C++ Standard:** C++17
- **Version Control:** Git dan GitHub

## Struktur Repository

```text
Vehicle-Rent-Management/
│
├── bin/
│   └── Debug/
│
├── obj/
│   └── Debug/
│
├── VehicleRentManagement.cbp
├── VehicleRentManagement.cpp
├── VehicleRentManagement.h
├── main.cpp
├── .gitignore
└── README.md
```

### Penjelasan File

| File / Folder | Fungsi |
|---|---|
| `VehicleRentManagement.cbp` | File project untuk membuka aplikasi melalui Code::Blocks. |
| `VehicleRentManagement.cpp` | Implementasi fungsi-fungsi pengelolaan Multi Linked List. |
| `VehicleRentManagement.h` | Deklarasi struktur data, tipe data, dan prototype fungsi. |
| `main.cpp` | Program utama yang berisi menu dan interaksi pengguna. |
| `bin/` | Folder hasil build program. |
| `obj/` | Folder object file hasil kompilasi. |
| `.gitignore` | Mengatur file yang tidak perlu dimasukkan ke Git. |
| `README.md` | Dokumentasi proyek. |

## Cara Menjalankan Program

### A. Menggunakan Code::Blocks

1. Clone repository:

   ```bash
   git clone https://github.com/Franzz07/Vehicle-Rent-Management.git
   ```

2. Buka folder `Vehicle-Rent-Management`.
3. Jalankan Code::Blocks.
4. Pilih **File → Open**.
5. Pilih file `VehicleRentManagement.cbp`.
6. Klik **Build and Run** atau tekan `F9`.

### B. Menggunakan Terminal / WSL

Pastikan compiler G++ sudah terpasang.

1. Clone repository:

   ```bash
   git clone https://github.com/Franzz07/Vehicle-Rent-Management.git
   ```

2. Masuk ke folder project:

   ```bash
   cd Vehicle-Rent-Management
   ```

3. Compile program:

   ```bash
   g++ -std=c++17 main.cpp VehicleRentManagement.cpp -o vehicle_rental
   ```

4. Jalankan program:

   ```bash
   ./vehicle_rental
   ```

## Pengurutan Data (Sorting)

Pada fitur nomor 11, riwayat transaksi penyewaan diurutkan berdasarkan nama penyewa secara ascending (A–Z).

Pengurutan menggunakan fungsi `stable_sort()` dari library `<algorithm>`.

Library pendukung:
- `<algorithm>` untuk fungsi sorting dan perbandingan.
- `<vector>` untuk menampung sementara alamat node Rental.
- `<cctype>` untuk membantu perbandingan karakter tanpa membedakan huruf besar dan kecil.

Proses sorting dilakukan pada vector sementara sehingga urutan asli node pada Linked List tidak berubah.

## Tujuan Pembelajaran

Proyek ini bertujuan untuk menerapkan dan memahami:

- Konsep Multi Linked List.
- Hubungan Parent List dan Child List.
- Penggunaan pointer dan alokasi memori dinamis.
- Operasi insert, delete, search, dan traversal.
- Pengelolaan data kendaraan dan transaksi penyewaan.
- Penerapan algoritma sorting menggunakan STL C++.


*Proyek ini dibuat untuk keperluan pembelajaran dan tugas perkuliahan.*
