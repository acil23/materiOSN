#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    char ch;
    cout << "Masukkan karakter: ";
    cin >> ch;
    
    cout << "Karakter '" << ch << "' adalah: ";
    
    if (ch >= 'A' && ch <= 'Z') {
        cout << "Huruf kapital" << endl;
        cout << "ASCII: " << (int)ch << endl;
    } else if (ch >= 'a' && ch <= 'z') {
        cout << "Huruf kecil" << endl;
        cout << "ASCII: " << (int)ch << endl;
        cout << "Versi kapital: " << (char)(ch - 32) << endl;
    } else if (ch >= '0' && ch <= '9') {
        cout << "Angka" << endl;
        cout << "Nilai numerik: " << (ch - '0') << endl;
    } else {
        // Cek operator matematika
        switch (ch) {
            case '+':
                cout << "Operator penjumlahan" << endl;
                break;
            case '-':
                cout << "Operator pengurangan" << endl;
                break;
            case '*':
                cout << "Operator perkalian" << endl;
                break;
            case '/':
                cout << "Operator pembagian" << endl;
                break;
            case '%':
                cout << "Operator modulo" << endl;
                break;
            default:
                cout << "Simbol lainnya" << endl;
                break;
        }
        cout << "ASCII: " << (int)ch << endl;
    }
    
    return 0;
}