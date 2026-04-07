#include <bits/stdc++.h>
using namespace std;

void fibonacciSequence(int n) {
    if (n <= 0) return;
    
    vector<long long> fib(n);
    
    // Base cases
    fib[0] = 0;
    if (n > 1) fib[1] = 1;
    
    // Generate sequence
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
    
    // Print sequence
    cout << "Fibonacci sequence (" << n << " bilangan):" << endl;
    for (int i = 0; i < n; i++) {
        cout << fib[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;
    
    // Bonus: Show pattern
    if (n > 2) {
        cout << "\nPola pembentukan:" << endl;
        for (int i = 2; i < min(n, 8); i++) {
            cout << "F(" << i << ") = F(" << i-1 << ") + F(" << i-2 << ") = " 
                 << fib[i-1] << " + " << fib[i-2] << " = " << fib[i] << endl;
        }
    }
}

// Alternative: Space-optimized version (O(1) space)
void fibonacciOptimized(int n) {
    if (n <= 0) return;
    
    cout << "\nSpace-optimized version:" << endl;
    
    if (n >= 1) {
        cout << "0";
        if (n == 1) {
            cout << endl;
            return;
        }
    }
    
    long long prev2 = 0, prev1 = 1;
    cout << ", 1";
    
    for (int i = 3; i <= n; i++) {
        long long curr = prev1 + prev2;
        cout << ", " << curr;
        prev2 = prev1;
        prev1 = curr;
    }
    cout << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cout << "Masukkan n (jumlah bilangan Fibonacci): ";
    cin >> n;
    
    if (n <= 0) {
        cout << "n harus bilangan positif!" << endl;
        return 0;
    }
    
    if (n > 30) {
        cout << "Warning: Fibonacci untuk n > 30 akan sangat besar!" << endl;
    }
    
    fibonacciSequence(n);
    
    if (n <= 15) {
        fibonacciOptimized(n);
    }
    
    // Bonus: Fibonacci properties
    if (n >= 5) {
        cout << "\nFun facts about Fibonacci:" << endl;
        cout << "- Setiap bilangan ke-3 habis dibagi 2" << endl;
        cout << "- Setiap bilangan ke-4 habis dibagi 3" << endl;
        cout << "- Rasio F(n+1)/F(n) mendekati Golden Ratio (1.618...)" << endl;
    }
    
    return 0;
}