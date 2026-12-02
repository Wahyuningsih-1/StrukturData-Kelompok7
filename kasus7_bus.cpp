#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int KAPASITAS = 20;
const int KAP_QUEUE = 3;

struct Bus {
    int kode;
    string tujuan;
    int kursi;
    int tahun;
};
Bus dataBus[KAPASITAS] = {
    {724, "Makassar - Parepare",   12, 2021},
    {708, "Makassar - Maros",      20, 2023},
    {731, "Makassar - Bone",        8, 2022},
    {715, "Makassar - Bulukumba",  15, 2020},
    {702, "Makassar - Gowa",       25, 2024},
    {727, "Makassar - Palopo",      5, 2022},
    {719, "Makassar - Sinjai",     10, 2023},
    {711, "Makassar - Takalar",    18, 2021}
};

int jumlahData = 8;
bool sudahUrut = false;
void menuSortingSearching();
void menuQueue();

void bersihkanInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int cariLinear(int kode) {
    for (int i = 0; i < jumlahData; i++) {
        if (dataBus[i].kode == kode) return i;
    }
    return -1;
}

void tampilkanData() {
    cout << "\n" << left << setw(5) << "No" << setw(8) << "Kode"
         << setw(25) << "Tujuan" << setw(12) << "Sisa Kursi"
         << setw(15) << "Tahun Armada" << endl;
    cout << string(65, '-') << endl;
    for (int i = 0; i < jumlahData; i++) {
        cout << left << setw(5) << (i + 1) << setw(8) << dataBus[i].kode
             << setw(25) << dataBus[i].tujuan << setw(12) << dataBus[i].kursi
             << setw(15) << dataBus[i].tahun << endl;
    }
    cout << string(65, '-') << endl;
}

void tambahdata() {
    if (jumlahData >= KAPASITAS) {
        cout << "Array penuh, data tidak dapat ditambahkan." << endl;
        return;
    }
    Bus b;
    cout << "Kode bus      : ";
    cin >> b.kode;
    if (cin.fail()) { bersihkanInput(); cout << "Input tidak valid." << endl; return; }
    if (cariLinear(b.kode) != -1) {
        cout << "Kode bus sudah ada, data tidak ditambahkan." << endl;
        return;
    }
    bersihkanInput();
    cout << "Tujuan        : ";
    getline(cin, b.tujuan);
    cout << "Sisa kursi    : ";
    cin >> b.kursi;
    cout << "Tahun armada  : ";
    cin >> b.tahun;
    if (cin.fail()) { bersihkanInput(); cout << "Input tidak valid." << endl; return; }
    dataBus[jumlahData] = b;
    jumlahData++;
    sudahUrut = false;
    cout << "Data berhasil ditambahkan." << endl;
}

int main() {
    int pilih;
    do {
        cout << "\n===== MENU DATA BUS ANTARKOTA =====" << endl;
        cout << "1. Tampilkan data" << endl;
        cout << "2. Sorting dan Searching" << endl;
        cout << "3. Queue" << endl;
        cout << "4. Tambah Data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;
        if (cin.fail()) { bersihkanInput(); pilih = -1; }

        switch (pilih) {
            case 1: tampilkanData(); break;
            case 2: menuSortingSearching(); break;
            case 3: menuQueue(); break;
            case 4: tambahdata(); break;
            case 0: cout << "Program selesai" << endl; break;
            default: cout << "Menu tidak valid." << endl;
        }
    } while (pilih != 0);
    return 0;
}
void bubbleSortKode() {
    for (int i = 0; i < jumlahData - 1; i++) {
        bool tukar = false;
        for (int j = 0; j < jumlahData - 1 - i; j++) {
            if (dataBus[j].kode > dataBus[j + 1].kode) {
                Bus temp = dataBus[j];
                dataBus[j] = dataBus[j + 1];
                dataBus[j + 1] = temp;
                tukar = true;
            }
        }
        if (!tukar) break;
    }
    sudahUrut = true;
}

int binarySearchKode(int kode) {
    int kiri = 0, kanan = jumlahData - 1;
    while (kiri <= kanan) {
        int mid = (kiri + kanan) / 2;
        if (dataBus[mid].kode == kode) return mid;
        else if (dataBus[mid].kode < kode) kiri = mid + 1;
        else kanan = mid - 1;
    }
    return -1;
}

void menuSortingSearching() {
    int pilih;
    do {
        cout << "\n--- SORTING DAN SEARCHING ---" << endl;
        cout << "1. Urutkan data (Bubble Sort)" << endl;
        cout << "2. Cari data berdasarkan Kode (Binary Search)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pilih;
        if (cin.fail()) { bersihkanInput(); pilih = -1; }

        if (pilih == 1) {
            cout << "\nData sebelum diurutkan:";
            tampilkanData();
            bubbleSortKode();
            cout << "\nData setelah diurutkan berdasarkan kode:";
            tampilkanData();
        } else if (pilih == 2) {
            if (!sudahUrut) {
                cout << "Data belum diurutkan" << endl;
            } else {
                int kode;
                cout << "Masukkan kode bus: ";
                cin >> kode;
                int idx = binarySearchKode(kode);
                if (idx == -1) {
                    cout << "Kode bus tidak ditemukan" << endl;
                } else {
                    cout << "Indeks       : " << idx << endl;
                    cout << "Tujuan       : " << dataBus[idx].tujuan << endl;
                    cout << "Sisa kursi   : " << dataBus[idx].kursi << endl;
                    cout << "Tahun armada : " << dataBus[idx].tahun << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}
Bus antrean[KAP_QUEUE];
int qFront = 0;
int qRear = -1;

bool queuePenuh()  { return qRear == KAP_QUEUE - 1; }
bool queueKosong() { return qFront > qRear; }

void enqueue(int kode) {
    if (queuePenuh()) {
        cout << "Queue penuh" << endl;
        return;
    }
    int idx = cariLinear(kode);
    if (idx == -1) {
        cout << "Data tidak ditemukan" << endl;
        return;
    }
    qRear++;
    antrean[qRear] = dataBus[idx];
    cout << "Enqueue berhasil: kode " << antrean[qRear].kode
         << " - " << antrean[qRear].tujuan << endl;
}

void dequeue() {
    if (queueKosong()) {
        cout << "Queue kosong" << endl;
        return;
    }
    cout << "Dequeue berhasil. Data keluar: kode " << antrean[qFront].kode
         << " - " << antrean[qFront].tujuan << endl;
    qFront++;
}

void tampilkanQueue() {
    if (queueKosong()) {
        cout << "Queue kosong" << endl;
        return;
    }
    cout << "Isi queue (front ke rear):" << endl;
    for (int i = qFront; i <= qRear; i++) {
        cout << "  " << antrean[i].kode << " - " << antrean[i].tujuan
             << " | kursi " << antrean[i].kursi
             << " | tahun " << antrean[i].tahun << endl;
    }
    cout << "Front : " << antrean[qFront].kode << " - " << antrean[qFront].tujuan << endl;
    cout << "Rear  : " << antrean[qRear].kode << " - " << antrean[qRear].tujuan << endl;
}

void menuQueue() {
    int pilih;
    do {
        cout << "\n--- QUEUE ---" << endl;
        cout << "1. Enqueue (input Kode)" << endl;
        cout << "2. Dequeue" << endl;
        cout << "3. Tampilkan queue" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pilih;
        if (cin.fail()) { bersihkanInput(); pilih = -1; }

        if (pilih == 1) {
            int kode;
            cout << "Masukkan kode bus: ";
            cin >> kode;
            enqueue(kode);
        } else if (pilih == 2) {
            dequeue();
        } else if (pilih == 3) {
            tampilkanQueue();
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}
