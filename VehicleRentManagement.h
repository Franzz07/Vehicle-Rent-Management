#ifndef VEHICLE_RENTAL_H
#define VEHICLE_RENTAL_H
#include <string>

using namespace std;
typedef struct Vehicle *adrVehicle;
typedef struct Rental *adrRental;
typedef const struct Vehicle *adrConstVehicle;
typedef const struct Rental *adrConstRental;

// CHILD
struct Rental {
    string idSewa;
    string namaPenyewa;
    string tanggalMulai;
    int durasiHari;
    double biayaSewa;
    string status;
    adrRental next;
};

// PARENT
struct Vehicle {
    string idKendaraan;
    string merek;
    string model;
    string nomorPolisi;
    double tarifPerHari;
    string status;
    adrVehicle next;
    adrRental firstRental;
};

struct ListVehicle {
    adrVehicle first;
};

// Parent List
void createList(ListVehicle& L);
adrVehicle createParent(const string& id, const string& merek, const string& model, const string& nomorPolisi, double tarifPerHari);
void insertParent(ListVehicle& L, adrVehicle P);
adrVehicle findParent(ListVehicle& L, const string& id);
bool deleteParent(ListVehicle& L, const string& id);
void printParent(const ListVehicle& L);

// Child List
adrRental createChild(const string& idSewa, const string& namaPenyewa, const string& tanggalMulai, int durasiHari, double tarifPerHari);
void insertChild(adrVehicle parent, adrRental child);
adrRental findChild(adrVehicle parent, const string& idSewa);
bool deleteChild(adrVehicle parent, const string& idSewa);
void printChild(adrConstVehicle parent);
bool updateChildStatus(adrVehicle parent, const string& idSewa, const string& statusBaru);

// Fitur laporan
void updateVehicleStatus(adrVehicle parent);
void printAvailableVehicles(const ListVehicle& L);
int countChild(adrConstVehicle parent);
int countAllRentals(const ListVehicle& L);
double calculateTotalRevenue(const ListVehicle& L);
void printStatistics(const ListVehicle& L);
void printAll(const ListVehicle& L);
void clearAll(ListVehicle& L);

#endif
