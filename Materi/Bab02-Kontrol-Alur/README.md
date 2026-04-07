# 📚 BAB 2: KONTROL ALUR PROGRAM
**Olimpiade Sains Nasional Bidang Informatika**

## 🎯 Tujuan Pembelajaran
Setelah mempelajari bab ini, siswa mampu:
1. Menggunakan struktur percabangan if-else dan nested if
2. Menerapkan switch-case untuk multiple conditions
3. Memahami operator perbandingan dan logika
4. Membuat conditional expressions yang efektif
5. Menyelesaikan soal OSN dengan decision making yang kompleks

---

## 📖 SUBBAB 2.1: OPERATOR PERBANDINGAN DAN LOGIKA

### 🔹 Operator Perbandingan

| Operator | Nama | Contoh | Hasil |
|----------|------|---------|-------|
| `==` | Sama dengan | `5 == 5` | `true` |
| `!=` | Tidak sama dengan | `5 != 3` | `true` |
| `<` | Lebih kecil | `3 < 5` | `true` |
| `<=` | Lebih kecil sama dengan | `5 <= 5` | `true` |
| `>` | Lebih besar | `7 > 3` | `true` |
| `>=` | Lebih besar sama dengan | `5 >= 3` | `true` |

### 🔹 Operator Logika

| Operator | Nama | Contoh | Hasil |
|----------|------|---------|-------|
| `&&` | AND (dan) | `true && false` | `false` |
| `\|\|` | OR (atau) | `true \|\| false` | `true` |
| `!` | NOT (tidak) | `!true` | `false` |

### 🔹 Contoh Penggunaan
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int umur = 17;
    bool punyaKTP = false;
    
    // Perbandingan sederhana
    cout << "Umur >= 17? " << (umur >= 17) << endl;
    
    // Kombinasi logika
    bool bisaPilih = (umur >= 17) && punyaKTP;
    cout << "Bisa pilih? " << bisaPilih << endl;
    
    // Operator NOT
    cout << "Belum dewasa? " << !(umur >= 18) << endl;
    
    return 0;
}
```

---

## 📖 SUBBAB 2.2: PERCABANGAN IF-ELSE

### 🔹 Struktur If Sederhana
```cpp
if (kondisi) {
    // kode yang dijalankan jika kondisi true
}
```

### 🔹 Struktur If-Else
```cpp
if (kondisi) {
    // kode jika kondisi true
} else {
    // kode jika kondisi false
}
```

### 🔹 Struktur If-Else If
```cpp
if (kondisi1) {
    // kode untuk kondisi1
} else if (kondisi2) {
    // kode untuk kondisi2
} else if (kondisi3) {
    // kode untuk kondisi3
} else {
    // kode default
}
```

### 🔹 Contoh: Sistem Grading
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int nilai;
    cout << "Masukkan nilai: ";
    cin >> nilai;
    
    if (nilai >= 90) {
        cout << "Grade: A (Excellent!)" << endl;
    } else if (nilai >= 80) {
        cout << "Grade: B (Good)" << endl;
    } else if (nilai >= 70) {
        cout << "Grade: C (Average)" << endl;
    } else if (nilai >= 60) {
        cout << "Grade: D (Below Average)" << endl;
    } else {
        cout << "Grade: F (Fail)" << endl;
    }
    
    return 0;
}
```

---

## 📖 SUBBAB 2.3: NESTED IF (IF BERSARANG)

### 🔹 Konsep Nested If
Nested if adalah struktur if di dalam if lainnya untuk kondisi yang lebih kompleks.

### 🔹 Contoh: Klasifikasi Segitiga
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int a, b, c;
    cout << "Masukkan 3 sisi segitiga: ";
    cin >> a >> b >> c;
    
    // Cek apakah bisa membentuk segitiga
    if (a + b > c && b + c > a && a + c > b) {
        cout << "Bisa membentuk segitiga" << endl;
        
        // Klasifikasi jenis segitiga
        if (a == b && b == c) {
            cout << "Jenis: Segitiga Sama Sisi" << endl;
        } else if (a == b || b == c || a == c) {
            cout << "Jenis: Segitiga Sama Kaki" << endl;
        } else {
            cout << "Jenis: Segitiga Sembarang" << endl;
        }
        
        // Cek segitiga siku-siku
        int max_side = max({a, b, c});
        if ((a == max_side && a*a == b*b + c*c) ||
            (b == max_side && b*b == a*a + c*c) ||
            (c == max_side && c*c == a*a + b*b)) {
            cout << "Bonus: Ini segitiga siku-siku!" << endl;
        }
        
    } else {
        cout << "Tidak bisa membentuk segitiga" << endl;
    }
    
    return 0;
}
```

---

## 📖 SUBBAB 2.4: SWITCH-CASE

### 🔹 Kapan Menggunakan Switch-Case?
- Ketika ada **banyak pilihan** berdasarkan satu variabel
- Lebih **readable** dibanding banyak if-else if
- **Lebih efisien** untuk banyak kondisi diskrit

### 🔹 Struktur Switch-Case
```cpp
switch (variabel) {
    case nilai1:
        // kode untuk nilai1
        break;
    case nilai2:
        // kode untuk nilai2
        break;
    case nilai3:
        // kode untuk nilai3
        break;
    default:
        // kode default
        break;
}
```

### 🔹 Contoh: Kalkulator Sederhana
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    double a, b;
    char operasi;
    
    cout << "Masukkan operasi (a operasi b): ";
    cin >> a >> operasi >> b;
    
    switch (operasi) {
        case '+':
            cout << "Hasil: " << a + b << endl;
            break;
        case '-':
            cout << "Hasil: " << a - b << endl;
            break;
        case '*':
            cout << "Hasil: " << a * b << endl;
            break;
        case '/':
            if (b != 0) {
                cout << "Hasil: " << a / b << endl;
            } else {
                cout << "Error: Tidak bisa dibagi nol!" << endl;
            }
            break;
        case '%':
            if (b != 0) {
                cout << "Hasil: " << (int)a % (int)b << endl;
            } else {
                cout << "Error: Tidak bisa modulo nol!" << endl;
            }
            break;
        default:
            cout << "Operasi tidak valid!" << endl;
            break;
    }
    
    return 0;
}
```

### 🔹 Case Fall-through (Tanpa Break)
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int hari;
    cout << "Masukkan nomor hari (1-7): ";
    cin >> hari;
    
    switch (hari) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            cout << "Hari kerja - Semangat!" << endl;
            break;
        case 6:
        case 7:
            cout << "Weekend - Santai!" << endl;
            break;
        default:
            cout << "Nomor hari tidak valid!" << endl;
            break;
    }
    
    return 0;
}
```

---

## 📖 SUBBAB 2.5: CONDITIONAL EXPRESSIONS DAN TIPS

### 🔹 Ternary Operator (? :)
Shorthand untuk if-else sederhana:
```cpp
// Syntax: kondisi ? nilai_jika_true : nilai_jika_false

int a = 10, b = 20;
int max_value = (a > b) ? a : b;  // max_value = 20

string status = (umur >= 18) ? "Dewasa" : "Anak-anak";
cout << status << endl;
```

### 🔹 Short Circuit Evaluation
```cpp
// AND (&&) - berhenti jika kondisi pertama false
if (x != 0 && y / x > 5) {  // Aman dari division by zero
    cout << "Kondisi terpenuhi" << endl;
}

// OR (||) - berhenti jika kondisi pertama true  
if (x == 0 || y / x < 5) {  // Aman karena short circuit
    cout << "Kondisi alternatif" << endl;
}
```

### 🔹 Common Patterns dalam OSN
```cpp
// 1. Range checking
if (x >= 1 && x <= 100) {
    cout << "x dalam range 1-100" << endl;
}

// 2. Multiple conditions
if (tahun % 4 == 0 && (tahun % 100 != 0 || tahun % 400 == 0)) {
    cout << "Tahun kabisat" << endl;
}

// 3. Character checking  
if (ch >= 'A' && ch <= 'Z') {
    cout << "Huruf kapital" << endl;
} else if (ch >= 'a' && ch <= 'z') {
    cout << "Huruf kecil" << endl;
} else if (ch >= '0' && ch <= '9') {
    cout << "Angka" << endl;
}
```

---

## 🧩 LATIHAN SOAL

### **SOAL 1: Kalkulator BMI** ⭐⭐
Buatlah program untuk menghitung BMI (Body Mass Index) dan menentukan kategori:
- Underweight: BMI < 18.5
- Normal: 18.5 ≤ BMI < 25  
- Overweight: 25 ≤ BMI < 30
- Obese: BMI ≥ 30

**Input:** Tinggi (cm) dan Berat (kg)
**Output:** BMI dan kategori

🔗 **TLX Practice:**
- [Pemrograman Dasar - BMI](https://tlx.toki.id/courses/basic/chapters/03/problems/A)
- [Pemrograman Dasar - Kategori](https://tlx.toki.id/courses/basic/chapters/03/problems/B)

### **SOAL 2: Tahun Kabisat** ⭐⭐
Tentukan apakah suatu tahun adalah tahun kabisat. Aturan:
- Habis dibagi 4 DAN
- (Tidak habis dibagi 100 ATAU habis dibagi 400)

**Input:** Tahun (integer)
**Output:** "KABISAT" atau "BUKAN KABISAT"

🔗 **TLX Practice:**
- [Pemrograman Dasar - Kabisat](https://tlx.toki.id/courses/basic/chapters/03/problems/C)

### **SOAL 3: Grade Calculator Advanced** ⭐⭐⭐
Sistem grading dengan multiple criteria:
- Nilai Tugas (30%), UTS (30%), UAS (40%)
- Syarat lulus: nilai akhir ≥ 60 DAN UAS ≥ 45
- Grade: A(≥85), B(≥75), C(≥65), D(≥60), F(<60)

**Input:** 3 nilai (Tugas, UTS, UAS)
**Output:** Nilai akhir, status lulus/tidak, grade

🔗 **TLX Practice:**
- [Pemrograman Dasar - Nilai Akhir](https://tlx.toki.id/courses/basic/chapters/03/problems/D)

---

## 💻 IMPLEMENTASI SOLUSI

Mari kita implementasikan solusi untuk setiap soal latihan!