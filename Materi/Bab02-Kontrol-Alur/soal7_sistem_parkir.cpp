#include <bits/stdc++.h>
using namespace std;

int hitungTarifMobil(int jam) {
    const int TARIF_PERTAMA = 5000;
    const int TARIF_LANJUTAN = 3000;
    const int MAKSIMAL_TARIF = 20000;
    
    if (jam <= 0) return 0;
    
    int total = TARIF_PERTAMA;  // Jam pertama
    
    if (jam > 1) {
        total += (jam - 1) * TARIF_LANJUTAN;  // Jam berikutnya
    }
    
    // Apply maksimal tarif
    return min(total, MAKSIMAL_TARIF);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    char jenisKendaraan;
    int lamaParkir;
    
    cout << "Masukkan jenis kendaraan (M/C) dan lama parkir (jam): ";
    cin >> jenisKendaraan >> lamaParkir;
    
    // Validasi input
    if (lamaParkir < 0) {
        cout << "Lama parkir tidak valid!" << endl;
        return 0;
    }
    
    int tarif = 0;
    
    switch (jenisKendaraan) {
        case 'M':
        case 'm':
            tarif = (lamaParkir > 0) ? 2000 : 0;
            cout << "Jenis: Motor" << endl;
            break;
            
        case 'C':
        case 'c':
            tarif = hitungTarifMobil(lamaParkir);
            cout << "Jenis: Mobil" << endl;
            break;
            
        default:
            cout << "Jenis kendaraan tidak valid! (M untuk Motor, C untuk Mobil)" << endl;
            return 0;
    }
    
    cout << "Lama parkir: " << lamaParkir << " jam" << endl;
    cout << "Total tarif: Rp " << tarif << endl;
    
    // Bonus: Breakdown perhitungan untuk mobil
    if ((jenisKendaraan == 'C' || jenisKendaraan == 'c') && lamaParkir > 0) {
        cout << "\nBreakdown:" << endl;
        cout << "- Jam pertama: Rp 5.000" << endl;
        
        if (lamaParkir > 1) {
            int jamLanjutan = lamaParkir - 1;
            int tarifLanjutan = jamLanjutan * 3000;
            cout << "- " << jamLanjutan << " jam berikutnya: Rp " << tarifLanjutan << endl;
            
            int totalSebelumMaks = 5000 + tarifLanjutan;
            if (totalSebelumMaks > 20000) {
                cout << "- Maksimal tarif berlaku: Rp 20.000" << endl;
            }
        }
    }
    
    return 0;
}