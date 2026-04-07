#include <bits/stdc++.h>
using namespace std;

// Fungsi untuk menghitung diagonal dengan teorema Pythagoras
double hitungDiagonal(double p, double l) {
    return sqrt(p * p + l * l);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    double panjang, lebar;
    cin >> panjang >> lebar;
    
    // Hitung properties persegi panjang
    double keliling = 2 * (panjang + lebar);
    double luas = panjang * lebar;
    double diagonal = hitungDiagonal(panjang, lebar);
    
    // Cek apakah persegi
    string bentuk = (panjang == lebar) ? "Persegi" : "Persegi Panjang";
    
    // Output dengan format yang rapi
    cout << "Keliling: " << (int)keliling << endl;
    cout << "Luas: " << (int)luas << endl;
    cout << fixed << setprecision(2);
    cout << "Diagonal: " << diagonal << endl;
    cout << "Bentuk: " << bentuk << endl;
    
    return 0;
}