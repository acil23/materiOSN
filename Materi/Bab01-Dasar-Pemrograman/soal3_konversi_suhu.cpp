#include <bits/stdc++.h>
using namespace std;

// Fungsi konversi suhu
double celsiusToFahrenheit(double celsius) {
    return (9.0/5.0) * celsius + 32;
}

double celsiusToKelvin(double celsius) {
    return celsius + 273.15;
}

double celsiusToReamur(double celsius) {
    return (4.0/5.0) * celsius;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Input suhu Celsius
    double celsius;
    cout << "Masukkan suhu dalam Celsius: ";
    cin >> celsius;
    
    // Konversi ke semua skala
    double fahrenheit = celsiusToFahrenheit(celsius);
    double kelvin = celsiusToKelvin(celsius);
    double reamur = celsiusToReamur(celsius);
    
    // Output hasil konversi
    cout << fixed << setprecision(2);
    cout << "\n=== KONVERSI SUHU ===" << endl;
    cout << "Celsius    : " << celsius << "°C" << endl;
    cout << "Fahrenheit : " << fahrenheit << "°F" << endl;
    cout << "Kelvin     : " << kelvin << " K" << endl;
    cout << "Reamur     : " << reamur << "°R" << endl;
    
    return 0;
}