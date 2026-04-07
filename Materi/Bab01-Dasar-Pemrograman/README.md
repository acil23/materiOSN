# 📚 BAB 1: DASAR-DASAR PEMROGRAMAN
**Olimpiade Sains Nasional Bidang Informatika**

## 🎯 Tujuan Pembelajaran
Setelah mempelajari bab ini, siswa mampu:
1. Memahami konsep variabel, tipe data, dan assignment
2. Menggunakan operasi input/output dasar
3. Menerapkan operasi aritmetika dan logika
4. Membuat dan menggunakan fungsi dengan parameter
5. Menyelesaikan soal pemrograman dasar

---

## 📖 SUBBAB 1.1: VARIABEL, TIPE DATA, DAN ASSIGNMENT

### 🔹 Konsep Dasar
**Variabel** adalah "kotak penyimpanan" dalam memori komputer yang memiliki:
- **Nama** (identifier)
- **Tipe data** (jenis data yang disimpan)
- **Nilai** (isi dari variabel)

### 🔹 Tipe Data Utama dalam C++

| Tipe Data | Ukuran | Range | Contoh |
|-----------|--------|-------|---------|
| `int` | 4 bytes | -2³¹ sampai 2³¹-1 | `42`, `-17` |
| `long long` | 8 bytes | -2⁶³ sampai 2⁶³-1 | `1000000000LL` |
| `double` | 8 bytes | 15-17 digit presisi | `3.14159` |
| `char` | 1 byte | -128 sampai 127 | `'A'`, `'z'` |
| `string` | Variable | Text/karakter | `"Hello"` |
| `bool` | 1 byte | true/false | `true`, `false` |

### 🔹 Deklarasi dan Assignment
```cpp
// Deklarasi
int umur;
double tinggi;
string nama;

// Assignment (pemberian nilai)
umur = 17;
tinggi = 165.5;
nama = "Ahmad";

// Deklarasi + Assignment sekaligus
int nilai = 85;
char grade = 'A';
bool lulus = true;
```

---

## 📖 SUBBAB 1.2: INPUT DAN OUTPUT DASAR

### 🔹 Output dengan `cout`
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "Hello OSN!" << endl;
    cout << "Angka: " << 42 << endl;
    cout << "Hasil: " << 3 + 5 << endl;
    
    return 0;
}
```

### 🔹 Input dengan `cin`
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int umur;
    string nama;
    
    cout << "Masukkan nama: ";
    cin >> nama;
    cout << "Masukkan umur: ";
    cin >> umur;
    
    cout << "Halo " << nama << ", umur " << umur << " tahun" << endl;
    
    return 0;
}
```

### 🔹 Input Multiple Values
```cpp
int a, b, c;
cin >> a >> b >> c;  // Input: 10 20 30

double x, y;
cin >> x >> y;       // Input: 3.14 2.71
```

---

## 📖 SUBBAB 1.3: OPERASI ARITMETIKA

### 🔹 Operator Aritmetika Dasar

| Operator | Nama | Contoh | Hasil |
|----------|------|---------|-------|
| `+` | Penjumlahan | `5 + 3` | `8` |
| `-` | Pengurangan | `5 - 3` | `2` |
| `*` | Perkalian | `5 * 3` | `15` |
| `/` | Pembagian | `15 / 3` | `5` |
| `%` | Modulo (sisa bagi) | `17 % 5` | `2` |

### 🔹 Hati-hati dengan Pembagian Integer!
```cpp
int a = 17, b = 5;
cout << a / b << endl;        // Output: 3 (bukan 3.4!)
cout << (double)a / b << endl; // Output: 3.4 (casting ke double)
```

### 🔹 Operator Assignment
```cpp
int x = 10;
x += 5;    // x = x + 5  → x = 15
x -= 3;    // x = x - 3  → x = 12
x *= 2;    // x = x * 2  → x = 24
x /= 4;    // x = x / 4  → x = 6
x %= 5;    // x = x % 5  → x = 1

x++;       // x = x + 1  → x = 2
++x;       // x = x + 1  → x = 3
```

---

## 📖 SUBBAB 1.4: FUNGSI DAN PARAMETER

### 🔹 Struktur Fungsi
```cpp
tipe_return nama_fungsi(parameter1, parameter2, ...) {
    // body fungsi
    return nilai; // opsional
}
```

### 🔹 Contoh Fungsi Sederhana
```cpp
#include <bits/stdc++.h>
using namespace std;

// Fungsi tanpa parameter dan return
void sapa() {
    cout << "Halo OSN!" << endl;
}

// Fungsi dengan parameter dan return
int tambah(int a, int b) {
    return a + b;
}

// Fungsi untuk menghitung luas segitiga
double luasSegitiga(double alas, double tinggi) {
    return 0.5 * alas * tinggi;
}

// Fungsi untuk cek genap/ganjil
bool isGenap(int n) {
    return n % 2 == 0;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    sapa();
    
    int hasil = tambah(15, 25);
    cout << "Hasil: " << hasil << endl;
    
    double luas = luasSegitiga(10, 6);
    cout << "Luas segitiga: " << luas << endl;
    
    if (isGenap(8)) {
        cout << "8 adalah genap" << endl;
    }
    
    return 0;
}
```

---

## 🧩 LATIHAN SOAL

### **SOAL 1: Logika Dasar**
Seorang siswa memiliki 3 nilai ujian: Matematika, IPA, dan Bahasa Indonesia. 
Hitunglah rata-rata nilainya dan tentukan grade berdasarkan:
- A: rata-rata ≥ 90
- B: rata-rata ≥ 80
- C: rata-rata ≥ 70  
- D: rata-rata < 70

**Input:** 3 bilangan (nilai masing-masing mata pelajaran)
**Output:** Rata-rata dan grade

🔗 **TLX Practice:** 
- [Pemrograman Dasar - Nilai](https://tlx.toki.id/courses/basic/chapters/01/problems/D)
- [Pemrograman Dasar - Rata-rata](https://tlx.toki.id/courses/basic/chapters/01/problems/E)

### **SOAL 2: Operasi Matematika**
Diberikan dua bilangan bulat a dan b. Hitunglah:
1. Penjumlahan a + b
2. Pengurangan a - b  
3. Perkalian a × b
4. Pembagian a ÷ b (hasil desimal)
5. Sisa pembagian a % b

**Input:** 2 bilangan bulat
**Output:** 5 hasil operasi

🔗 **TLX Practice:**
- [Pemrograman Dasar - Operasi](https://tlx.toki.id/courses/basic/chapters/01/problems/C)
- [Pemrograman Dasar - Modulo](https://tlx.toki.id/courses/basic/chapters/01/problems/F)

### **SOAL 3: Konversi Suhu**
Buatlah program untuk mengkonversi suhu dari Celsius ke:
- Fahrenheit: F = (9/5) × C + 32
- Kelvin: K = C + 273.15
- Reamur: R = (4/5) × C

**Input:** Suhu dalam Celsius
**Output:** Suhu dalam 3 skala lainnya

🔗 **TLX Practice:**
- [Pemrograman Dasar - Konversi](https://tlx.toki.id/courses/basic/chapters/02/problems/C)

---

## 💻 IMPLEMENTASI SOLUSI

Mari kita implementasikan solusi untuk latihan soal di atas!