#include <bits/stdc++.h>
using namespace std;

bool isKabisat(int tahun) {
    // Aturan tahun kabisat:
    // 1. Habis dibagi 4 DAN
    // 2. (Tidak habis dibagi 100 ATAU habis dibagi 400)
    
    return (tahun % 4 == 0) && (tahun % 100 != 0 || tahun % 400 == 0);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int tahun;
    cout << "Masukkan tahun: ";
    cin >> tahun;
    
    if (isKabisat(tahun)) {
        cout << "KABISAT" << endl;
    } else {
        cout << "BUKAN KABISAT" << endl;
    }
    
    // Bonus: Informasi tambahan
    cout << "Informasi: ";
    if (tahun % 4 != 0) {
        cout << "Tidak habis dibagi 4" << endl;
    } else if (tahun % 100 == 0 && tahun % 400 != 0) {
        cout << "Habis dibagi 100 tapi tidak 400" << endl;
    } else {
        cout << "Memenuhi semua syarat kabisat" << endl;
    }
    
    return 0;
}