#include "VehicleRentManagement.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <cctype>

void createList(ListVehicle& L) {
    L.first = nullptr;
}

adrVehicle createParent(string id, string merek, string model, string nomorPolisi, double tarifPerHari) {
    if (tarifPerHari <= 0) return nullptr;

    adrVehicle P = new Vehicle;
    P->idKendaraan = id;
    P->merek = merek;
    P->model = model;
    P->nomorPolisi = nomorPolisi;
    P->tarifPerHari = tarifPerHari;
    P->status = "Tersedia";
    P->next = nullptr;
    P->firstRental = nullptr;
    return P;
}

void insertParent(ListVehicle& L, adrVehicle P) {
    if (P == nullptr) {
        cout << "Data kendaraan tidak valid.\n";
        return;
    }
    if (findParent(L, P->idKendaraan) != nullptr) {
        cout << "ID kendaraan sudah terdaftar.\n";
        delete P;
        return;
    }

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrVehicle current = L.first;
        while (current->next != nullptr) current = current->next;
        current->next = P;
    }
    cout << "Kendaraan berhasil ditambahkan.\n";
}

adrVehicle findParent(ListVehicle& L, string id) {
    adrVehicle current = L.first;
    while (current != nullptr) {
        if (current->idKendaraan == id) return current;
        current = current->next;
    }
    return nullptr;
}

bool deleteParent(ListVehicle& L, string id) {
    adrVehicle current = L.first;
    adrVehicle previous = nullptr;
    while (current != nullptr && current->idKendaraan != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    adrRental rental = current->firstRental;
    while (rental != nullptr) {
        adrRental temp = rental;
        rental = rental->next;
        delete temp;
    }

    if (previous == nullptr) L.first = current->next;
    else previous->next = current->next;
    delete current;
    return true;
}

void printParent(const ListVehicle& L) {
    if (L.first == nullptr) {
        cout << "Belum ada data kendaraan.\n";
        return;
    }

    cout << "\n================ DAFTAR KENDARAAN ================\n";
    adrVehicle current = L.first;
    while (current != nullptr) {
        cout << "ID             : " << current->idKendaraan << '\n'
             << "Merek/Model    : " << current->merek << " " << current->model << '\n'
             << "Nomor Polisi   : " << current->nomorPolisi << '\n'
             << "Tarif per hari : Rp " << fixed << setprecision(0)
             << current->tarifPerHari << '\n'
             << "Status         : " << current->status << '\n'
             << "--------------------------------------------------\n";
        current = current->next;
    }
}

adrRental createChild(string idSewa, string namaPenyewa, string tanggalMulai, int durasiHari, double tarifPerHari) {
    if (durasiHari <= 0 || tarifPerHari <= 0) return nullptr;

    adrRental C = new Rental;
    C->idSewa = idSewa;
    C->namaPenyewa = namaPenyewa;
    C->tanggalMulai = tanggalMulai;
    C->durasiHari = durasiHari;
    C->biayaSewa = durasiHari * tarifPerHari;
    C->status = "Berjalan";
    C->next = nullptr;
    return C;
}

adrRental findChild(adrVehicle parent, string idSewa) {
    if (parent == nullptr) return nullptr;
    adrRental current = parent->firstRental;
    while (current != nullptr) {
        if (current->idSewa == idSewa) return current;
        current = current->next;
    }
    return nullptr;
}

void updateVehicleStatus(adrVehicle parent) {
    if (parent == nullptr) return;
    bool adaRentalAktif = false;
    adrRental current = parent->firstRental;
    while (current != nullptr) {
        if (current->status == "Berjalan") {
            adaRentalAktif = true;
            break;
        }
        current = current->next;
    }
    parent->status = adaRentalAktif ? "Disewa" : "Tersedia";
}

void insertChild(adrVehicle parent, adrRental child) {
    if (parent == nullptr || child == nullptr) {
        cout << "Kendaraan atau data penyewaan tidak valid.\n";
        delete child;
        return;
    }
    if (parent->status == "Disewa") {
        cout << "Kendaraan sedang disewa dan belum tersedia.\n";
        delete child;
        return;
    }
    if (findChild(parent, child->idSewa) != nullptr) {
        cout << "ID penyewaan sudah ada pada kendaraan ini.\n";
        delete child;
        return;
    }

    if (parent->firstRental == nullptr) parent->firstRental = child;
    else {
        adrRental current = parent->firstRental;
        while (current->next != nullptr) current = current->next;
        current->next = child;
    }
    updateVehicleStatus(parent);
    cout << "Penyewaan berhasil ditambahkan.\n"
         << "Estimasi biaya: Rp " << fixed << setprecision(0)
         << child->biayaSewa << '\n';
}

bool deleteChild(adrVehicle parent, string idSewa) {
    if (parent == nullptr) return false;
    adrRental current = parent->firstRental;
    adrRental previous = nullptr;
    while (current != nullptr && current->idSewa != idSewa) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    if (previous == nullptr) parent->firstRental = current->next;
    else previous->next = current->next;
    delete current;
    updateVehicleStatus(parent);
    return true;
}

bool updateChildStatus(adrVehicle parent, string idSewa, string statusBaru) {
    if (parent == nullptr) return false;
    if (statusBaru != "Selesai" && statusBaru != "Dibatalkan") return false;

    adrRental rental = findChild(parent, idSewa);
    if (rental == nullptr || rental->status != "Berjalan") return false;

    rental->status = statusBaru;
    updateVehicleStatus(parent);
    return true;
}

void printChild(adrVehicle parent) {
    if (parent == nullptr) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }
    cout << "\nRiwayat rental " << parent->idKendaraan << " - "
         << parent->merek << " " << parent->model << '\n';
    if (parent->firstRental == nullptr) {
        cout << "Belum memiliki riwayat penyewaan.\n";
        return;
    }

    adrRental current = parent->firstRental;
    while (current != nullptr) {
        cout << "ID Sewa       : " << current->idSewa << '\n'
             << "Penyewa       : " << current->namaPenyewa << '\n'
             << "Tanggal Mulai : " << current->tanggalMulai << '\n'
             << "Durasi        : " << current->durasiHari << " hari\n"
             << "Biaya         : Rp " << fixed << setprecision(0)
             << current->biayaSewa << '\n'
             << "Status        : " << current->status << '\n'
             << "------------------------------------------\n";
        current = current->next;
    }
}

void printAvailableVehicles(const ListVehicle& L) {
    adrVehicle current = L.first;
    bool ditemukan = false;
    cout << "\n=========== KENDARAAN TERSEDIA ===========\n";
    while (current != nullptr) {
        if (current->status == "Tersedia") {
            ditemukan = true;
            cout << current->idKendaraan << " | " << current->merek << " "
                 << current->model << " | " << current->nomorPolisi
                 << " | Rp " << fixed << setprecision(0)
                 << current->tarifPerHari << "/hari\n";
        }
        current = current->next;
    }
    if (!ditemukan) cout << "Tidak ada kendaraan yang tersedia.\n";
}

int countChild(adrVehicle parent) {
    if (parent == nullptr) return 0;
    int total = 0;
    adrRental current = parent->firstRental;
    while (current != nullptr) {
        ++total;
        current = current->next;
    }
    return total;
}

int countAllRentals(const ListVehicle& L) {
    int total = 0;
    adrVehicle vehicle = L.first;
    while (vehicle != nullptr) {
        total += countChild(vehicle);
        vehicle = vehicle->next;
    }
    return total;
}

double calculateTotalRevenue(const ListVehicle& L) {
    double total = 0;
    adrVehicle vehicle = L.first;
    while (vehicle != nullptr) {
        adrRental rental = vehicle->firstRental;
        while (rental != nullptr) {
            if (rental->status == "Selesai") total += rental->biayaSewa;
            rental = rental->next;
        }
        vehicle = vehicle->next;
    }
    return total;
}

void printStatistics(const ListVehicle& L) {
    int jumlahKendaraan = 0;
    int tersedia = 0;
    int disewa = 0;
    adrVehicle current = L.first;
    while (current != nullptr) {
        ++jumlahKendaraan;
        if (current->status == "Tersedia") ++tersedia;
        else ++disewa;
        current = current->next;
    }

    cout << "\n============= STATISTIK RENTAL =============\n"
         << "Jumlah kendaraan       : " << jumlahKendaraan << '\n'
         << "Kendaraan tersedia     : " << tersedia << '\n'
         << "Kendaraan sedang disewa: " << disewa << '\n'
         << "Total transaksi        : " << countAllRentals(L) << '\n'
         << "Pendapatan transaksi selesai: Rp " << fixed << setprecision(0)
         << calculateTotalRevenue(L) << '\n';
}

void printAll(const ListVehicle& L) {
    if (L.first == nullptr) {
        cout << "Multi Linked List masih kosong.\n";
        return;
    }

    cout << "\n=============== SELURUH DATA MLL ===============\n";
    adrVehicle vehicle = L.first;

    while (vehicle != nullptr) {
        cout << "\n[PARENT - KENDARAAN]\n"
             << "ID: " << vehicle->idKendaraan
             << " | " << vehicle->merek << " " << vehicle->model
             << " | " << vehicle->nomorPolisi
             << " | Tarif/hari: Rp " << fixed << setprecision(0)
             << vehicle->tarifPerHari
             << " | Status: " << vehicle->status << '\n';

        cout << "  [CHILD - RIWAYAT PENYEWAAN]\n";

        if (vehicle->firstRental == nullptr) {
            cout << "  Belum ada riwayat penyewaan.\n";
        } else {
            // Kumpulkan alamat node Rental tanpa mengubah linked list asli.
            vector<adrRental> daftarRental;
            adrRental rental = vehicle->firstRental;

            while (rental != nullptr) {
                daftarRental.push_back(rental);
                rental = rental->next;
            }

            // Urutkan nama penyewa secara alfabetis, tanpa membedakan kapital.
            stable_sort(daftarRental.begin(), daftarRental.end(),
                [](adrRental a, adrRental b) {
                    return lexicographical_compare(
                        a->namaPenyewa.begin(), a->namaPenyewa.end(),
                        b->namaPenyewa.begin(), b->namaPenyewa.end(),
                        [](unsigned char hurufA, unsigned char hurufB) {
                            return tolower(hurufA) < tolower(hurufB);
                        }
                    );
                }
            );

            // Tampilkan riwayat sesuai urutan nama penyewa.
            for (adrRental rentalUrut : daftarRental) {
                cout << "  -> " << rentalUrut->idSewa
                     << " | " << rentalUrut->namaPenyewa
                     << " | " << rentalUrut->tanggalMulai
                     << " | " << rentalUrut->durasiHari << " hari"
                     << " | Rp " << fixed << setprecision(0)
                     << rentalUrut->biayaSewa
                     << " | " << rentalUrut->status << '\n';
            }
        }

        cout << "-------------------------------------------------\n";
        vehicle = vehicle->next;
    }
}

void clearAll(ListVehicle& L) {
    while (L.first != nullptr) {
        adrVehicle tempVehicle = L.first;
        L.first = L.first->next;
        adrRental rental = tempVehicle->firstRental;
        while (rental != nullptr) {
            adrRental tempRental = rental;
            rental = rental->next;
            delete tempRental;
        }
        delete tempVehicle;
    }
}
