#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int digit;
    cout << "Masukkan digit (0-9): ";
    cin >> digit;
    
    // Validasi input
    if (digit < 0 || digit > 9) {
        cout << "Input tidak valid! Masukkan digit 0-9." << endl;
        return 0;
    }
    
    // Konversi menggunakan switch-case
    switch (digit) {
        case 0:
            cout << "nol" << endl;
            break;
        case 1:
            cout << "satu" << endl;
            break;
        case 2:
            cout << "dua" << endl;
            break;
        case 3:
            cout << "tiga" << endl;
            break;
        case 4:
            cout << "empat" << endl;
            break;
        case 5:
            cout << "lima" << endl;
            break;
        case 6:
            cout << "enam" << endl;
            break;
        case 7:
            cout << "tujuh" << endl;
            break;
        case 8:
            cout << "delapan" << endl;
            break;
        case 9:
            cout << "sembilan" << endl;
            break;
    }
    
    return 0;
}

// Alternative implementation using array:
/*
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string angkaKata[] = {"nol", "satu", "dua", "tiga", "empat", 
                          "lima", "enam", "tujuh", "delapan", "sembilan"};
    
    int digit;
    cin >> digit;
    
    if (digit >= 0 && digit <= 9) {
        cout << angkaKata[digit] << endl;
    } else {
        cout << "Input tidak valid!" << endl;
    }
    
    return 0;
}
*/