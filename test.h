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
    string kodePenerbangan; // contoh: "GA-402"
    string maskapai;        // contoh: "Garuda Indonesia"
    string tujuan;          // contoh: "DPS"
    int jamKeberangkatan;   // dalam menit: jam*60+menit
    int jamKedatangan;      // dalam menit
    int gate;               // gate keberangkatan (1..3)
    string statusPenerbangan; // On Time / Delayed / Departed / Boarding / Scheduled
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


void createList(MLL &L);
void insertAirport(MLL &L, adrAirport P);
adrAirport createAirport(Airport &data);
adrJadwal createJadwal(Jadwal &data);
adrAirport findAirportByKota(MLL L, string kota);
bool jadwalKosong(adrAirport p);
bool deleteAirportByKota(MLL &L, string kota);
void deleteAllChildGate(adrJadwal &head);
void deleteAllChild(adrAirport P);
bool deleteJadwalDiGate(adrJadwal &head, string kodePenerbangan);
bool deleteJadwalByKode(MLL &L, string kodePenerbangan);
bool insertJadwalDiGate(adrJadwal &head, adrJadwal q);
bool insertJadwal(MLL L, adrAirport p, adrJadwal q);
adrJadwal findJadwalByKode(MLL L, string kodePenerbangan);
bool jamValid(int jam, int menit);
int konversiJam(int jam, int menit);
void printJam(int menit);
void printAirportByKota(MLL L, string kota);
void printall(MLL L);
void printJadwal(adrAirport p);

\\tambahnan sementara
adrAirport findAirportByIATA(MLL L, string kodeIATA);
void printAirportByIATA(MLL L, string kodeIATA);
bool insertAirport(MLL &L, adrAirport P) {


#endif
