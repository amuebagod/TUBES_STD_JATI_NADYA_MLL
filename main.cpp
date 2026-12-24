#include <iostream>
#include "test.h"

using namespace std;

int main() {
    MLL L;
    createList(L);

    Airport a = {"CGK", "Soekarno-Hatta", "Tangerang"};
    insertAirport(L, createAirport(a));

    Jadwal j1 = {"GA-402", "Garuda Indonesia", "DPS", konversiJam(10,0), konversiJam(12,0), 1, "On Time"};
    Jadwal j2 = {"JT-10",  "Lion Air",         "SUB", konversiJam(8,30), konversiJam(10,0), 1, "Scheduled"};
    Jadwal j3 = {"QG-77",  "Citilink",         "YIA", konversiJam(9,15), konversiJam(10,30), 1, "Delayed"};

    adrAirport P = findAirportByKota(L, "Tangerang");
    insertJadwal(P, createJadwal(j1));
    insertJadwal(P, createJadwal(j2));
    insertJadwal(P, createJadwal(j3));

    printall(L);   // urutan di Gate 1 harus: JT-10 (08:30), QG-77 (09:15), GA-402 (10:00)
    return 0;
}
//ngetes doang ini

