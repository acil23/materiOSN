#include <bits/stdc++.h>
using namespace std;

bool isPrimeSlow(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// Sieve of Eratosthenes - More efficient for multiple queries
vector<bool> sieveOfEratosthenes(int max_n) {
    vector<bool> isPrime(max_n + 1, true);
    isPrime[0] = isPrime[1] = false;
    
    for (int i = 2; i * i <= max_n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= max_n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}

int countPrimesInRange(int a, int b) {
    int count = 0;
    vector<int> primes;
    
    for (int i = a; i <= b; i++) {
        if (isPrimeSlow(i)) {
            count++;
            primes.push_back(i);
        }
    }
    
    // Show primes for small ranges
    if (b - a <= 50 && count <= 20) {
        cout << "Bilangan prima dalam range [" << a << ", " << b << "]:" << endl;
        for (int i = 0; i < primes.size(); i++) {
            cout << primes[i];
            if (i < primes.size() - 1) cout << ", ";
        }
        cout << endl;
    }
    
    return count;
}

int countPrimesUsingSieve(int a, int b) {
    vector<bool> isPrime = sieveOfEratosthenes(b);
    
    int count = 0;
    vector<int> primes;
    
    for (int i = a; i <= b; i++) {
        if (isPrime[i]) {
            count++;
            primes.push_back(i);
        }
    }
    
    // Show primes for small ranges
    if (b - a <= 50 && count <= 20) {
        cout << "Bilangan prima (menggunakan Sieve):" << endl;
        for (int i = 0; i < primes.size(); i++) {
            cout << primes[i];
            if (i < primes.size() - 1) cout << ", ";
        }
        cout << endl;
    }
    
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int a, b;
    cout << "Masukkan range [a, b]: ";
    cin >> a >> b;
    
    if (a > b) {
        cout << "Range tidak valid! a harus <= b" << endl;
        return 0;
    }
    
    if (a < 1) {
        cout << "Range dimulai dari 1 (bilangan prima terkecil adalah 2)" << endl;
        a = 1;
    }
    
    cout << "\n=== HASIL PENCARIAN PRIMA ===" << endl;
    cout << "Range: [" << a << ", " << b << "]" << endl;
    
    // Method 1: Brute force (good for small ranges)
    auto start1 = chrono::high_resolution_clock::now();
    int count1 = countPrimesInRange(a, b);
    auto end1 = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
    
    cout << "\nMethod 1 (Individual Check):" << endl;
    cout << "Jumlah bilangan prima: " << count1 << endl;
    cout << "Waktu eksekusi: " << duration1.count() << " μs" << endl;
    
    // Method 2: Sieve (better for larger ranges)
    if (b <= 10000) {  // Only run sieve for reasonable range
        auto start2 = chrono::high_resolution_clock::now();
        int count2 = countPrimesUsingSieve(a, b);
        auto end2 = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);
        
        cout << "\nMethod 2 (Sieve of Eratosthenes):" << endl;
        cout << "Jumlah bilangan prima: " << count2 << endl;
        cout << "Waktu eksekusi: " << duration2.count() << " μs" << endl;
        
        if (count1 == count2) {
            cout << "✅ Kedua method memberikan hasil yang sama!" << endl;
            
            if (duration2.count() < duration1.count()) {
                cout << "🚀 Sieve lebih cepat " << (duration1.count() / (double)duration2.count()) << "x" << endl;
            }
        }
    }
    
    // Bonus statistics
    if (count1 > 0) {
        double density = (double)count1 / (b - a + 1) * 100;
        cout << "\n📊 Statistik:" << endl;
        cout << "Kepadatan prima: " << fixed << setprecision(2) << density << "%" << endl;
    }
    
    return 0;
}