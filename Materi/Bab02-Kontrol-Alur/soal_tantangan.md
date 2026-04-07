# 🏆 SOAL TANTANGAN LEVEL OSN - BAB 2

## **SOAL 4: Validasi Tanggal** ⭐⭐⭐
Buatlah program untuk memvalidasi apakah suatu tanggal valid atau tidak.

**Aturan:**
- Bulan 1-12
- Tanggal sesuai jumlah hari dalam bulan
- Februari: 28 hari (29 jika tahun kabisat)
- April, Juni, September, November: 30 hari
- Januari, Maret, Mei, Juli, Agustus, Oktober, Desember: 31 hari

**Input:** Tanggal, Bulan, Tahun
**Output:** "VALID" atau "INVALID" + alasan

**Contoh:**
```
Input: 29 2 2024
Output: VALID

Input: 31 4 2024  
Output: INVALID - April hanya 30 hari
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Validasi Tanggal](https://tlx.toki.id/courses/basic/chapters/03/problems/E)

---

## **SOAL 5: Klasifikasi Karakter** ⭐⭐
Buatlah program yang mengklasifikasi karakter input.

**Klasifikasi:**
- Huruf kapital (A-Z)
- Huruf kecil (a-z)  
- Angka (0-9)
- Simbol operator (+, -, *, /, %)
- Lainnya

**Input:** Satu karakter
**Output:** Klasifikasi karakter

🔗 **TLX Practice:**
- [Pemrograman Dasar - Karakter](https://tlx.toki.id/courses/basic/chapters/03/problems/F)

---

## **SOAL 6: Konverter Nilai Angka** ⭐⭐⭐
Konversi angka 0-9 menjadi kata dalam bahasa Indonesia.

**Input:** Satu digit (0-9)
**Output:** Kata dalam bahasa Indonesia

**Contoh:**
```
Input: 5
Output: lima

Input: 0
Output: nol
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Angka ke Kata](https://tlx.toki.id/courses/basic/chapters/03/problems/G)

---

## **SOAL 7: Sistem Parkir** ⭐⭐⭐⭐
Buatlah sistem perhitungan tarif parkir dengan aturan:
- Motor: Rp 2.000 (flat)
- Mobil jam pertama: Rp 5.000
- Mobil jam berikutnya: Rp 3.000/jam
- Maksimal tarif mobil: Rp 20.000

**Input:** Jenis kendaraan (M/C), Lama parkir (jam)
**Output:** Total tarif

**Contoh:**
```
Input: C 8
Output: 20000 (maksimal)

Input: M 5  
Output: 2000
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Parkir](https://tlx.toki.id/courses/basic/chapters/03/problems/H)
- [TOKI Regular Open Contest - Tarif](https://tlx.toki.id/problems/troc-2/A)

---

## **SOAL 8: Kalkulator Pajak** ⭐⭐⭐⭐
Hitung pajak penghasilan dengan skala progresif:
- 0 - 50 juta: 0%
- 50 - 100 juta: 10%  
- 100 - 500 juta: 20%
- > 500 juta: 30%

**Input:** Penghasilan tahunan (rupiah)
**Output:** Pajak yang harus dibayar

**Contoh:**
```
Input: 75000000
Output: 2500000

Perhitungan:
- 50 juta pertama: 0% = 0
- 25 juta berikutnya: 10% = 2.500.000
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Pajak](https://tlx.toki.id/courses/basic/chapters/03/problems/I)
- [TOKI Regular Open Contest - Pajak Progresif](https://tlx.toki.id/problems/troc-3/B)

---

## 🎯 **Tips Problem Solving untuk Kontrol Alur:**

### **1. Analisis Kondisi Kompleks**
- **Break down** kondisi kompleks menjadi bagian sederhana
- **Test semua kemungkinan** dengan truth table
- **Gunakan nested if** jika diperlukan clarity

### **2. Switch vs If-Else**
- **Switch**: Untuk discrete values (char, int)  
- **If-else**: Untuk ranges dan complex conditions

### **3. Edge Cases yang Sering Muncul**
- **Boundary values** (0, negative, maximum)
- **Invalid inputs** (out of range, wrong type)
- **Special cases** (leap year, division by zero)

### **4. Debugging Strategy**
- **Print intermediate values** untuk cek logic flow
- **Test dengan input ekstrem** 
- **Trace execution path** manually

### **5. Code Organization**
- **Extract complex conditions** ke functions
- **Use meaningful variable names** untuk readability
- **Group related conditions** together