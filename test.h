#ifndef TEST_H_INCLUDED
#define TEST_H_INCLUDED
#include <string>
#include <iostream>

using namespace std;

struct Airport{
    string kodeIATA;    // contoh: "CGK"
    string namaBandara; // contoh: "Soekarno-Hatta"
    string kota;        // contoh: "Tangerang"
};

struct Jadwal{
    string kodePenerbangan;   // contoh: "GA402"
    string maskapai;          // contoh: "Garuda Indonesia"
    string tujuan;            // contoh: "DPS"
    int jamKeberangkatan;     // dalam menit: jam*60+menit
    int jamKedatangan;        // dalam menit
    int gate;                 // 1..3
    string statusPenerbangan; // "On Time" / "Delayed"
};

typedef struct elmAirport *adrAirport;
typedef struct elmJadwal *adrJadwal;

struct elmAirport{
    Airport info;
    adrAirport next;
    adrAirport prev;

    adrJadwal gate1;
    adrJadwal gate2;
    adrJadwal gate3;
};

struct elmJadwal{
    Jadwal info;
    adrJadwal next;
};

struct MLL{
    adrAirport first;
    adrAirport last;
};

// Create
void createList(MLL &L);
adrAirport createAirport(Airport &data);
adrJadwal createJadwal(Jadwal &data);

// Airport
adrAirport findAirportByIATA(MLL L, string kodeIATA);
void insertAirport(MLL &L, adrAirport p);
void deleteAirportByIATA(MLL &L, string kodeIATA);
void printAirportByIATA(MLL L, string kodeIATA);

// Jadwal
adrJadwal findJadwalByKode(MLL L, string kodePenerbangan, adrAirport &pemilik);
void insertJadwal(MLL L, adrAirport p, adrJadwal q);
void deleteJadwalByKode(MLL &L, string kodePenerbangan);
void updateJadwal(MLL &L, string kodePenerbangan, int berangkatBaru, int tibaBaru);

// Print
int bacaJam(string label);
void inpobandara(MLL L,adrAirport p);
void  inpojadwal(adrJadwal q);
void printJam(int menit);
void printGate(int noGate, adrJadwal head);
void printJadwal(adrAirport p);
void printall(MLL L);
void printSemuaAirport(MLL L);
void printSemuaJadwal(MLL L);

#endif
