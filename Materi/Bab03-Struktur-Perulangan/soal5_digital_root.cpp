#include <bits/stdc++.h>
using namespace std;

int sumDigits(long long n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int digitalRoot(long long n) {
    vector<int> steps;
    
    cout << "Proses perhitungan:" << endl;
    cout << "Angka awal: " << n << endl;
    
    while (n >= 10) {
        // Tampilkan proses penjumlahan digit
        vector<int> digits;
        long long temp = n;
        while (temp > 0) {
            digits.push_back(temp % 10);
            temp /= 10;
        }
        
        // Print dalam urutan yang benar
        reverse(digits.begin(), digits.end());
        
        for (int i = 0; i < digits.size(); i++) {
            cout << digits[i];
            if (i < digits.size() - 1) cout << " + ";
        }
        
        int sum = sumDigits(n);
        cout << " = " << sum << endl;
        
        steps.push_back(sum);
        n = sum;
    }
    
    cout << "Digital root: " << n << endl;
    return n;
}

// Alternative: Mathematical formula (for verification)
int digitalRootFormula(long long n) {
    if (n == 0) return 0;
    return 1 + (n - 1) % 9;
}

// Extended: Find all numbers with same digital root in range
void findSameDigitalRoot(int targetRoot, int maxRange) {
    cout << "\nBilangan dengan digital root " << targetRoot 
         << " dalam range 1-" << maxRange << ":" << endl;
    
    vector<int> numbers;
    for (int i = 1; i <= maxRange && numbers.size() < 20; i++) {
        if (digitalRootFormula(i) == targetRoot) {
            numbers.push_back(i);
        }
    }
    
    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers[i];
        if (i < numbers.size() - 1) cout << ", ";
    }
    if (numbers.size() == 20) {
        cout << ", ...";
    }
    cout << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long n;
    cout << "Masukkan bilangan: ";
    cin >> n;
    
    if (n < 0) {
        cout << "Bilangan harus non-negatif!" << endl;
        return 0;
    }
    
    cout << "\n=== DIGITAL ROOT CALCULATOR ===" << endl;
    
    int result = digitalRoot(n);
    
    // Verifikasi dengan formula
    int formulaResult = digitalRootFormula(n);
    cout << "Verifikasi dengan formula: " << formulaResult << endl;
    
    if (result == formulaResult) {
        cout << "✅ Hasil konsisten!" << endl;
    } else {
        cout << "❌ Ada kesalahan dalam perhitungan!" << endl;
    }
    
    // Bonus: Properties of digital root
    cout << "\n📊 Digital Root Properties:" << endl;
    cout << "- Digital root selalu 1-9 (kecuali untuk 0)" << endl;
    cout << "- Formula cepat: 1 + (n-1) % 9" << endl;
    
    if (result > 0) {
        findSameDigitalRoot(result, 100);
        
        cout << "\nFun fact:" << endl;
        if (result == 9) {
            cout << "- Angka dengan digital root 9 habis dibagi 9" << endl;
        } else if (result == 3 || result == 6) {
            cout << "- Angka dengan digital root " << result << " habis dibagi 3" << endl;
        }
    }
    
    return 0;
}