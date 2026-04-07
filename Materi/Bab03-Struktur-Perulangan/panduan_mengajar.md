# 👨‍🏫 PANDUAN MENGAJAR BAB 3: STRUKTUR PERULANGAN

## 🎯 **Struktur Pembelajaran (8-10 Jam Pelajaran)**

### **Pertemuan 1 (2 JP): For Loop Fundamentals**
1. **Opening (15 menit)**
   - Review Bab 2: Conditional structures
   - Motivasi: "Bagaimana menghitung 1+2+3+...+1000 tanpa menulis 1000 baris?"

2. **Materi Inti (60 menit)**
   - Anatomy of for loop (initialization, condition, update)
   - Counting patterns (1-n, genap, ganjil, countdown)
   - Loop variables dan scope
   - Common for loop variations

3. **Praktik (15 menit)**
   - Soal 1: Factorial Calculator
   - Simple counting exercises

### **Pertemuan 2 (2 JP): While Loop & Applications**
1. **Review (10 menit)**
   - Q&A tentang for loop mechanics

2. **Materi Inti (60 menit)**
   - While vs for: kapan menggunakan mana?
   - Input processing dengan while
   - Algorithm: Euclidean GCD
   - Menu systems dengan do-while
   - Infinite loop prevention

3. **Praktik (20 menit)**
   - Soal 2: Fibonacci Sequence
   - Menu-driven calculator exercise

### **Pertemuan 3 (2 JP): Nested Loops & Patterns**
1. **Concept Building (15 menit)**
   - 2D thinking: rows dan columns
   - Matrix visualization

2. **Materi Inti (50 menit)**
   - Nested loop structure
   - Pattern generation (triangle, diamond, numbers)
   - Time complexity introduction O(n²)
   - Break dan continue dalam nested loops

3. **Praktik (25 menit)**
   - Soal 3: Prime Counter  
   - Soal 4: Pattern Generator

### **Pertemuan 4 (2 JP): Mathematical Applications**
1. **Algorithm Focus (20 menit)**
   - Number theory dengan loops
   - Sieve of Eratosthenes explanation

2. **Advanced Practice (60 menit)**
   - Soal 5: Digital Root Calculator
   - Soal 6: Perfect Number Finder
   - Algorithm analysis dan optimization

### **Pertemuan 5 (2 JP): Optimization & TLX Practice**
1. **Performance Tuning (30 menit)**
   - Loop optimization techniques
   - Early termination strategies
   - Space vs time complexity

2. **TLX Integration (50 menit)**
   - Complete TLX Basic Chapter 5A-5D
   - Live problem solving session
   - Assign homework: TLX 5E-5H

---

## 📋 **Checklist Kompetensi Siswa**

### **Basic Loop Mastery:**
- [ ] Can write syntactically correct for/while/do-while
- [ ] Understands initialization, condition, update pattern
- [ ] Can implement counting, summing, factorial
- [ ] Handles input processing dengan while loops

### **Intermediate Skills:**
- [ ] Masters nested loop untuk 2D patterns
- [ ] Can implement break dan continue effectively
- [ ] Understands time complexity O(n) vs O(n²)
- [ ] Can generate geometric patterns

### **Advanced Applications:**
- [ ] Implements mathematical algorithms (GCD, sieve)
- [ ] Optimizes loops for better performance
- [ ] Handles large input dengan time constraints
- [ ] Ready untuk array dan string processing

---

## 🎓 **Tips Mengajar Efektif**

### **1. Visual Learning Aids**
```
For loop visualization:
   i=0  i=1  i=2  i=3  i=4  i=5
   ↓    ↓    ↓    ↓    ↓    ↓
  [0]  [1]  [2]  [3]  [4]  END
```

### **2. Progressive Complexity**
Start simple → Build complexity gradually
```cpp
// Level 1: Basic counting
for (int i = 1; i <= 5; i++) cout << i << " ";

// Level 2: Pattern recognition  
for (int i = 1; i <= 5; i++) cout << i * i << " ";

// Level 3: Nested patterns
for (int i = 1; i <= 5; i++) {
    for (int j = 1; j <= i; j++) cout << j << " ";
    cout << endl;
}
```

### **3. Common Pitfalls & Solutions**
```cpp
// ❌ INFINITE LOOP
int i = 0;
while (i < 10) {
    cout << i;  // Missing i++!
}

// ✅ CORRECT VERSION
int i = 0;
while (i < 10) {
    cout << i;
    i++;  // Always update condition variable!
}

// ❌ OFF-BY-ONE ERROR
for (int i = 1; i <= n; i++) {
    arr[i] = value;  // Wrong if array is 0-indexed!
}

// ✅ CORRECT INDEX
for (int i = 0; i < n; i++) {
    arr[i] = value;  // Match array indexing
}

// ❌ WRONG NESTED BOUNDS
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {  // Creates square, not triangle
        // Should be j <= i for triangle
    }
}
```

### **4. Interactive Teaching Methods**
- **"Human Loops"** - Students act as iterations
- **Whiteboard tracing** - Step through loops manually  
- **Pattern prediction** - Guess output before running
- **Debug competitions** - Find dan fix loop bugs

---

## 🔧 **Lab Setup & Demo Materials**

### **Essential Files:**
1. All `soal*.cpp` - Complete working solutions
2. `demo.sh` - Automated testing script  
3. `tlx_roadmap.md` - TLX progression guide
4. Pattern handouts - Visual references
5. Algorithm flowcharts

### **Quick Demo Commands:**
```bash
# Test factorial
echo "5" | ./soal1

# Test fibonacci  
echo "10" | ./soal2

# Test prime counter
echo -e "1\n100" | ./soal3

# Test pattern (triangle)
echo -e "1\n5" | ./soal4

# Test digital root
echo "9875" | ./soal5

# Test perfect numbers (analysis mode)
echo -e "2\n28" | ./soal6
```

---

## 🏆 **Assessment & Evaluation**

### **Rubrik Penilaian (0-100):**
- **Loop Syntax Mastery (25%)** - Correct for/while/do-while structure
- **Logic Implementation (30%)** - Proper initialization, condition, update
- **Nested Loop Skills (20%)** - Pattern generation dan 2D thinking
- **TLX Performance (15%)** - Chapter 5 problem completion rate
- **Optimization Awareness (10%)** - Understanding time complexity

### **Milestone Assessment:**
| Week | Target Skills | Problems | Success Criteria |
|------|---------------|----------|------------------|
| Week 1 | Basic loops | TLX 5A-5B + local 1-2 | 4/4 problems AC |
| Week 2 | While & applications | TLX 5C + local 3 | 2/2 problems AC |
| Week 3 | Nested loops | TLX 5D-5E + local 4 | 3/3 problems AC |
| Week 4 | Math applications | TLX 5F-5H + local 5-6 | 5/5 problems AC |

### **Practical Exam (30 menit):**
1. **Live coding**: Factorial calculation (5 min)
2. **Pattern creation**: Generate specific 2D pattern (10 min)  
3. **Algorithm implementation**: Prime checker (10 min)
4. **Debug challenge**: Fix broken nested loop (5 min)

---

## 🔄 **Loop Optimization Workshop**

### **Time Complexity Awareness:**
```cpp
// O(n²) - Inefficient
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        if (arr[i] + arr[j] == target) found = true;
    }
}

// O(n log n) - Better dengan sorting + two pointers  
sort(arr, arr + n);
int left = 0, right = n - 1;
while (left < right) {
    int sum = arr[left] + arr[right];
    if (sum == target) return true;
    else if (sum < target) left++;
    else right--;
}
```

### **Memory Optimization:**
```cpp
// Space-heavy: Store all Fibonacci numbers
vector<int> fib(n);
fib[0] = 0; fib[1] = 1;
for (int i = 2; i < n; i++) fib[i] = fib[i-1] + fib[i-2];

// Space-efficient: Only keep last two values
int prev2 = 0, prev1 = 1;
for (int i = 2; i < n; i++) {
    int curr = prev1 + prev2;
    prev2 = prev1; prev1 = curr;
}
```

---

## 🚀 **Bridge ke Bab Selanjutnya**

### **Persiapan Bab 4: Array dan String**
- **Connection**: "Loops adalah engine untuk memproses arrays!"
- **Motivation**: "Bagaimana menyimpan dan memproses 1000 data sekaligus?"
- **Preview**: Sorting, searching, string manipulation

### **Prerequisites Check:**
- [ ] Comfortable dengan nested loops
- [ ] Can optimize basic loop structures  
- [ ] Understands time complexity basics
- [ ] Ready untuk data structure thinking

### **Transition Activities:**
- **"Memory Game"**: Show limitations of individual variables
- **"Data Processing Challenge"**: Process student grades (lead to arrays)  
- **"Pattern Storage"**: Save generated patterns (lead to 2D arrays)

---

## 📚 **Extended Learning Resources**

### **Algorithm Visualization:**
- **VisuAlgo.net**: Loop dan algorithm visualization
- **Python Tutor**: Step-by-step execution
- **Sorting animations**: Bubble sort dengan nested loops

### **Practice Platforms:**
- **TLX Basic Chapter 5**: Structured progression
- **HackerRank**: Loop challenges  
- **Codeforces**: Div2 A problems (loop-heavy)

### **Mathematical Applications:**
- **Project Euler**: Mathematical programming challenges
- **OEIS**: Integer sequence database
- **Wolfram MathWorld**: Mathematical algorithm references

Perfect preparation untuk advanced algorithmic thinking! 🔄➡️📊