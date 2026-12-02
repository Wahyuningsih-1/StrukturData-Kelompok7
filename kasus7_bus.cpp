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
    {708, "Makassar - Maros",      20, 2021},
    {731, "Makassar - Bone",        8, 2023},
    {715, "Makassar - Bulukumba",  15, 2022},
    {702, "Makassar - Gowa",       25, 2020},
    {727, "Makassar - Palopo",      5, 2024},
    {719, "Makassar - Sinjai",     10, 2022},
    {711, "Makassar - Takalar",    18, 2023}
};

int jumlahData = 8;
bool sudahUrut = false;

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
