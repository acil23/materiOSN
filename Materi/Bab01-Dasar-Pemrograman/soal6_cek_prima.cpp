#include <bits/stdc++.h>
using namespace std;

// Fungsi untuk cek bilangan prima
bool isPrima(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    
    // Cek pembagi dari 3 sampai sqrt(n)
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    if (isPrima(n)) {
        cout << "PRIMA" << endl;
    } else {
        cout << "BUKAN PRIMA" << endl;
    }
    
    return 0;
}