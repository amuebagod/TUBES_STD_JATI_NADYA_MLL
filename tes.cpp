#include "test.h"
#include <iostream>

void createList(MLL &L) {
    L.first = nullptr;
    L.last = nullptr;
}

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

adrJadwal createJadwal(Jadwal &data) {
    adrJadwal p = new elmJadwal;
    p->info = data;
    p->info.statusPenerbangan = "On Time";
    p->next = nullptr;
    return p;
}

//AIRPORT
adrAirport findAirportByIATA(MLL L, string kodeIATA) {
    adrAirport p = L.first;
    while (p != nullptr) {
        if (p->info.kodeIATA == kodeIATA) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void insertAirport(MLL &L, adrAirport p) {
    // kode IATA tidak boleh kembar
    if (findAirportByIATA(L, p->info.kodeIATA) != nullptr) {
        cout << "Gagal: kode IATA sudah digunakan." << endl;
        return;
    }

    if (L.first == nullptr) {          // list kosong
        L.first = p;
        L.last = p;
    } else {                           // tambah di akhir
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    cout << "Bandara berhasil ditambahkan." << endl;
}

void deleteAirportByIATA(MLL &L, string kodeIATA) {
    adrAirport p = findAirportByIATA(L, kodeIATA);
    if (p == nullptr) {
        cout << "Bandara tidak ditemukan." << endl;
        return;
    }

    // lepas semua jadwal di gate
    p->gate1 = nullptr;
    p->gate2 = nullptr;
    p->gate3 = nullptr;

    // lepas airport dari list
    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    p->next = nullptr;
    p->prev = nullptr;
    cout << "Bandara beserta semua jadwalnya berhasil dihapus." << endl;
}

void printAirportByIATA(MLL L, string kodeIATA) {
    adrAirport p = findAirportByIATA(L, kodeIATA);
    if (p == nullptr) {
        cout << "Bandara dengan kode IATA '" << kodeIATA << "' tidak ditemukan." << endl;
        return;
    }
    cout << "Kode IATA : " << p->info.kodeIATA << endl;
    cout << "Bandara   : " << p->info.namaBandara << endl;
    cout << "Kota      : " << p->info.kota << endl;
}

//JADWAL
adrJadwal findJadwalByKode(MLL L, string kodePenerbangan, adrAirport &pemilik) {
    pemilik = nullptr;
    adrAirport p = L.first;
    while (p != nullptr) {
        adrJadwal q;

        // Gate 1
        q = p->gate1;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                pemilik = p;
                return q;
            }
            q = q->next;
        }

        // Gate 2
        q = p->gate2;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                pemilik = p;
                return q;
            }
            q = q->next;
        }

        // Gate 3
        q = p->gate3;
        while (q != nullptr) {
            if (q->info.kodePenerbangan == kodePenerbangan) {
                pemilik = p;
                return q;
            }
            q = q->next;
        }
        p = p->next;
    }
    return nullptr;
}



void insertJadwal(MLL L, adrAirport p, adrJadwal q) {
    int gate = q->info.gate;
    if (gate < 1 || gate > 3) {
        cout << "Gagal: gate hanya 1, 2, atau 3." << endl;
        return;
    }
    adrAirport pemilik;
    if (findJadwalByKode(L, q->info.kodePenerbangan, pemilik) != nullptr) {
        cout << "Gagal: kode penerbangan sudah digunakan." << endl;
        return;
    }

    adrJadwal head;
    if (gate == 1) {
        head = p->gate1;
    } else if (gate == 2) {
        head = p->gate2;
    } else {
        head = p->gate3;
    }

    // cek jam keberangkatan kembar di gate yang sama
    adrJadwal cek = head;
    while (cek != nullptr) {
        if (cek->info.jamKeberangkatan == q->info.jamKeberangkatan) {
            cout << "Gagal: jam keberangkatan di Gate " << gate << " sudah dipakai." << endl;
            return;
        }
        cek = cek->next;
    }

    if (head == nullptr || q->info.jamKeberangkatan < head->info.jamKeberangkatan) {
        q->next = head;
        if (gate == 1) {
            p->gate1 = q;
        } else if (gate == 2) {
            p->gate2 = q;
        } else {
            p->gate3 = q;
        }
    } else {

        while (head->next != nullptr && head->next->info.jamKeberangkatan < q->info.jamKeberangkatan) {
            head = head->next;
        }
        q->next = head->next;
        head->next = q;
    }
    cout << "Jadwal berhasil ditambahkan." << endl;
}

void deleteJadwalByKode(MLL &L, string kodePenerbangan){
    adrAirport p;
    adrJadwal q;
    q =findJadwalByKode(L,kodePenerbangan,p);
    if(q == nullptr){
        cout << "jadwal tidak ditemukan" << endl;
    } else{
        adrJadwal head;

        if(q->info.gate == 1){
            head = p->gate1;
            if (head->info.kodePenerbangan == kodePenerbangan){
                p->gate1 = q->next;
            } else {
                while (head->next != q){
                    head = head->next;
                }
                head->next = q->next;
            }
        } else if(q->info.gate == 2){
            head = p->gate2;
            if (head->info.kodePenerbangan == kodePenerbangan){
                p->gate2 = q->next;
            } else {
                while (head->next != q){
                    head = head->next;
                }
                head->next = q->next;
            }
        } else if(q->info.gate == 3){
            head = p->gate3;
            if (head->info.kodePenerbangan == kodePenerbangan){
                p->gate3 = q->next;
            } else {
                while (head->next != q){
                    head = head->next;
                }
                head->next = q->next;
            }
        }
        q->next = nullptr;
        cout << "jadwal berhasil dihapus" << endl;
    }
}

void updateJadwal(MLL &L, string kodePenerbangan, int berangkatBaru, int tibaBaru) {
    //cari jadwal dan airport
    adrAirport p;
    adrJadwal q = findJadwalByKode(L, kodePenerbangan, p);
    if (q == nullptr) {
        cout << "Kode penerbangan tidak ditemukan." << endl;
        return;
    }

    //cek bentrok jam keberangkatan
    adrJadwal cek;
    if (q->info.gate == 1) {
        cek = p->gate1;
    } else if (q->info.gate == 2) {
        cek = p->gate2;
    } else {
        cek = p->gate3;
    }
    while (cek != nullptr) {
        if (cek != q && cek->info.jamKeberangkatan == berangkatBaru) {
            cout << "Gagal: jam keberangkatan tersebut sudah dipakai jadwal lain di Gate " << cek->info.gate << " Silakan input jam lagi." << endl;
            return;
        }
        cek = cek->next;
    }

    //delete dari list, update, lalu insert lagi
    deleteJadwalByKode(L, kodePenerbangan);

    q->info.jamKeberangkatan = berangkatBaru;
    q->info.jamKedatangan = tibaBaru;
    q->info.statusPenerbangan = "Delayed";

    insertJadwal(L, p, q);
    cout << "Jadwal berhasil di-update, status menjadi Delayed." << endl;
}

//PRINT

int bacaJam(string label) {
    int jam, menit;
    cout << label << " (contoh: 14 30): ";
    cin >> jam >> menit;
    while (jam < 0 || jam > 23 || menit < 0 || menit > 59) {
        cout << "Jam tidak valid, ulangi: ";
        cin >> jam >> menit;
    }
    return jam * 60 + menit;
}

void printJam(int menit) {
    menit = menit % 1440;
    int h = menit / 60;
    int m = menit % 60;
    if (h < 10) cout << "0";
    cout << h << ":";
    if (m < 10) cout << "0";
    cout << m;
}

void printGate(int gate, adrJadwal head) {
    cout << "Gate " << gate << ":" << endl;
    if (head == nullptr) {
        cout << "  (kosong)" << endl;
        return;
    }
    adrJadwal q = head;
    while (q != nullptr) {
        cout << "  " << q->info.kodePenerbangan << " | " << q->info.maskapai << " | Tujuan: " << q->info.tujuan << " | Berangkat: ";
        printJam(q->info.jamKeberangkatan);
        cout << " | Tiba: ";
        printJam(q->info.jamKedatangan);
        cout << " | " << q->info.statusPenerbangan << endl;
        q = q->next;
    }
}

void printJadwal(adrAirport p) {
    printGate(1, p->gate1);
    printGate(2, p->gate2);
    printGate(3, p->gate3);
}

void inpobandara(MLL L,adrAirport p){
    cout << "Kode IATA : " << p->info.kodeIATA << endl;
    cout << "Bandara   : " << p->info.namaBandara << endl;
    cout << "Kota      : " << p->info.kota << endl;
}

void  inpojadwal(adrJadwal q){
    cout << "  " << q->info.kodePenerbangan << " | "<< q->info.maskapai << " | Tujuan: "<< q->info.tujuan << " | ";
    printJam(q->info.jamKeberangkatan);
    cout << " - ";
    printJam(q->info.jamKedatangan);
    cout << " | " << q->info.statusPenerbangan << endl;
}

void printSemuaAirport(MLL L) {
    adrAirport p;

    p = L.first;
    if (p == nullptr){
        cout << "tidak ada Bandara " << endl;
    } else {
        while (p!=nullptr){
            inpobandara(L,p);
            p = p->next;
            cout << endl;

        }
    }
}

void printSemuaJadwal(MLL L) {
    adrAirport p;
    p = L.first;
    while (p!=nullptr){
        adrJadwal q;
        cout << "gate 1" << endl;
        q=p->gate1;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };

        cout << "gate 2" << endl;
        q=p->gate2;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };

        cout << "gate 3" << endl;
        q=p->gate3;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };
        cout << endl;
        p = p->next;
    }
}

void printall(MLL L){
    adrAirport p;

    p = L.first;
    while (p!=nullptr){
        adrJadwal q;

        inpobandara(L,p);
        cout << "gate 1" << endl;
        q=p->gate1;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };

        cout << "gate 2" << endl;
        q=p->gate2;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };

        cout << "gate 3" << endl;
        q=p->gate3;
        if (q == nullptr){
            cout << "( kosong )" << endl;
        }
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        };
        cout << endl;
        p = p->next;
    }
}
