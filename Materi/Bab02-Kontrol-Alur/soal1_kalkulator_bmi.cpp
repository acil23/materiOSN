#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    double tinggi_cm, berat_kg;
    cout << "Masukkan tinggi (cm): ";
    cin >> tinggi_cm;
    cout << "Masukkan berat (kg): ";
    cin >> berat_kg;
    
    // Konversi tinggi ke meter
    double tinggi_m = tinggi_cm / 100.0;
    
    // Hitung BMI
    double bmi = berat_kg / (tinggi_m * tinggi_m);
    
    // Tentukan kategori
    string kategori;
    if (bmi < 18.5) {
        kategori = "Underweight";
    } else if (bmi < 25.0) {
        kategori = "Normal";
    } else if (bmi < 30.0) {
        kategori = "Overweight";
    } else {
        kategori = "Obese";
    }
    
    // Output hasil
    cout << fixed << setprecision(2);
    cout << "BMI: " << bmi << endl;
    cout << "Kategori: " << kategori << endl;
    
    // Bonus: Saran kesehatan
    if (kategori == "Normal") {
        cout << "Pertahankan berat badan ideal!" << endl;
    } else if (kategori == "Underweight") {
        cout << "Disarankan menambah berat badan." << endl;
    } else {
        cout << "Disarankan menurunkan berat badan." << endl;
    }
    
    return 0;
}