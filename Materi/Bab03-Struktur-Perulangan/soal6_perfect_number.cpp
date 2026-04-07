#include <bits/stdc++.h>
using namespace std;

vector<int> getDivisors(int n) {
    vector<int> divisors;
    for (int i = 1; i < n; i++) {  // Proper divisors (exclude n itself)
        if (n % i == 0) {
            divisors.push_back(i);
        }
    }
    return divisors;
}

bool isPerfectNumber(int n) {
    if (n <= 1) return false;
    
    vector<int> divisors = getDivisors(n);
    int sum = 0;
    for (int div : divisors) {
        sum += div;
    }
    return sum == n;
}

void findPerfectNumbers(int maxN) {
    cout << "Perfect numbers dalam range [1, " << maxN << "]:" << endl;
    
    vector<int> perfectNumbers;
    
    for (int i = 1; i <= maxN; i++) {
        if (isPerfectNumber(i)) {
            perfectNumbers.push_back(i);
            
            vector<int> divisors = getDivisors(i);
            cout << i << " = ";
            
            for (int j = 0; j < divisors.size(); j++) {
                cout << divisors[j];
                if (j < divisors.size() - 1) cout << " + ";
            }
            cout << " = " << i << endl;
            
            cout << "   Pembagi proper: ";
            for (int j = 0; j < divisors.size(); j++) {
                cout << divisors[j];
                if (j < divisors.size() - 1) cout << ", ";
            }
            cout << endl << endl;
        }
    }
    
    cout << "Total perfect numbers found: " << perfectNumbers.size() << endl;
    
    if (perfectNumbers.empty()) {
        cout << "\nPerfect numbers yang diketahui:" << endl;
        cout << "6, 28, 496, 8128, 33550336, ..." << endl;
        cout << "Perfect numbers sangat langka!" << endl;
    }
}

// Optimized version using mathematical properties
bool isPerfectOptimized(int n) {
    if (n <= 1) return false;
    
    int sum = 1;  // 1 is always a divisor
    
    // Check divisors up to sqrt(n)
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) {  // Avoid counting square root twice
                sum += n / i;
            }
        }
    }
    
    return sum == n;
}

void analyzeNumber(int n) {
    cout << "\n=== ANALISIS BILANGAN " << n << " ===" << endl;
    
    vector<int> divisors = getDivisors(n);
    int sum = 0;
    for (int div : divisors) {
        sum += div;
    }
    
    cout << "Pembagi proper: ";
    for (int i = 0; i < divisors.size(); i++) {
        cout << divisors[i];
        if (i < divisors.size() - 1) cout << ", ";
    }
    cout << endl;
    
    cout << "Jumlah pembagi proper: " << sum << endl;
    
    if (sum == n) {
        cout << "Status: PERFECT NUMBER ✅" << endl;
    } else if (sum < n) {
        cout << "Status: DEFICIENT NUMBER (sum < n)" << endl;
    } else {
        cout << "Status: ABUNDANT NUMBER (sum > n)" << endl;
    }
    
    cout << "Rasio sum/n: " << fixed << setprecision(3) << (double)sum / n << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int choice;
    cout << "=== PERFECT NUMBER FINDER ===" << endl;
    cout << "1. Cari semua perfect numbers dalam range" << endl;
    cout << "2. Analisis satu bilangan" << endl;
    cout << "Pilihan: ";
    cin >> choice;
    
    if (choice == 1) {
        int n;
        cout << "Masukkan batas atas n: ";
        cin >> n;
        
        if (n <= 0 || n > 10000) {
            cout << "Range harus 1-10000!" << endl;
            return 0;
        }
        
        cout << endl;
        findPerfectNumbers(n);
        
    } else if (choice == 2) {
        int n;
        cout << "Masukkan bilangan untuk dianalisis: ";
        cin >> n;
        
        if (n <= 0) {
            cout << "Bilangan harus positif!" << endl;
            return 0;
        }
        
        analyzeNumber(n);
        
    } else {
        cout << "Pilihan tidak valid!" << endl;
        return 0;
    }
    
    cout << "\n📚 Fun Facts about Perfect Numbers:" << endl;
    cout << "- Hanya 51 perfect numbers yang diketahui (as of 2018)" << endl;
    cout << "- Semua perfect numbers genap (yang diketahui)" << endl;
    cout << "- Perfect number ke-n memiliki 2^(p-1) × (2^p - 1) dimana 2^p - 1 adalah prima" << endl;
    cout << "- Perfect numbers berakhiran 6 atau 28" << endl;
    
    return 0;
}