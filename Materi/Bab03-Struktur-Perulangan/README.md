# 📚 BAB 3: STRUKTUR PERULANGAN
**Olimpiade Sains Nasional Bidang Informatika**

## 🎯 Tujuan Pembelajaran
Setelah mempelajari bab ini, siswa mampu:
1. Menggunakan loop for, while, dan do-while dengan tepat
2. Menerapkan nested loop untuk pattern dan matrix operations
3. Mengoptimalkan loop dengan break dan continue
4. Menyelesaikan soal OSN yang melibatkan iterasi kompleks
5. Mengimplementasikan algoritma pencarian dan pattern matching

---

## 📖 SUBBAB 3.1: FOR LOOP - PERULANGAN TERKENDALI

### 🔹 Struktur For Loop
```cpp
for (inisialisasi; kondisi; increment/decrement) {
    // kode yang akan diulang
}
```

### 🔹 Anatomy For Loop
```cpp
for (int i = 0; i < 5; i++) {
//   ^         ^      ^
//   |         |      |
// start    condition update
}
```

### 🔹 Contoh Dasar: Counting
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Print angka 1-10
    cout << "Counting 1-10:" << endl;
    for (int i = 1; i <= 10; i++) {
        cout << i << " ";
    }
    cout << endl;
    
    // Print angka genap 2-20
    cout << "Genap 2-20:" << endl;
    for (int i = 2; i <= 20; i += 2) {
        cout << i << " ";
    }
    cout << endl;
    
    // Countdown 10-1
    cout << "Countdown:" << endl;
    for (int i = 10; i >= 1; i--) {
        cout << i << " ";
    }
    cout << endl;
    
    return 0;
}
```

### 🔹 Variasi For Loop
```cpp
// Multiple variables
for (int i = 0, j = 10; i < j; i++, j--) {
    cout << i << " " << j << endl;
}

// Different step sizes
for (int i = 0; i < 100; i += 7) {
    cout << i << " ";  // 0 7 14 21 28...
}

// Character loops
for (char ch = 'A'; ch <= 'Z'; ch++) {
    cout << ch << " ";  // A B C D...
}

// Array traversal
int arr[] = {2, 4, 6, 8, 10};
int n = sizeof(arr) / sizeof(arr[0]);
for (int i = 0; i < n; i++) {
    cout << arr[i] << " ";
}
```

---

## 📖 SUBBAB 3.2: WHILE LOOP - PERULANGAN KONDISIONAL

### 🔹 Struktur While Loop
```cpp
while (kondisi) {
    // kode yang akan diulang
    // jangan lupa update kondisi!
}
```

### 🔹 Kapan Menggunakan While?
- **Jumlah iterasi tidak diketahui** sebelumnya
- **Kondisi kompleks** yang tidak cocok untuk for
- **Input processing** sampai kondisi tertentu
- **Game loops** dan event handling

### 🔹 Contoh: Input Processing
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int angka;
    int jumlah = 0;
    int count = 0;
    
    cout << "Masukkan angka (0 untuk stop): ";
    
    while (cin >> angka && angka != 0) {
        jumlah += angka;
        count++;
        cout << "Masukkan angka lagi (0 untuk stop): ";
    }
    
    if (count > 0) {
        double rata = (double)jumlah / count;
        cout << "Jumlah: " << jumlah << endl;
        cout << "Rata-rata: " << fixed << setprecision(2) << rata << endl;
    } else {
        cout << "Tidak ada input yang valid." << endl;
    }
    
    return 0;
}
```

### 🔹 Algoritma Euclidean (GCD)
```cpp
#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int x, y;
    cout << "Masukkan dua angka: ";
    cin >> x >> y;
    
    cout << "GCD(" << x << ", " << y << ") = " << gcd(x, y) << endl;
    
    return 0;
}
```

---

## 📖 SUBBAB 3.3: DO-WHILE LOOP - EKSEKUSI MINIMAL SATU KALI

### 🔹 Struktur Do-While
```cpp
do {
    // kode yang akan diulang
    // dijalankan minimal 1x
} while (kondisi);
```

### 🔹 Use Case: Menu System
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int pilihan;
    
    do {
        cout << "\n=== MENU KALKULATOR ===" << endl;
        cout << "1. Penjumlahan" << endl;
        cout << "2. Pengurangan" << endl;
        cout << "3. Perkalian" << endl;
        cout << "4. Pembagian" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        
        if (pilihan >= 1 && pilihan <= 4) {
            double a, b;
            cout << "Masukkan dua angka: ";
            cin >> a >> b;
            
            switch (pilihan) {
                case 1: cout << "Hasil: " << a + b << endl; break;
                case 2: cout << "Hasil: " << a - b << endl; break;
                case 3: cout << "Hasil: " << a * b << endl; break;
                case 4: 
                    if (b != 0) cout << "Hasil: " << a / b << endl;
                    else cout << "Error: Tidak bisa dibagi nol!" << endl;
                    break;
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid!" << endl;
        }
        
    } while (pilihan != 0);
    
    cout << "Terima kasih!" << endl;
    return 0;
}
```

---

## 📖 SUBBAB 3.4: NESTED LOOP - PERULANGAN BERSARANG

### 🔹 Pattern Fundamental
```cpp
for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
        // Process element (i, j)
    }
}
```

### 🔹 Contoh: Multiplication Table
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "Tabel Perkalian 1-10:" << endl;
    cout << "     ";
    
    // Header
    for (int j = 1; j <= 10; j++) {
        cout << setw(4) << j;
    }
    cout << endl;
    
    // Body
    for (int i = 1; i <= 10; i++) {
        cout << setw(3) << i << ": ";
        for (int j = 1; j <= 10; j++) {
            cout << setw(4) << i * j;
        }
        cout << endl;
    }
    
    return 0;
}
```

### 🔹 Pattern Making: Segitiga
```cpp
#include <bits/stdc++.h>
using namespace std;

void printSegitiga(int n) {
    cout << "Segitiga Bintang:" << endl;
    for (int i = 1; i <= n; i++) {
        // Print spaces
        for (int j = 1; j <= n - i; j++) {
            cout << " ";
        }
        // Print stars
        for (int k = 1; k <= 2 * i - 1; k++) {
            cout << "*";
        }
        cout << endl;
    }
}

void printAngka(int n) {
    cout << "\nPola Angka:" << endl;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cout << "Masukkan tinggi pola: ";
    cin >> n;
    
    printSegitiga(n);
    printAngka(n);
    
    return 0;
}
```

---

## 📖 SUBBAB 3.5: BREAK DAN CONTINUE

### 🔹 Break Statement
**Break** = Keluar dari loop sepenuhnya
```cpp
for (int i = 1; i <= 10; i++) {
    if (i == 6) break;  // Stop ketika i=6
    cout << i << " ";   // Output: 1 2 3 4 5
}
```

### 🔹 Continue Statement  
**Continue** = Skip iterasi saat ini, lanjut ke iterasi berikutnya
```cpp
for (int i = 1; i <= 10; i++) {
    if (i % 2 == 0) continue;  // Skip angka genap
    cout << i << " ";          // Output: 1 3 5 7 9
}
```

### 🔹 Practical Example: Prime Number Finder
```cpp
#include <bits/stdc++.h>
using namespace std;

bool isPrime(int n) {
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int start, end;
    cout << "Masukkan range (start end): ";
    cin >> start >> end;
    
    cout << "Bilangan prima dari " << start << " to " << end << ":" << endl;
    
    for (int i = start; i <= end; i++) {
        if (!isPrime(i)) continue;  // Skip non-prime
        cout << i << " ";
    }
    cout << endl;
    
    return 0;
}
```

---

## 📖 SUBBAB 3.6: LOOP PATTERNS UNTUK OSN

### 🔹 Pattern 1: Summation & Accumulation
```cpp
// Sum of squares: 1² + 2² + 3² + ... + n²
long long sumOfSquares(int n) {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += (long long)i * i;
    }
    return sum;
}

// Factorial: n! = 1 × 2 × 3 × ... × n
long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}
```

### 🔹 Pattern 2: Search & Count
```cpp
// Count digits dalam suatu angka
int countDigits(long long n) {
    if (n == 0) return 1;
    int count = 0;
    while (n > 0) {
        count++;
        n /= 10;
    }
    return count;
}

// Find maximum dalam array
int findMax(vector<int>& arr) {
    int maxVal = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}
```

### 🔹 Pattern 3: Number Theory
```cpp
// Sieve of Eratosthenes - Find all primes up to n
vector<bool> sieve(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}

// Digital root: Keep summing digits until single digit
int digitalRoot(int n) {
    while (n >= 10) {
        int sum = 0;
        while (n > 0) {
            sum += n % 10;
            n /= 10;
        }
        n = sum;
    }
    return n;
}
```

---

## 🧩 LATIHAN SOAL

### **SOAL 1: Factorial Calculator** ⭐⭐
Hitung faktorial dari bilangan n (n!).

**Input:** Bilangan bulat n (0 ≤ n ≤ 20)
**Output:** Nilai n!

🔗 **TLX Practice:**
- [Pemrograman Dasar - Faktorial](https://tlx.toki.id/courses/basic/chapters/05/problems/A)

### **SOAL 2: Fibonacci Sequence** ⭐⭐
Generate n bilangan pertama dari deret Fibonacci.

**Input:** Bilangan bulat n (1 ≤ n ≤ 30)
**Output:** n bilangan Fibonacci

🔗 **TLX Practice:**
- [Pemrograman Dasar - Fibonacci](https://tlx.toki.id/courses/basic/chapters/05/problems/B)

### **SOAL 3: Prime Number Counter** ⭐⭐⭐
Hitung berapa banyak bilangan prima dalam range [a, b].

**Input:** Dua bilangan a dan b (1 ≤ a ≤ b ≤ 10000)
**Output:** Jumlah bilangan prima

🔗 **TLX Practice:**
- [Pemrograman Dasar - Prima dalam Range](https://tlx.toki.id/courses/basic/chapters/05/problems/C)

---

## 💻 IMPLEMENTASI SOLUSI

Mari kita implementasikan solusi untuk setiap soal latihan!