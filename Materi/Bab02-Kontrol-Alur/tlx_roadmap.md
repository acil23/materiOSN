# 🎯 TLX TRAINING ROADMAP - BAB 2: KONTROL ALUR

## 📋 **Progression Path untuk Siswa**

### **📚 Course: Pemrograman Dasar - Percabangan**
**Link:** https://tlx.toki.id/courses/basic/chapters/03

#### **Phase 1: Basic Conditionals (Chapter 3A-3D)**
✅ Fundamental if-else structures

| No | Judul Soal | Difficulty | Konsep | Status |
|----|------------|------------|---------|--------|
| A  | [BMI](https://tlx.toki.id/courses/basic/chapters/03/problems/A) | ⭐⭐ | If-else ranges | □ |
| B  | [Kategori](https://tlx.toki.id/courses/basic/chapters/03/problems/B) | ⭐⭐ | Multiple conditions | □ |
| C  | [Kabisat](https://tlx.toki.id/courses/basic/chapters/03/problems/C) | ⭐⭐ | Complex boolean logic | □ |
| D  | [Nilai Akhir](https://tlx.toki.id/courses/basic/chapters/03/problems/D) | ⭐⭐⭐ | Weighted calculations | □ |

#### **Phase 2: Advanced Conditionals (Chapter 3E-3H)**  
🎯 Complex decision making

| No | Judul Soal | Difficulty | Konsep | Status |
|----|------------|------------|---------|--------|
| E  | [Validasi Tanggal](https://tlx.toki.id/courses/basic/chapters/03/problems/E) | ⭐⭐⭐ | Multi-level validation | □ |
| F  | [Karakter](https://tlx.toki.id/courses/basic/chapters/03/problems/F) | ⭐⭐ | Character classification | □ |
| G  | [Angka ke Kata](https://tlx.toki.id/courses/basic/chapters/03/problems/G) | ⭐⭐ | Switch-case usage | □ |
| H  | [Parkir](https://tlx.toki.id/courses/basic/chapters/03/problems/H) | ⭐⭐⭐ | Business logic | □ |

#### **Phase 3: Challenge Problems**
🚀 OSN-level conditional problems

| No | Judul Soal | Difficulty | Konsep | Status |
|----|------------|------------|---------|--------|
| I  | [Pajak](https://tlx.toki.id/courses/basic/chapters/03/problems/I) | ⭐⭐⭐⭐ | Progressive calculations | □ |
| J  | [Sistem Nilai](https://tlx.toki.id/courses/basic/chapters/03/problems/J) | ⭐⭐⭐ | Complex grading | □ |

---

## 🔥 **Extended Practice Problems**

### **TOKI Regular Open Contest (TROC)**
Advanced conditional problems:

| Problem | Difficulty | Focus Area | Link |
|---------|------------|------------|------|
| Tarif Bus | ⭐⭐⭐ | Tiered pricing | [TROC-2/A](https://tlx.toki.id/problems/troc-2/A) |
| Klasifikasi Segitiga | ⭐⭐⭐ | Geometric validation | [TROC-3/A](https://tlx.toki.id/problems/troc-3/A) |
| Pajak Progresif | ⭐⭐⭐⭐ | Complex calculations | [TROC-3/B](https://tlx.toki.id/problems/troc-3/B) |
| Sistem Diskon | ⭐⭐⭐ | Business rules | [TROC-4/A](https://tlx.toki.id/problems/troc-4/A) |

### **OSN Archive - Conditional Problems**
Historical OSN problems focusing on decision making:

| Year | Problem | Difficulty | Description |
|------|---------|------------|-------------|
| OSN 2008 | Problem A | ⭐⭐ | Simple classification |
| OSN 2009 | Problem A | ⭐⭐⭐ | Multi-criteria validation |
| OSN 2010 | Problem B | ⭐⭐⭐ | Complex business logic |
| OSN 2011 | Problem A | ⭐⭐ | Date/time calculations |

---

## 🎯 **Skill Development Tracker**

### **Beginner Level (⭐-⭐⭐):**
**Target**: Master basic if-else structures
- [ ] Can write simple if-else statements
- [ ] Understands comparison operators (==, !=, <, >, <=, >=)
- [ ] Can combine conditions with && and ||
- [ ] Handles basic input validation

**Key Problems**: TLX Basic 3A-3C, soal1-soal3 dari materi kita

### **Intermediate Level (⭐⭐⭐):**
**Target**: Handle complex conditional logic
- [ ] Can write nested if statements effectively
- [ ] Masters switch-case for multiple discrete values
- [ ] Implements multi-criteria decision making
- [ ] Handles edge cases and invalid inputs

**Key Problems**: TLX Basic 3D-3G, soal4-soal6 dari materi kita

### **Advanced Level (⭐⭐⭐⭐):**
**Target**: OSN-ready conditional problem solving
- [ ] Can implement complex business logic
- [ ] Masters progressive/tiered calculations
- [ ] Optimizes conditional structures for readability
- [ ] Handles multiple validation layers

**Key Problems**: TLX Basic 3H-3J, soal7-soal8, TROC problems

---

## 📊 **Assessment Metrics**

### **Progress Tracking:**
| Week | Target | Problems to Solve | Success Criteria |
|------|--------|-------------------|------------------|
| Week 1 | Basic conditionals | TLX 3A-3C + soal1-3 | 6/6 problems AC |
| Week 2 | Complex conditionals | TLX 3D-3G + soal4-6 | 7/7 problems AC |  
| Week 3 | Challenge problems | TLX 3H-3J + soal7-8 | 5/5 problems AC |
| Week 4 | Extended practice | 3+ TROC problems | 3+ problems AC |

### **Key Performance Indicators:**
- **Submission accuracy**: >85% first-attempt success
- **Problem understanding**: Can identify conditional patterns quickly
- **Code quality**: Clean, readable if-else structures
- **Edge case handling**: Consistently handles invalid inputs

---

## 🛠️ **Common Patterns & Templates**

### **Pattern 1: Range Classification**
```cpp
if (value < boundary1) {
    // Category 1
} else if (value < boundary2) {
    // Category 2  
} else if (value < boundary3) {
    // Category 3
} else {
    // Category 4
}
```

### **Pattern 2: Multi-Criteria Validation**
```cpp
bool isValid = true;
string errorMessage = "";

if (condition1) {
    // Check passed
} else {
    isValid = false;
    errorMessage = "Error 1";
}

if (isValid && condition2) {
    // Check passed  
} else if (isValid) {
    isValid = false;
    errorMessage = "Error 2";
}
```

### **Pattern 3: Progressive Calculation**
```cpp
double total = 0;
if (amount <= tier1_limit) {
    total = amount * rate1;
} else if (amount <= tier2_limit) {
    total = tier1_limit * rate1 + (amount - tier1_limit) * rate2;
} else {
    total = tier1_limit * rate1 + (tier2_limit - tier1_limit) * rate2 
            + (amount - tier2_limit) * rate3;
}
```

---

## 🎓 **Tips untuk Guru**

### **Teaching Progression:**
1. **Start with simple comparisons** (==, !=, <, >)
2. **Introduce logical operators** (&&, ||, !) with truth tables
3. **Build up to if-else chains** with real-world examples
4. **Show when to use switch vs if-else**
5. **Practice with nested conditions** gradually
6. **Emphasize edge case testing**

### **Common Student Mistakes:**
```cpp
// ❌ WRONG: Assignment instead of comparison
if (x = 5) { ... }

// ✅ CORRECT: Use comparison operator
if (x == 5) { ... }

// ❌ WRONG: Missing break in switch
switch (grade) {
    case 'A': cout << "Excellent";
    case 'B': cout << "Good";  // Falls through!
}

// ✅ CORRECT: Always include break
switch (grade) {
    case 'A': cout << "Excellent"; break;
    case 'B': cout << "Good"; break;
}
```

### **Interactive Exercises:**
- **Truth table practice** with logical operators
- **Live coding** classification problems
- **Peer debugging** of conditional logic
- **Contest simulation** with time pressure

Ready untuk practice advanced conditional programming! 🚀