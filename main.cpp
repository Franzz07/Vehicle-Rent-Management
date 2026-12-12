#include "VehicleRentManagement.h"
#include <iostream>

int main() {
    ListVehicle daftarKendaraan;
    createList(daftarKendaraan);

    int pilihan;

    do {
        cout << "\n========== VEHICLE RENTAL MANAGEMENT ==========\n";
        cout << "1.  Tambah kendaraan\n";
        cout << "2.  Tampilkan kendaraan\n";
        cout << "3.  Cari kendaraan\n";
        cout << "4.  Hapus kendaraan\n";
        cout << "5.  Tambah transaksi penyewaan\n";
        cout << "6.  Tampilkan riwayat penyewaan\n";
        cout << "7.  Cari transaksi penyewaan\n";
        cout << "8.  Hapus transaksi penyewaan\n";
        cout << "9.  Ubah status transaksi\n";
        cout << "10. Tampilkan kendaraan tersedia\n";
        cout << "11. Tampilkan seluruh data MLL\n";
        cout << "12. Tampilkan statistik dan pendapatan\n";
        cout << "0.  Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        string id, merek, model, plat;
        string idSewa, nama, tanggal;
        adrVehicle vehicle;
        adrRental rental;
        int durasi;

        switch (pilihan) {
            case 1: {
                cout << "ID kendaraan: "; cin >> id;

                cout << "Merek: "; cin >> merek;

                cout << "Model: "; cin >> model;

                cout << "Nomor polisi: "; cin >> plat;

                double tarif;
                cout << "Tarif sewa per hari (Rp): "; cin >> tarif;

                adrVehicle kendaraanBaru =
                    createParent(id, merek, model, plat, tarif);
                insertParent(daftarKendaraan, kendaraanBaru);

                break;
            }

            case 2:
                printParent(daftarKendaraan);
                break;

            case 3: {
                cout << "ID kendaraan yang dicari: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);

                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                } else {
                    cout << "Kendaraan ditemukan:\n";
                    cout << "Merek       : " << vehicle->merek << '\n';
                    cout << "Model       : " << vehicle->model << '\n';
                    cout << "Nomor polisi: " << vehicle->nomorPolisi << '\n';
                    cout << "Tarif/hari  : Rp " << vehicle->tarifPerHari << '\n';
                    cout << "Status      : " << vehicle->status << '\n';
                }
                break;
            }

            case 4:
                cout << "ID kendaraan yang dihapus: "; cin >> id;

                if (deleteParent(daftarKendaraan, id)) {
                    cout << "Kendaraan berhasil dihapus.\n";
                } else {
                    cout << "Kendaraan tidak ditemukan.\n";
                }
                break;

            case 5: {
                cout << "ID kendaraan yang disewa: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);

                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                    break;
                }

                if (vehicle->status == "Disewa") {
                    cout << "Kendaraan sedang disewa.\n";
                    break;
                }

                cout << "ID penyewaan: "; cin >> idSewa;

                cout << "Nama penyewa (tanpa spasi): "; cin >> nama;

                cout << "Tanggal mulai (contoh: 28-11-2026): "; cin >> tanggal;

                cout << "Durasi (hari): "; cin >> durasi;

                adrRental transaksiBaru =
                    createChild(idSewa, nama, tanggal, durasi,
                                vehicle->tarifPerHari);
                insertChild(vehicle, transaksiBaru);

                cout << "Transaksi penyewaan berhasil ditambahkan.\n";
                break;
            }

            case 6:
                cout << "ID kendaraan: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);
                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                } else {
                    printChild(vehicle);
                }
                break;

            case 7: {
                cout << "ID kendaraan: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);

                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                    break;
                }

                cout << "ID penyewaan: "; cin >> idSewa;

                rental = findChild(vehicle, idSewa);

                if (rental == nullptr) {
                    cout << "Transaksi tidak ditemukan.\n";
                } else {
                    cout << "Nama penyewa: " << rental->namaPenyewa << '\n';
                    cout << "Tanggal     : " << rental->tanggalMulai << '\n';
                    cout << "Durasi      : " << rental->durasiHari << " hari\n";
                    cout << "Biaya       : Rp " << rental->biayaSewa << '\n';
                    cout << "Status      : " << rental->status << '\n';
                }
                break;
            }

            case 8: {
                cout << "ID kendaraan: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);

                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                    break;
                }

                cout << "ID penyewaan yang dihapus: "; cin >> idSewa;

                if (deleteChild(vehicle, idSewa)) {
                    cout << "Transaksi berhasil dihapus.\n";
                } else {
                    cout << "Transaksi tidak ditemukan.\n";
                }
                break;
            }

            case 9: {
                cout << "ID kendaraan: "; cin >> id;

                vehicle = findParent(daftarKendaraan, id);

                if (vehicle == nullptr) {
                    cout << "Kendaraan tidak ditemukan.\n";
                    break;
                }

                cout << "ID penyewaan: "; cin >> idSewa;

                int pilihanStatus;
                cout << "1. Selesai\n";
                cout << "2. Dibatalkan\n";
                cout << "Pilih status: "; cin >> pilihanStatus;

                string statusBaru;
                if (pilihanStatus == 1) {
                    statusBaru = "Selesai";
                } else {
                    statusBaru = "Dibatalkan";
                }

                if (updateChildStatus(vehicle, idSewa, statusBaru)) {
                    cout << "Status transaksi berhasil diperbarui.\n";
                } else {
                    cout << "Transaksi tidak ditemukan atau status tidak dapat diubah.\n";
                }
                break;
            }

            case 10:
                printAvailableVehicles(daftarKendaraan);
                break;

            case 11:
                printAll(daftarKendaraan);
                break;

            case 12:
                printStatistics(daftarKendaraan);
                break;

            case 0:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia.\n";
        }

    } while (pilihan != 0);

    clearAll(daftarKendaraan);

    return 0;
}
