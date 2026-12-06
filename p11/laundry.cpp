#include <iostream>
#include <limits>
#include <string>

using namespace std;

int bacaAngka(const string& pesan, int minVal, int maxVal);
double bacaBerat();
int hitungBiaya(double berat);
void tampilkanData(const string nama[], const double berat[], const int biaya[],
                   const int status[], int jumlah);
void tambahCucian(string nama[], double berat[], int biaya[], int status[],
                  int& jumlah, int maks);
void ubahStatus(const string nama[], const double berat[], const int biaya[],
                int status[], int jumlah);
void lihatRekap(const double berat[], const int biaya[], const int status[], int jumlah);

int main() {
    constexpr int MAKS = 20;
    string nama[MAKS];
    double berat[MAKS]{};
    int biaya[MAKS]{};
    int status[MAKS]{}; // 1=Proses, 2=Selesai, 3=Diambil
    int jumlah = 0;
    int menu = 0;

    do {
        cout << "\n=== KASIR LAUNDRY (Tarif Rp7.000/kg) ===\n";
        cout << "1. Terima cucian\n";
        cout << "2. Ubah status cucian\n";
        cout << "3. Lihat daftar cucian\n";
        cout << "4. Rekap harian\n";
        cout << "0. Keluar\n";
        menu = bacaAngka("Pilih menu: ", 0, 4);

        if (menu == 1) tambahCucian(nama, berat, biaya, status, jumlah, MAKS);
        else if (menu == 2) ubahStatus(nama, berat, biaya, status, jumlah);
        else if (menu == 3) tampilkanData(nama, berat, biaya, status, jumlah);
        else if (menu == 4) lihatRekap(berat, biaya, status, jumlah);
    } while (menu != 0);

    cout << "Program selesai.\n";
    return 0;
}

int bacaAngka(const string& pesan, int minVal, int maxVal) {
    int x = 0;
    while (true) {
        cout << pesan;
        if (cin >> x && x >= minVal && x <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Input tidak valid. Masukkan angka " << minVal << " sampai " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double bacaBerat() {
    double b = 0.0;
    while (true) {
        cout << "Berat cucian (kg): ";
        if (cin >> b && b > 0.0 && b <= 100.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return b;
        }
        cout << "Berat tidak valid. Masukkan angka lebih dari 0 dan maksimal 100.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int hitungBiaya(double berat) {
    constexpr int TARIF_PER_KG = 7000;
    return static_cast<int>(berat * TARIF_PER_KG + 0.5);
}

void tampilkanData(const string nama[], const double berat[], const int biaya[],
                   const int status[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data cucian.\n";
        return;
    }
    cout << "\n--- Daftar Cucian ---\n";
    for (int i = 0; i < jumlah; ++i) {
        string st = (status[i] == 1) ? "Proses" : (status[i] == 2) ? "Selesai" : "Diambil";
        cout << (i + 1) << ". " << nama[i]
             << " | " << berat[i] << " kg"
             << " | Rp" << biaya[i]
             << " | " << st << "\n";
    }
}

void tambahCucian(string nama[], double berat[], int biaya[], int status[],
                  int& jumlah, int maks) {
    if (jumlah >= maks) {
        cout << "Kapasitas pesanan sudah penuh (" << maks << ").\n";
        return;
    }
    cout << "Nama pelanggan: ";
    getline(cin >> ws, nama[jumlah]);
    berat[jumlah] = bacaBerat();
    biaya[jumlah] = hitungBiaya(berat[jumlah]);
    status[jumlah] = 1;
    ++jumlah;
    cout << "Cucian tercatat. Estimasi biaya: Rp" << biaya[jumlah - 1] << "\n";
}

void ubahStatus(const string nama[], const double berat[], const int biaya[],
                int status[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada cucian untuk diubah statusnya.\n";
        return;
    }
    tampilkanData(nama, berat, biaya, status, jumlah);
    int idx = bacaAngka("Nomor cucian: ", 1, jumlah) - 1;
    cout << "Status baru: 1=Proses, 2=Selesai, 3=Diambil\n";
    status[idx] = bacaAngka("Pilih status: ", 1, 3);
    cout << "Status pesanan " << nama[idx] << " berhasil diperbarui.\n";
}

void lihatRekap(const double berat[], const int biaya[], const int status[], int jumlah) {
    int proses = 0, selesai = 0, diambil = 0, totalBiaya = 0;
    double totalKg = 0.0;

    for (int i = 0; i < jumlah; ++i) {
        totalKg += berat[i];
        totalBiaya += biaya[i];
        if (status[i] == 1) ++proses;
        else if (status[i] == 2) ++selesai;
        else if (status[i] == 3) ++diambil;
    }

    cout << "\n--- Rekap Harian ---\n";
    cout << "Total pesanan : " << jumlah << "\n";
    cout << "Total berat   : " << totalKg << " kg\n";
    cout << "Proses        : " << proses << "\n";
    cout << "Selesai       : " << selesai << "\n";
    cout << "Diambil       : " << diambil << "\n";
    cout << "Total biaya   : Rp" << totalBiaya << "\n";
}