#include <bits/stdc++.h>
using namespace std;

long long factorial(int n) {
    if (n == 0 || n == 1) return 1;
    
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Alternative: Recursive approach
long long factorialRecursive(int n) {
    if (n == 0 || n == 1) return 1;
    return n * factorialRecursive(n - 1);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cout << "Masukkan bilangan n: ";
    cin >> n;
    
    // Validasi input
    if (n < 0) {
        cout << "Faktorial tidak terdefinisi untuk bilangan negatif!" << endl;
        return 0;
    }
    
    if (n > 20) {
        cout << "Warning: Faktorial untuk n > 20 akan overflow!" << endl;
    }
    
    long long result = factorial(n);
    
    cout << n << "! = ";
    
    // Show calculation process for small n
    if (n <= 10) {
        if (n == 0 || n == 1) {
            cout << "1";
        } else {
            for (int i = 1; i <= n; i++) {
                cout << i;
                if (i < n) cout << " × ";
            }
        }
        cout << " = ";
    }
    
    cout << result << endl;
    
    // Bonus: Show some factorial properties
    if (n >= 2) {
        cout << "\nBonus info:" << endl;
        cout << "- " << n << "! = " << n << " × " << (n-1) << "! = " << n << " × " << factorial(n-1) << endl;
        cout << "- Jumlah digit: " << to_string(result).length() << endl;
    }
    
    return 0;
}