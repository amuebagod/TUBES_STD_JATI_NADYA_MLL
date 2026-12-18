#include "test.h"
#include <iostream>
#include <string>

using namespace std;

void createList(MLL &L) {
    L.first = nullptr;
    L.last = nullptr;
}

//create jadwal & airport beres
adrAirport createAirport(Airport &data) {
    adrAirport p = new elmAirport;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    p->gate1 = nullptr;
    p->gate2 = nullptr;
    p->gate3 = nullptr;
    return p;
}

adrJadwal createJadwal(Jadwal &data){
    adrJadwal p = new elmJadwal;
    p->info = data;
    p->next = nullptr;
    return p;
}

//gimana kalo insert airport itu pengecekan kota udah dipakai belum
bool insertAirport(MLL &L, adrAirport p) {
    if (p == nullptr) {
        return false;
    }

    // Cek apakah kota sudah digunakan
    adrAirport cek = L.first;
    while (cek != nullptr) {
        if (cek->info.kota == p->info.kota) {
            cout << "kota yg anda masukkan sudah digunakan!" << endl;
            return false;
        }
        cek = cek->next;
    }

    // Insert airport jika kota belum digunakan
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    return true;
}

//gimana kalo dibuat pake iata aja
adrAirport findAirportByKota(MLL L, string kota) {
    adrAirport P = L.first;
    while (P != nullptr) {
        if (P->info.kota == kota) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

bool jamValid(int jam, int menit){
    return (jam >= 0 && jam <= 23 && menit >= 0 && menit <= 59);
}

int konversiJam(int jam, int menit){
    return jam*60 + menit;
}
void printJam(int menit){
    int h = menit / 60;
    int m = menit % 60;
    if (h < 10){
       cout << "0";
    }
    cout << h << ":";
    if (m < 10){
        cout << "0";
    }
    cout << m;
}

adrJadwal findJadwalByKode(MLL L, string kodePenerbangan) {
    adrAirport p = L.first;
    while (p != nullptr) {
        adrJadwal q;

        // Cari di Gate 1 Euy Soalnya Keren Gate 1 nihhhhh
        q = p->gate1;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                return q;
            }
            q = q->next;
        }

        // Cari di Gate 2
        q = p->gate2;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                return q;
            }
            q = q->next;
        }

        // Cari di Gate 3
        q = p->gate3;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                return q;
            }
            q = q->next;
        }
        p = p->next;
    }
    return nullptr;
}

//cek di airport ini jadwal kosong gak,delete airport harus ilnag semua childnya
bool jadwalKosong(adrAirport p){
    return (p->gate1 == nullptr && p->gate2 == nullptr && p->gate3 == nullptr);
}

void deleteAllChildGate(adrJadwal &p){
    while (p != nullptr) {
        adrJadwal temp = p;
        p = p->next;
        temp->next=nullptr;
    }
}

void deleteAllChild(adrAirport P){
    deleteAllChildGate(P->gate1);
    deleteAllChildGate(P->gate2);
    deleteAllChildGate(P->gate3);
}

bool deleteAirportByKota(MLL &L, string kota){
    adrAirport p = findAirportByKota(L, kota);
    //cek airport ketemu gak
    if (p == nullptr){
        return false;
    }else{
        //pengecekan jadwal kosong apa nggak
        if (!jadwalKosong(p)){
             deleteAllChild(p);
        }
        if (p == L.first && p == L.last) {   // satu-satunya elemen
            L.first = nullptr;
            L.last = nullptr;
        }else if (p == L.first) {           // elemen pertama
            L.first = p->next;
            p->next = nullptr;
            L.first->prev = nullptr;
        }else if (p == L.last) {            // elemen terakhir
            L.last = p->prev;
            L.last->next = nullptr;
            p->prev = nullptr;
        }else {                             // tengah
            p->prev->next = p->next;
            p->next->prev = p->prev;
            p->next = nullptr;
            p->prev = nullptr;
        }

    }
    return true;
}

// Hapus satu jadwal di satu gate berdasarkan kode penerbangan
bool deleteJadwalDiGate(adrJadwal &q, string kodePenerbangan){
    if (q == nullptr){
        return false;
    }
    // kasus 1: yang dihapus adalah elemen pertama
    if (q->info.kodePenerbangan == kodePenerbangan) {
        adrJadwal temp = q;
        q = q->next;
        temp->next=nullptr;
        return true;
    }
    //q gak dipindah karna di deletejadwalbykode biar tetap bisa nambung ke airport

    // kasus 2: tengah / akhir
    adrJadwal prec = q;
    while (prec->next != nullptr) {
        if (prec->next->info.kodePenerbangan == kodePenerbangan) {
            adrJadwal temp = prec->next;
            prec->next = temp->next;
            temp -> next = nullptr;
            return true;

        }
        prec = prec->next;
    }
    return false;
}

bool deleteJadwalByKode(MLL &L, string kodePenerbangan){
    adrAirport P = L.first;
    while (P != nullptr) {
        if (deleteJadwalDiGate(P->gate1, kodePenerbangan)||deleteJadwalDiGate(P->gate2, kodePenerbangan)||deleteJadwalDiGate(P->gate3, kodePenerbangan)){
            return true;
        }
        P = P->next;
    }
    return false; //tidak ditemukan
}

//perinseran jadwal



bool insertJadwalDiGate(adrJadwal &p, adrJadwal q){
    //pengecekan kalau jamnya sama
    adrJadwal cek = p;
    while (cek != nullptr) {
        if (cek->info.jamKeberangkatan == q->info.jamKeberangkatan) {
            return false;
        }
        cek = cek->next;
    }

    // kasus 1: list kosong atau q lebih awal dari elemen pertama
    if (p == nullptr || q->info.jamKeberangkatan < p->info.jamKeberangkatan) {
        q ->next = p;
        p = q;
    }else {
        // kasus 2: cari posisi sebelum elemen yang lebih besar
        adrJadwal temp = p;
        while (temp->next != nullptr && temp->next->info.jamKeberangkatan < q->info.jamKeberangkatan) {
            temp = temp->next;
        }
        q->next = temp->next;
        temp->next = q;
    }
    return true;
}

bool insertJadwal(MLL L,adrAirport p, adrJadwal q){
    if (p == nullptr){
        return false;
    }
    //validasi gate
    int gate = q->info.gate;
    if (gate < 1 || gate > 3) {
        cout << "Gate tidak valid, hanya ada gate 1,2,3" << endl;
        return false;
    }
    //cek kode penerbangan sudah ada ?
    if (findJadwalByKode(L, q->info.kodePenerbangan) != nullptr) {
        cout << "Kode penerbangan sudah digunakan!" << endl;
        return false;
    }

    int berangkat = q->info.jamKeberangkatan;
    int tiba = q->info.jamKedatangan;
    if (berangkat < 0 || berangkat > 1439) {
        cout << "Jam Keberangkatan tidak valid" << endl;
        return false;
    }
    if (tiba < 0 || tiba > 1439) {
        cout << "Jam Kedatangan tidak valid" << endl;
        return false;
    }

    bool berhasil=false;
    if(gate == 1){
        berhasil=insertJadwalDiGate(p->gate1,q);
    }else if(gate == 2){
        berhasil=insertJadwalDiGate(p->gate2,q);
    }else if(gate == 3){
        berhasil=insertJadwalDiGate(p->gate3,q);
    }
    if(!berhasil){
        cout << "Jam Keberangkatan Gate " << gate << " sudah digunakan!" << endl;
        return false;
    }
    return true;
}

//print

void printAirportByKota(MLL L, string kota){
    adrAirport P = findAirportByKota(L, kota);
    if (P == nullptr) {
        cout << "Bandara di kota '" << kota << "' tidak ditemukan." << endl;
        return;
    }
    cout << "Kota      : " << P->info.kota << endl;
    cout << "Bandara   : " << P->info.namaBandara << endl;
    cout << "Kode IATA : " << P->info.kodeIATA << endl;
}

static void printGate(int noGate, adrJadwal head){
    cout << "Gate " << noGate << ":" << endl;
    if (head == nullptr) {
        cout << " (kosong)" << endl;
        return;
    }
    adrJadwal q = head;
    while (q != nullptr) {
        cout << "  " << q->info.kodePenerbangan << " | "<< q->info.maskapai << " | Tujuan: "<< q->info.tujuan << " | Departure: ";
        printJam(q->info.jamKeberangkatan);
        cout << " | Kedatangan: ";
        printJam(q->info.jamKedatangan);
        cout << " | " << q->info.statusPenerbangan << endl;
        q = q->next;
    }
}

void printJadwal(adrAirport p){
    if (p == nullptr) return;
    printGate(1, p->gate1);
    printGate(2, p->gate2);
    printGate(3, p->gate3);
}
void printall(MLL L){
    if (L.first == nullptr){
        cout << "Data Kosong" <<endl;
    }else{
        adrAirport p = L.first;
        while (p != nullptr){
            cout << "Kota: " << p->info.kota <<" - "<< p->info.namaBandara << " (" << p->info.kodeIATA << ")" << endl;
            printJadwal(p);
            p=p->next;
        }

    }
}



