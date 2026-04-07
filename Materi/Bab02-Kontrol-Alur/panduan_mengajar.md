# 👨‍🏫 PANDUAN MENGAJAR BAB 2: KONTROL ALUR PROGRAM

## 🎯 **Struktur Pembelajaran (6-8 Jam Pelajaran)**

### **Pertemuan 1 (2 JP): Operator dan If-Else Dasar**
1. **Opening (15 menit)**
   - Review Bab 1: Variabel dan fungsi
   - Introduce decision making dalam programming

2. **Materi Inti (60 menit)**
   - Operator perbandingan (==, !=, <, >, <=, >=)
   - Operator logika (&&, ||, !)
   - If-else structure dan syntax
   - Truth table untuk logical operators

3. **Praktik (15 menit)**
   - Soal 1: Kalkulator BMI
   - Soal 2: Tahun Kabisat

### **Pertemuan 2 (2 JP): Nested If dan Switch-Case**
1. **Review (10 menit)**
   - Q&A tentang logical operators
   - Common mistakes dari pertemuan sebelumnya

2. **Materi Inti (60 menit)**
   - Nested if statements
   - Switch-case vs if-else (kapan menggunakan mana)
   - Fall-through behavior dalam switch
   - Complex conditional patterns

3. **Praktik (20 menit)**
   - Soal 3: Grade Calculator Advanced
   - Soal 4: Validasi Tanggal

### **Pertemuan 3 (2 JP): Advanced Conditionals**
1. **Warming Up (10 menit)**
   - Review nested if dan switch-case

2. **Problem Solving Session (70 menit)**
   - Soal 5: Klasifikasi Karakter
   - Soal 6: Konverter Angka  
   - Soal 7: Sistem Parkir

### **Pertemuan 4 (2 JP): OSN-Level Challenges + TLX**
1. **Challenge Problems (50 menit)**
   - Soal 8: Kalkulator Pajak (progressive calculation)
   - Analysis of complex business logic

2. **TLX Integration (30 menit)**
   - Setup TLX Basic Chapter 3 problems
   - Demo submission process
   - Assign homework: Complete TLX Basic Ch3A-3D

---

## 📋 **Checklist Kompetensi Siswa**

Pastikan siswa menguasai:
- [ ] Semua operator perbandingan (==, !=, <, >, <=, >=)
- [ ] Logical operators (&&, ||, !) dan short-circuit evaluation
- [ ] If-else structure dengan multiple conditions
- [ ] Nested if untuk complex decision making
- [ ] Switch-case untuk discrete values
- [ ] Fall-through vs break behavior
- [ ] Edge case handling dan input validation
- [ ] Progressive calculation patterns
- [ ] Code organization untuk complex conditionals

---

## 🎓 **Tips Mengajar Efektif**

### **1. Gunakan Truth Tables untuk Logic**
```
A     B     A && B    A || B    !A
true  true    true     true    false
true  false   false    true    false
false true    false    true    true
false false   false    false   true
```

### **2. Real-World Analogies**
- **If-else** = "Rambu lalu lintas" (merah=stop, hijau=jalan)
- **Switch-case** = "Menu restoran" (pilih 1,2,3,4...)
- **Nested if** = "Sistem keamanan berlapis" (cek ID → cek akses → cek waktu)

### **3. Common Pitfalls & Solutions**
```cpp
// ❌ SALAH: Assignment vs Comparison
if (x = 5) { ... }  // Always true!

// ✅ BENAR: Use comparison
if (x == 5) { ... }

// ❌ SALAH: Floating point equality
if (result == 3.14159) { ... }  // May fail!

// ✅ BENAR: Use epsilon for floating point
if (abs(result - 3.14159) < 0.0001) { ... }

// ❌ SALAH: Missing break in switch
switch (grade) {
    case 'A': cout << "Excellent";
    case 'B': cout << "Good";  // Falls through!
}

// ✅ BENAR: Always include break
switch (grade) {
    case 'A': cout << "Excellent"; break;
    case 'B': cout << "Good"; break;
}
```

### **4. Interactive Teaching Techniques**
- **Live debugging session** - Students find logical errors
- **Flowchart drawing** before coding
- **Peer programming** untuk complex nested conditions
- **"Human compiler"** - Trace execution manually

---

## 🔧 **Setup Lab/Classroom**

### **File yang Perlu Disiapkan:**
1. All `soal*.cpp` files - Working solutions
2. `demo.sh` - Automated testing script
3. `tlx_roadmap.md` - TLX progression guide
4. Truth table handouts
5. Flowchart templates

### **Demo Commands:**
```bash
# Quick test satu soal
echo -e "170\n65" | ./soal1  # BMI calculator

# Test edge cases
echo -e "29\n2\n2024" | ./soal4  # Valid leap year date
echo -e "29\n2\n2023" | ./soal4  # Invalid non-leap year

# Progressive calculation demo  
echo "75000000" | ./soal8  # Tax calculation
```

---

## 🏆 **Assessment/Penilaian**

### **Rubrik Penilaian (0-100):**
- **Logic Correctness (35%)** - Apakah conditional logic benar?
- **Code Structure (20%)** - Nested if vs switch usage yang tepat?
- **TLX Progress (25%)** - Berapa soal TLX Chapter 3 yang solved?
- **Edge Case Handling (10%)** - Handle invalid inputs?
- **Code Readability (10%)** - Clean, well-organized conditions?

### **Progressive Assessment:**
- **Week 1**: TLX Basic 3A-3C + local soal 1-2 (Target: 5/5)
- **Week 2**: TLX Basic 3D-3F + local soal 3-5 (Target: 6/6)  
- **Week 3**: TLX Basic 3G-3I + local soal 6-8 (Target: 6/6)
- **Week 4**: 3+ TROC conditional problems (Target: 3+ AC)

### **Mini Quiz (20 menit):**
```cpp
1. Apa output dari: cout << (5 > 3 && 2 < 1);
2. Tulis kondisi untuk cek tahun kabisat
3. Kapan menggunakan switch vs if-else?
4. Debug kode switch yang missing break
```

---

## 🎯 **Project Akhir Bab: Multi-Function Calculator**

Buatlah kalkulator yang bisa:
- **Basic operations**: +, -, *, /, % dengan validation
- **Advanced functions**: factorial, power, root
- **Unit conversions**: suhu, panjang, berat
- **Validation**: Handle division by zero, negative inputs
- **Menu system**: Switch-case based navigation

**Assessment Criteria:**
- Correct conditional logic ✓
- Proper input validation ✓  
- Clean switch-case structure ✓
- User-friendly error messages ✓
- Edge case handling ✓

---

## 🚀 **Bridge ke Bab Selanjutnya**

**Persiapan Bab 3: Struktur Perulangan**
- Tanyakan: "Bagaimana jika kita ingin mengulangi operasi yang sama?"
- Show limitation: "Kalau mau cek 100 angka prima, tidak mungkin pakai 100 if!"
- Teaser: "Next chapter akan belajar for, while, dan nested loops!"

**Prerequisites Check:**
- [ ] Comfortable dengan if-else chains
- [ ] Can debug logical conditions
- [ ] Understands when to use switch vs if-else
- [ ] Ready untuk iterative thinking

**Connection Activities:**
- "Hitung faktorial 5!" → Lead ke concept of repetition
- "Print 1-10" → Manual vs automatic approach
- "Find semua bilangan genap 1-20" → Pattern recognition

Perfect foundation untuk masuk ke dunia loops! 🎯