#include <bits/stdc++.h>
using namespace std;

long long hitungPajak(long long penghasilan) {
    long long pajak = 0;
    
    // Bracket 1: 0 - 50 juta (0%)
    if (penghasilan <= 50000000) {
        return 0;
    }
    
    // Bracket 2: 50 - 100 juta (10%)
    if (penghasilan <= 100000000) {
        pajak += (penghasilan - 50000000) * 0.10;
    } else {
        pajak += 50000000 * 0.10;  // 50 juta × 10% = 5 juta
        
        // Bracket 3: 100 - 500 juta (20%)
        if (penghasilan <= 500000000) {
            pajak += (penghasilan - 100000000) * 0.20;
        } else {
            pajak += 400000000 * 0.20;  // 400 juta × 20% = 80 juta
            
            // Bracket 4: > 500 juta (30%)
            pajak += (penghasilan - 500000000) * 0.30;
        }
    }
    
    return pajak;
}

void tampilkanBreakdown(long long penghasilan) {
    cout << "\n=== BREAKDOWN PERHITUNGAN PAJAK ===" << endl;
    cout << "Penghasilan: Rp " << penghasilan << endl;
    cout << "\nCalculation:" << endl;
    
    if (penghasilan <= 50000000) {
        cout << "- Rp 0 - 50.000.000 (0%): Rp 0" << endl;
    } else {
        cout << "- Rp 0 - 50.000.000 (0%): Rp 0" << endl;
        
        if (penghasilan <= 100000000) {
            long long bracket2 = penghasilan - 50000000;
            long long pajak2 = bracket2 * 0.10;
            cout << "- Rp 50.000.001 - " << penghasilan << " (10%): Rp " << pajak2 << endl;
        } else {
            cout << "- Rp 50.000.001 - 100.000.000 (10%): Rp 5.000.000" << endl;
            
            if (penghasilan <= 500000000) {
                long long bracket3 = penghasilan - 100000000;
                long long pajak3 = bracket3 * 0.20;
                cout << "- Rp 100.000.001 - " << penghasilan << " (20%): Rp " << pajak3 << endl;
            } else {
                cout << "- Rp 100.000.001 - 500.000.000 (20%): Rp 80.000.000" << endl;
                
                long long bracket4 = penghasilan - 500000000;
                long long pajak4 = bracket4 * 0.30;
                cout << "- Rp 500.000.001 - " << penghasilan << " (30%): Rp " << pajak4 << endl;
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long penghasilan;
    cout << "Masukkan penghasilan tahunan (Rp): ";
    cin >> penghasilan;
    
    if (penghasilan < 0) {
        cout << "Penghasilan tidak valid!" << endl;
        return 0;
    }
    
    long long pajak = hitungPajak(penghasilan);
    
    cout << fixed << setprecision(0);
    cout << "\n=== HASIL PERHITUNGAN ===" << endl;
    cout << "Penghasilan tahunan: Rp " << penghasilan << endl;
    cout << "Pajak yang harus dibayar: Rp " << pajak << endl;
    
    if (penghasilan > 0) {
        double persentase = (double)pajak / penghasilan * 100;
        cout << "Effective tax rate: " << fixed << setprecision(2) << persentase << "%" << endl;
    }
    
    tampilkanBreakdown(penghasilan);
    
    return 0;
}