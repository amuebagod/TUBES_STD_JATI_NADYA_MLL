#include "test.h"


//ini aku masih tempel langsung dari ai, nadya kalo mau ganti ganti gapapa belum sempet ngurus yg main udah ngantk soalnya tapi cpp harusnya udah bisa dibaca banget sih.chat aku kalo bingung
int main() {
    MLL L;
    createList(L);

    int pilihan = 0;
    string iata, kode;

    do {
        cout << endl;
        cout << "===== MENU BANDARA & JADWAL =====" << endl;
        cout << "1. Tambah Airport" << endl;
        cout << "2. Find Airport" << endl;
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

        switch (pilihan) {
        case 1: {   // Tambah Airport
            Airport a;
            cout << "Kode IATA    : ";
            cin >> a.kodeIATA;
            cout << "Nama Bandara : ";
            cin >> ws;
            getline(cin, a.namaBandara);
            cout << "Kota         : ";
            cin >> ws;
            getline(cin, a.kota);
            insertAirport(L, createAirport(a));
            break;
        }
        case 2: {   // Find Airport
            cout << "Kode IATA bandara: ";
            cin >> iata;
            printAirportByIATA(L, iata);
            adrAirport p = findAirportByIATA(L, iata);
            if (p != nullptr) {
                printJadwal(p);
            }
            break;
        }
        case 3: {   // Delete Airport
            cout << "Kode IATA bandara yang dihapus: ";
            cin >> iata;
            deleteAirportByIATA(L, iata);
            break;
        }
        case 4: {   // Tambah Jadwal
            cout << "Kode IATA bandara asal: ";
            cin >> iata;
            adrAirport p = findAirportByIATA(L, iata);
            if (p == nullptr) {
                cout << "Bandara tidak ditemukan." << endl;
                break;
            }

            Jadwal j;
            cout << "Kode Penerbangan : ";
            cin >> j.kodePenerbangan;
            cout << "Maskapai         : ";
            cin >> ws;
            getline(cin, j.maskapai);
            cout << "Tujuan (IATA)    : ";
            cin >> j.tujuan;

            j.jamKeberangkatan = bacaJam("Jam Berangkat");

            j.jamKedatangan = bacaJam("Jam Tiba");

            cout << "Gate (1-3)       : ";
            cin >> j.gate;
            insertJadwal(L, p, createJadwal(j));
            break;
        }
        case 5: {   // Delete Jadwal
            cout << "Kode penerbangan yang dihapus: ";
            cin >> kode;
            deleteJadwalByKode(L, kode);
            break;
        }
        case 6: {   // Find Jadwal
            cout << "Kode penerbangan yang dicari: ";
            cin >> kode;
            adrAirport p;
            adrJadwal q = findJadwalByKode(L, kode, p);
            if (q == nullptr) {
                cout << "Kode penerbangan tidak ditemukan." << endl;
                break;
            }
            cout << "Bandara asal     : " << p->info.kodeIATA << " - " << p->info.namaBandara << endl;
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
            break;
        }
        case 7:
            printSemuaAirport(L);
            break;
        case 8:
            printSemuaJadwal(L);
            break;
        case 9:
            printall(L);
            break;
        case 10: {  // Update Jadwal
            cout << "Kode penerbangan: ";
            cin >> kode;
            adrAirport p;
            adrJadwal q = findJadwalByKode(L, kode, p);
            if (q == nullptr) {
                cout << "Kode penerbangan tidak ditemukan." << endl;
                break;
            }

            int berangkatBaru, tibaBaru;
            do {
                berangkatBaru = bacaJam("Jam Berangkat baru");

                tibaBaru = bacaJam("Jam Tiba baru");

                updateJadwal(L, kode, berangkatBaru, tibaBaru);
                // kalau jam belum berubah, berarti bentrok: ulangi
            } while (q->info.jamKeberangkatan != berangkatBaru);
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
}
