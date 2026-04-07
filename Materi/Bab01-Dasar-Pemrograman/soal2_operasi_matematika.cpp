#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Input dua bilangan
    int a, b;
    cout << "Masukkan bilangan a: ";
    cin >> a;
    cout << "Masukkan bilangan b: ";
    cin >> b;
    
    // Operasi matematika
    cout << "\n=== HASIL OPERASI ===" << endl;
    cout << "Penjumlahan: " << a << " + " << b << " = " << (a + b) << endl;
    cout << "Pengurangan: " << a << " - " << b << " = " << (a - b) << endl;
    cout << "Perkalian: " << a << " × " << b << " = " << (a * b) << endl;
    
    // Pembagian (hati-hati dengan tipe data!)
    if (b != 0) {
        cout << fixed << setprecision(2);
        cout << "Pembagian: " << a << " ÷ " << b << " = " << (double)a / b << endl;
        cout << "Sisa bagi: " << a << " % " << b << " = " << (a % b) << endl;
    } else {
        cout << "Pembagian: Tidak dapat dibagi dengan 0!" << endl;
        cout << "Sisa bagi: Tidak dapat dihitung!" << endl;
    }
    
    return 0;
}