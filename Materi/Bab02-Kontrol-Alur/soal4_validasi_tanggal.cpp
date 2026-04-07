#include <bits/stdc++.h>
using namespace std;

bool isKabisat(int tahun) {
    return (tahun % 4 == 0) && (tahun % 100 != 0 || tahun % 400 == 0);
}

int getDaysInMonth(int bulan, int tahun) {
    switch (bulan) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isKabisat(tahun) ? 29 : 28;
        default:
            return 0; // Invalid month
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int tanggal, bulan, tahun;
    cout << "Masukkan tanggal bulan tahun: ";
    cin >> tanggal >> bulan >> tahun;
    
    // Validasi bulan
    if (bulan < 1 || bulan > 12) {
        cout << "INVALID - Bulan harus 1-12" << endl;
        return 0;
    }
    
    // Validasi tahun (asumsi > 0)
    if (tahun <= 0) {
        cout << "INVALID - Tahun harus positif" << endl;
        return 0;
    }
    
    // Validasi tanggal
    int maxDays = getDaysInMonth(bulan, tahun);
    if (tanggal < 1 || tanggal > maxDays) {
        cout << "INVALID - ";
        
        string namaBulan[] = {"", "Januari", "Februari", "Maret", 
                              "April", "Mei", "Juni", "Juli", 
                              "Agustus", "September", "Oktober", 
                              "November", "Desember"};
        
        cout << namaBulan[bulan] << " " << tahun 
             << " hanya memiliki " << maxDays << " hari" << endl;
        return 0;
    }
    
    cout << "VALID" << endl;
    
    // Bonus: Informasi tambahan
    if (bulan == 2 && tanggal == 29) {
        cout << "Catatan: Tanggal 29 Februari di tahun kabisat" << endl;
    }
    
    return 0;
}