#include "test.h"

// Catatan: di banyak fungsi, gate dipilih dengan baris ini:
//   adrJadwal &head = (g == 1) ? p->gate1 : (g == 2) ? p->gate2 : p->gate3;
// artinya "head" adalah nama lain dari gate1 / gate2 / gate3 sesuai nilai g,
// jadi kalau head diubah, gate aslinya ikut berubah.
// Penghapusan hanya MELEPAS pointer dari list (tidak memakai delete).

// ===== CREATE =====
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
    p->info.statusPenerbangan = "On Time"; // status otomatis
    p->next = nullptr;
    return p;
}

// ===== AIRPORT =====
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

    // lepas semua jadwal di gate 1, 2, 3
    p->gate1 = nullptr;
    p->gate2 = nullptr;
    p->gate3 = nullptr;

    // lepas airport dari list
    if (p == L.first && p == L.last) {      // satu-satunya
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {              // pertama
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {               // terakhir
        L.last = p->prev;
        L.last->next = nullptr;
    } else {                                // tengah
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

// ===== JADWAL =====
//find jadwal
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

    // ambil head gate yang dipilih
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

    // sisip terurut berdasarkan jam keberangkatan
    if (head == nullptr || q->info.jamKeberangkatan < head->info.jamKeberangkatan) {
        q->next = head;     // kosong, atau paling awal
        // q jadi elemen pertama, tulis ke gate aslinya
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

void deleteJadwalByKode(MLL &L, string kodePenerbangan) {
    adrAirport p = L.first;
    while (p != nullptr) {
        for (int g = 1; g <= 3; g++) {
            // ambil head gate yang sedang diperiksa
            adrJadwal head;
            if (g == 1) {
                head = p->gate1;
            } else if (g == 2) {
                head = p->gate2;
            } else {
                head = p->gate3;
            }

            // kasus 1: elemen pertama
            if (head != nullptr && head->info.kodePenerbangan == kodePenerbangan) {
                if (g == 1) {
                    p->gate1 = head->next;
                } else if (g == 2) {
                    p->gate2 = head->next;
                } else {
                    p->gate3 = head->next;
                }
                head->next = nullptr;
                cout << "Jadwal berhasil dihapus." << endl;
                return;
            }
            // kasus 2: tengah / akhir
            while (head->next != nullptr && head->next->info.kodePenerbangan == kodePenerbangan) {
                adrJadwal temp = head->next;
                head->next = temp->next;
                temp->next = nullptr;
                cout << "Jadwal berhasil dihapus." << endl;
                return;

                head = head->next;
            }
        }
        p = p->next;
    }
    cout << "Kode penerbangan tidak ditemukan." << endl;
}

void updateJadwal(MLL &L, string kodePenerbangan, int berangkatBaru, int tibaBaru) {
    // 1. cari jadwal sekaligus airport pemiliknya
    adrAirport p;
    adrJadwal q = findJadwalByKode(L, kodePenerbangan, p);
    if (q == nullptr) {
        cout << "Kode penerbangan tidak ditemukan." << endl;
        return;
    }

    // 2. cek bentrok: jam keberangkatan yang sama di gate yang sama tidak boleh
    int gate = q->info.gate;
    adrJadwal cek;
    if (gate == 1) {
        cek = p->gate1;
    } else if (gate == 2) {
        cek = p->gate2;
    } else {
        cek = p->gate3;
    }
    while (cek != nullptr) {
        if (cek != q && cek->info.jamKeberangkatan == berangkatBaru) {
            cout << "Gagal: jam keberangkatan tersebut sudah dipakai jadwal lain di Gate "
                 << gate << ". Silakan input jam lagi." << endl;
            return;
        }
        cek = cek->next;
    }

    // 3. lepas dari list, ubah data, lalu sisip lagi (otomatis terurut)
    deleteJadwalByKode(L, kodePenerbangan);
    q->info.jamKeberangkatan = berangkatBaru;
    q->info.jamKedatangan = tibaBaru;
    q->info.statusPenerbangan = "Delayed";
    insertJadwal(L, p, q);
    cout << "Jadwal berhasil di-update, status menjadi Delayed." << endl;
}

// ===== PRINT =====
void printJam(int menit) {
    menit = menit % 1440;       // format 24 jam (1500 menit -> 01:00)
    int h = menit / 60;
    int m = menit % 60;
    if (h < 10) cout << "0";
    cout << h << ":";
    if (m < 10) cout << "0";
    cout << m;
}

void printGate(int noGate, adrJadwal head) {
    cout << "Gate " << noGate << ":" << endl;
    if (head == nullptr) {
        cout << "  (kosong)" << endl;
        return;
    }
    adrJadwal q = head;
    while (q != nullptr) {
        cout << "  " << q->info.kodePenerbangan << " | " << q->info.maskapai
             << " | Tujuan: " << q->info.tujuan << " | Berangkat: ";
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

void printall(MLL L) {
    if (L.first == nullptr) {
        cout << "Data kosong." << endl;
        return;
    }
    adrAirport p = L.first;
    while (p != nullptr) {
        cout << "Kota: " << p->info.kota << " - " << p->info.namaBandara
             << " (" << p->info.kodeIATA << ")" << endl;
        printJadwal(p);
        p = p->next;
    }
}

void printSemuaAirport(MLL L) {
    if (L.first == nullptr) {
        cout << "Data bandara kosong." << endl;
        return;
    }
    int no = 1;
    adrAirport p = L.first;
    while (p != nullptr) {
        cout << no << ". " << p->info.kodeIATA << " | " << p->info.namaBandara
             << " | " << p->info.kota << endl;
        no++;
        p = p->next;
    }
}

void printSemuaJadwal(MLL L) {
    bool ada = false;
    adrAirport p = L.first;
    while (p != nullptr) {                  // bandara pertama dst.
        for (int g = 1; g <= 3; g++) {      // gate 1, 2, 3
            adrJadwal q = (g == 1) ? p->gate1 : (g == 2) ? p->gate2 : p->gate3;
            while (q != nullptr) {
                cout << "Gate " << g << " | " << q->info.kodePenerbangan
                     << " | " << q->info.maskapai
                     << " | Tujuan: " << q->info.tujuan << " | ";
                printJam(q->info.jamKeberangkatan);
                cout << " - ";
                printJam(q->info.jamKedatangan);
                cout << " | " << q->info.statusPenerbangan << endl;
                ada = true;
                q = q->next;
            }
        }
        p = p->next;
    }
    if (!ada) {
        cout << "Belum ada jadwal." << endl;
    }
}

void inpobandara(MLL L,adrAirport p){
    cout << "Kode IATA : " << p->info.kodeIATA << endl;
    cout << "Bandara   : " << p->info.namaBandara << endl;
    cout << "Kota      : " << p->info.kota << endl;
}

void  inpojadwal(adrJadwal q){
    cout << "  " << q->info.kodePenerbangan << " | "<< q->info.maskapai << " | Tujuan: "<< q->info.tujuan << " | " << q->info.statusPenerbangan << endl;
}

void printall(MLL L){
    adrAirport p;

    p=L.first;
    while (p!=nullptr)[
        adrJadwal q;

        inpo(L,p);
        cout << "gate 1" << endl;
        q=p->gate1
        while (q!=nullptr){
            inpojadwal(q);
            q=q->next;
        }

        cout << "gate 1" << endl;



        ]
}
