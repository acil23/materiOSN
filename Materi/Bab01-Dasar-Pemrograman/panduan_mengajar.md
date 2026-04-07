# 👨‍🏫 PANDUAN MENGAJAR BAB 1: DASAR-DASAR PEMROGRAMAN

## 🎯 **Struktur Pembelajaran (4-6 Jam Pelajaran)**

### **Pertemuan 1 (2 JP): Variabel dan I/O**
1. **Opening (15 menit)**
   - Jelaskan template OSN dan optimasi I/O
   - Demo perbedaan performa (gunakan hasil benchmark sebelumnya)

2. **Materi Inti (60 menit)**
   - Konsep variabel dan tipe data
   - Praktik deklarasi dan assignment
   - Input/output dasar dengan `cin`/`cout`

3. **Praktik (15 menit)**
   - Soal 1: Grade Siswa
   - Soal 2: Operasi Matematika

### **Pertemuan 2 (2 JP): Fungsi dan Problem Solving**
1. **Review (10 menit)**
   - Recap materi sebelumnya
   - Q&A kesulitan siswa

2. **Materi Inti (50 menit)**
   - Operator aritmetika (hati-hati pembagian integer!)
   - Fungsi dan parameter
   - Struktur problem solving

3. **Praktik (30 menit)**
   - Soal 3: Konversi Suhu
   - Soal 4: Kalkulator Persegi Panjang

### **Pertemuan 3 (2 JP): Tantangan Level OSN + TLX Practice**
1. **Warming Up (10 menit)**
   - Review konsep fungsi

2. **Problem Solving Session (50 menit)**
   - Soal 5: Konversi Waktu
   - Soal 6: Cek Prima (introduce algoritma optimasi)
   - Soal 7: Pola Bintang (nested loop preview)

3. **TLX Integration (20 menit)**
   - Setup TLX account untuk semua siswa
   - Demo submission process
   - Assign homework: Complete TLX Basic Chapter 1 (6 problems)

---

## 📋 **Checklist Kompetensi Siswa**

Pastikan siswa menguasai:
- [ ] Deklarasi variabel dengan tipe data yang tepat
- [ ] Pembagian integer vs double (casting)
- [ ] Input/output multiple values
- [ ] Membuat fungsi dengan parameter dan return
- [ ] Operator modulo untuk pattern detection
- [ ] Format output yang rapi (`setprecision`, `setw`, `setfill`)
- [ ] Problem solving sistematis (Understand → Plan → Execute → Check)

---

## 🎓 **Tips Mengajar Efektif**

### **1. Gunakan Analogi Real-World**
- Variabel = "Loker di sekolah" (punya nama, isi, kapasitas)
- Fungsi = "Mesin vending" (input coin → proses → output snack)
- Modulo = "Jam analog" (jam 15 = jam 3)

### **2. Common Mistakes yang Sering Terjadi**
```cpp
// ❌ SALAH: Pembagian integer
int a = 17, b = 5;
cout << a / b;  // Output: 3 (bukan 3.4!)

// ✅ BENAR: Cast ke double
cout << (double)a / b;  // Output: 3.4
```

```cpp  
// ❌ SALAH: Lupa kurung kurawal fungsi
int tambah(int a, int b) 
    return a + b;  // Error!

// ✅ BENAR: Dengan kurung kurawal
int tambah(int a, int b) {
    return a + b;
}
```

### **3. Debugging Strategy untuk Siswa**
1. **Print intermediate values** - `cout << "Debug: x = " << x << endl;`
2. **Test dengan input sederhana** - Mulai dari kasus paling basic
3. **Trace execution manually** - Ikuti alur program step by step

---

## 🔧 **Setup Lab/Classroom**

### **File yang Perlu Disiapkan:**
1. `template.cpp` - Template dasar OSN (sama dengan TLX!)
2. Semua file `soal*.cpp` - Solusi lengkap
3. `demo.sh` - Script untuk demo otomatis
4. `tlx_roadmap.md` - Panduan progression TLX
5. Test cases untuk setiap soal

### **Command untuk Setup Cepat:**
```bash
# Copy template ke folder siswa
cp template.cpp /path/to/student/folder/

# Compile dan test satu soal
g++ -std=c++17 -O2 soal1_grade_siswa.cpp -o soal1
echo "85 90 88" | ./soal1

# Setup TLX accounts (prepare list of usernames)
# https://tlx.toki.id/ - Bulk registration if possible
```

---

## 🏆 **Assessment/Penilaian**

### **Rubrik Penilaian (0-100):**
- **Logika Algoritma (30%)** - Apakah solusi benar secara matematis?
- **Implementasi Kode (25%)** - Syntax benar, struktur baik?
- **TLX Submissions (25%)** - Berapa soal TLX yang solved?
- **Edge Cases (10%)** - Handle kasus khusus (div by zero, etc)?
- **Code Style (10%)** - Readable, proper naming, comments?

### **TLX Progress Tracking:**
- **Week 1**: Complete TLX Basic Chapter 1 (6/6 problems)
- **Week 2**: Complete TLX Basic Chapter 2 (4/4 problems)  
- **Week 3**: Solve 3+ additional practice problems
- **Target**: >80% submission accuracy rate

### **Mini Quiz (15 menit):**
1. Apa output dari: `cout << 17 / 5 << " " << 17.0 / 5;`?
2. Tulis fungsi untuk menghitung luas lingkaran
3. Convert 3661 detik ke format jam:menit:detik

### **Project Akhir Bab:**
Buat kalkulator multifungsi yang bisa:
- Operasi aritmetika dasar
- Konversi suhu 4 skala
- Cek bilangan prima
- Hitung faktorial
- Pattern matching sederhana

---

## 🎯 **Persiapan ke Bab Selanjutnya**

Pastikan siswa siap untuk:
- **Bab 2**: Kontrol alur (if-else, switch-case)
- **Bab 3**: Perulangan (for, while, nested loop)
- **Bab 4**: Array dan string manipulation

**Bridge Activity:** Tanyakan ke siswa bagaimana membuat program yang bisa mengulang operasi atau memilih berbagai fitur → lead ke control structure!