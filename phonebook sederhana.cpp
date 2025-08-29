#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Kontak {
    string nama;
    string nomor;
};

vector<Kontak> daftarKontak;

// Fungsi simpan ke file
void simpanKeFile() {
    ofstream file("kontak.txt");
    for (auto &k : daftarKontak) {
        file << k.nama << "," << k.nomor << endl;
    }
    file.close();
}

// Fungsi load dari file
void loadDariFile() {
    ifstream file("kontak.txt");
    string line;
    while (getline(file, line)) {
        size_t pos = line.find(",");
        if (pos != string::npos) {
            Kontak k;
            k.nama = line.substr(0, pos);
            k.nomor = line.substr(pos + 1);
            daftarKontak.push_back(k);
        }
    }
    file.close();
}

// Tambah kontak
void tambahKontak() {
    Kontak k;
    cout << "Masukkan nama: ";
    cin.ignore();
    getline(cin, k.nama);
    cout << "Masukkan nomor HP: ";
    getline(cin, k.nomor);

    daftarKontak.push_back(k);
    cout << "Kontak berhasil ditambahkan!\n";
    simpanKeFile();
}

// Lihat semua kontak
void tampilkanKontak() {
    if (daftarKontak.empty()) {
        cout << "Belum ada kontak tersimpan.\n";
        return;
    }
    cout << "\n=== Daftar Kontak ===\n";
    for (int i = 0; i < daftarKontak.size(); i++) {
        cout << i + 1 << ". " << daftarKontak[i].nama << " - " << daftarKontak[i].nomor << endl;
    }
}

// Cari kontak
void cariKontak() {
    string keyword;
    cout << "Masukkan nama yang dicari: ";
    cin.ignore();
    getline(cin, keyword);

    bool ditemukan = false;
    for (auto &k : daftarKontak) {
        if (k.nama.find(keyword) != string::npos) {
            cout << "Ditemukan: " << k.nama << " - " << k.nomor << endl;
            ditemukan = true;
        }
    }
    if (!ditemukan) cout << "Kontak tidak ditemukan.\n";
}

int main() {
    loadDariFile(); // load data saat awal
    int pilihan;

    do {
        cout << "\n=== Sistem Manajemen Kontak ===\n";
        cout << "1. Tambah Kontak\n";
        cout << "2. Lihat Semua Kontak\n";
        cout << "3. Cari Kontak\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahKontak(); break;
            case 2: tampilkanKontak(); break;
            case 3: cariKontak(); break;
            case 4: cout << "Keluar..."; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 4);

    return 0;
}
