#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

// Struktur data untuk menyimpan item belanja
struct ItemBelanja {
    string nama;
    int harga;
    int jumlah;
    int subtotal;
};

// 1. Prosedur Tanpa Parameter
// Menampilkan daftar barang yang tersedia di toko
void tampilkanDaftarBarang() {
    cout << "=========================================\n";
    cout << "         DAFTAR BARANG TOKO JAYA         \n";
    cout << "=========================================\n";
    cout << " 1. Sarden  : Rp 15.000\n";
    cout << " 2. Sabun   : Rp  5.000\n";
    cout << " 3. Minyak  : Rp 28.000\n";
    cout << "=========================================\n";
}

// 2. Fungsi Dengan Parameter & Nilai Balik
// Menghitung besaran diskon berdasarkan total belanja
double hitungDiskon(int total) {
    // 5. Percabangan: Diskon 10% jika belanja di atas Rp 100.000
    if (total >= 100000) {
        return total * 0.10;
    } else if (total >= 50000) { // Diskon 5% jika belanja di atas Rp 500.000
        return total * 0.05;
    }
    return 0;
}

// 3. Fungsi Dengan Parameter & Nilai Balik
// Menghitung pajak PPn (11%) setelah dikurangi diskon
double hitungPajak(int total, double diskon) {
    return (total - diskon) * 0.11;
}

// 4. Prosedur Dengan Parameter
// Mencetak struk belanja secara rapi ke layar
void cetakStruk(const vector<ItemBelanja>& keranjang, int total, double diskon, double pajak, int bayar) {
    // Fitur Tambahan: Cetak Tanggal Transaksi Otomatis
    time_t sekarang = time(0);
    char* dt = ctime(&sekarang);

    cout << "\n\n=========================================\n";
    cout << "               STRUK PEMBELIAN           \n";
    cout << "                  TOKO JAYA              \n";
    cout << "=========================================\n";
    cout << " Waktu: " << dt;
    cout << "-----------------------------------------\n";
    cout << left << setw(15) << "Barang" << setw(10) << "Harga" << setw(8) << "Jumlah" << "Total\n";
    cout << "-----------------------------------------\n";
    
    for (const auto& item : keranjang) {
        cout << left << setw(15) << item.nama 
             << "Rp" << setw(8) << item.harga 
             << setw(8) << item.jumlah 
             << "Rp" << item.subtotal << "\n";
    }
    
    double totalAkhir = total - diskon + pajak;
    
    cout << "-----------------------------------------\n";
    cout << right << setw(30) << "Total Kotor : Rp" << total << "\n";
    cout << right << setw(30) << "Diskon      : Rp" << diskon << "\n";
    cout << right << setw(30) << "Pajak (11%) : Rp" << pajak << "\n";
    cout << "-----------------------------------------\n";
    cout << right << setw(30) << "Total Akhir : Rp" << totalAkhir << "\n";
    cout << right << setw(30) << "Tunai       : Rp" << bayar << "\n";
    cout << right << setw(30) << "Kembalian   : Rp" << bayar - totalAkhir << "\n";
    cout << "=========================================\n";
    cout << "       Terima Kasih Atas Kunjungan Anda  \n";
    cout << "=========================================\n\n";
}

int main() {
    vector<ItemBelanja> keranjang;
    int pilihan, jumlah;
    char lanjut;
    int totalBelanja = 0;

    cout << "Selamat Datang di Program Kasir Toko Jaya\n";

    // Fitur Tambahan: Menu Transaksi Berulang (Perulangan do-while)
    do {
        tampilkanDaftarBarang();
        cout << "Pilih nomor barang (1-3): ";
        cin >> pilihan;
        cout << "Masukkan jumlah barang  : ";
        cin >> jumlah;

        ItemBelanja item;
        // 5. Percabangan: Menentukan barang berdasarkan input user
        if (pilihan == 1) {
            item.nama = "Sarden";
            item.harga = 15000;
        } else if (pilihan == 2) {
            item.nama = "Sabun";
            item.harga = 5000;
        } else if (pilihan == 3) {
            item.nama = "Minyak";
            item.harga = 28000;
        } else {
            cout << "Pilihan barang tidak valid!\n";
            continue; 
        }

        item.jumlah = jumlah;
        item.subtotal = item.harga * item.jumlah;
        
        // Simpan ke keranjang belanja
        keranjang.push_back(item);
        totalBelanja += item.subtotal;

        cout << "Apakah ada barang lain yang ingin dibeli? (y/n): ";
        cin >> lanjut;
        cout << "\n";

    } while (lanjut == 'y' || lanjut == 'Y');

    // Hitung finansial menggunakan fungsi yang tersedia
    double diskon = hitungDiskon(totalBelanja);
    double pajak = hitungPajak(totalBelanja, diskon);
    double totalAkhir = totalBelanja - diskon + pajak;

    // Proses Pembayaran
    int uangBayar;
    cout << "Total yang harus dibayar: Rp" << totalAkhir << "\n";
    
    // 5. Percabangan: Validasi uang pembayaran agar tidak kurang
    do {
        cout << "Masukkan uang pembayaran: Rp";
        cin >> uangBayar;
        if (uangBayar < totalAkhir) {
            cout << "Uang Anda kurang! Silakan masukkan nominal yang cukup.\n";
        }
    } while (uangBayar < totalAkhir);

    // Cetak struk menggunakan prosedur dengan parameter
    cetakStruk(keranjang, totalBelanja, diskon, pajak, uangBayar);

    return 0;
}
