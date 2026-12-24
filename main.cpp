#include "test.h"

int main() {
    MLL L;
    createList(L);

    int pilihan = 0;
    do {
        cout << endl;
        cout << "===== MENU BANDARA & JADWAL =====" << endl;
        cout << "1. Find Airport" << endl;
        cout << "2. Tambah Airport" << endl;
        cout << "3. Delete Airport" << endl;
        cout << "4. Tambah Jadwal" << endl;
        cout << "5. Delete Jadwal" << endl;
        cout << "6. Find Jadwal" << endl;
        cout << "7. Tampilkan Bandara" << endl;
        cout << "8. Tampilkan Jadwal" << endl;
        cout << "9. Tampilkan Semua (Bandara + Jadwal)" << endl;
        cout << "10. Update Jadwal" << endl;
        cout << "11. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        if (cin.fail()) {            // kalau bukan angka
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = 0;
        }

        switch (pilihan) {
        case 1: {   // Find Airport (by kode IATA)
            string iata;
            cout << "Kode IATA bandara: ";
            cin >> iata;
            printAirportByIATA(L, iata);
            adrAirport p = findAirportByIATA(L, iata);
            if (p != nullptr) {
                printJadwal(p);
            }
            break;
        }
        case 2: {   // Tambah Airport
            Airport a;
            cout << "Kode IATA    : ";
            cin >> a.kodeIATA;
            cout << "Nama Bandara : ";
            cin >> ws;
            getline(cin, a.namaBandara);
            cout << "Kota         : ";
            getline(cin, a.kota);
            insertAirport(L, createAirport(a));
            break;
        }
        case 3: {   // Delete Airport (by kode IATA)
            string iata;
            cout << "Kode IATA bandara yang dihapus: ";
            cin >> iata;
            deleteAirportByIATA(L, iata);
            break;
        }
        case 4: {   // Tambah Jadwal
            string iata;
            cout << "Kode IATA bandara asal: ";
            cin >> iata;
            adrAirport p = findAirportByIATA(L, iata);
            if (p == nullptr) {
                cout << "Bandara dengan kode IATA '" << iata << "' tidak ditemukan." << endl;
                break;
            }

            Jadwal j;
            int jam, menit;
            cout << "Kode Penerbangan : ";
            cin >> j.kodePenerbangan;
            cout << "Maskapai         : ";
            cin >> ws;
            getline(cin, j.maskapai);
            cout << "Tujuan (IATA)    : ";
            cin >> j.tujuan;

            do {    // jam keberangkatan (00:00 - 23:59)
                jam = -1;
                menit = -1;
                cout << "Jam Keberangkatan (jam menit, contoh: 14 30): ";
                cin >> jam >> menit;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    jam = -1;
                }
                if (jam < 0 || jam > 23 || menit < 0 || menit > 59) {
                    cout << "Jam tidak valid (00:00 - 23:59), ulangi!" << endl;
                }
            } while (jam < 0 || jam > 23 || menit < 0 || menit > 59);
            j.jamKeberangkatan = jam * 60 + menit;

            do {    // jam kedatangan (00:00 - 23:59)
                jam = -1;
                menit = -1;
                cout << "Jam Kedatangan    (jam menit, contoh: 16 00): ";
                cin >> jam >> menit;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    jam = -1;
                }
                if (jam < 0 || jam > 23 || menit < 0 || menit > 59) {
                    cout << "Jam tidak valid (00:00 - 23:59), ulangi!" << endl;
                }
            } while (jam < 0 || jam > 23 || menit < 0 || menit > 59);
            j.jamKedatangan = jam * 60 + menit;

            cout << "Gate (1-3)       : ";
            cin >> j.gate;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                j.gate = 0;      // akan ditolak oleh insertJadwal
            }

            insertJadwal(L, p, createJadwal(j));
            break;
        }
        case 5: {   // Delete Jadwal
            string kode;
            cout << "Kode penerbangan yang dihapus: ";
            cin >> kode;
            deleteJadwalByKode(L, kode);
            break;
        }
        case 6: {   // Find Jadwal
            string kode;
            cout << "Kode penerbangan yang dicari: ";
            cin >> kode;
            adrAirport pemilik;
            adrJadwal q = findJadwalByKode(L, kode, pemilik);
            if (q == nullptr) {
                cout << "Kode penerbangan tidak ditemukan." << endl;
            } else {
                cout << "Bandara asal     : " << pemilik->info.kodeIATA << " - " << pemilik->info.namaBandara << endl;
                cout << "Kode Penerbangan : " << q->info.kodePenerbangan << endl;
                cout << "Maskapai         : " << q->info.maskapai << endl;
                cout << "Tujuan           : " << q->info.tujuan << endl;
                cout << "Gate             : " << q->info.gate << endl;
                cout << "Keberangkatan    : ";
                printJam(q->info.jamKeberangkatan);
                cout << endl;
                cout << "Kedatangan       : ";
                printJam(q->info.jamKedatangan);
                cout << endl;
                cout << "Status           : " << q->info.statusPenerbangan << endl;
            }
            break;
        }
        case 7:     // Tampilkan Bandara
            printSemuaAirport(L);
            break;
        case 8:     // Tampilkan Jadwal
            printSemuaJadwal(L);
            break;
        case 9:     // Tampilkan Semua
            printall(L);
            break;
        case 10: {  // Update Jadwal
            string kode;
            cout << "Kode penerbangan: ";
            cin >> kode;
            adrAirport pemilik;
            adrJadwal q = findJadwalByKode(L, kode, pemilik);
            if (q == nullptr) {
                cout << "Kode penerbangan tidak ditemukan." << endl;
            } else {
                int jam, menit;
                int berangkatBaru, tibaBaru;
                cout << "Jadwal sekarang: ";
                printJam(q->info.jamKeberangkatan);
                cout << " - ";
                printJam(q->info.jamKedatangan);
                cout << " (" << q->info.statusPenerbangan << ")" << endl;

                // ulangi input jam sampai update berhasil (tidak bentrok)
                do {
                    do {    // jam keberangkatan baru (00:00 - 23:59)
                        jam = -1;
                        menit = -1;
                        cout << "Jam Keberangkatan baru (jam menit, contoh: 14 30): ";
                        cin >> jam >> menit;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            jam = -1;
                        }
                        if (jam < 0 || jam > 23 || menit < 0 || menit > 59) {
                            cout << "Jam tidak valid (00:00 - 23:59), ulangi!" << endl;
                        }
                    } while (jam < 0 || jam > 23 || menit < 0 || menit > 59);
                    berangkatBaru = jam * 60 + menit;

                    do {    // jam kedatangan baru (00:00 - 23:59)
                        jam = -1;
                        menit = -1;
                        cout << "Jam Kedatangan baru    (jam menit, contoh: 16 00): ";
                        cin >> jam >> menit;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            jam = -1;
                        }
                        if (jam < 0 || jam > 23 || menit < 0 || menit > 59) {
                            cout << "Jam tidak valid (00:00 - 23:59), ulangi!" << endl;
                        }
                    } while (jam < 0 || jam > 23 || menit < 0 || menit > 59);
                    tibaBaru = jam * 60 + menit;

                    updateJadwal(L, kode, berangkatBaru, tibaBaru);
                } while (q->info.jamKeberangkatan != berangkatBaru);   // belum berhasil -> input lagi
            }
            break;
        }
        case 11:
            cout << "Program selesai." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 11);

    return 0;
// ocbain doang bang
}

