# 🏆 SOAL TANTANGAN LEVEL OSN - BAB 3

## **SOAL 4: Pattern Generator** ⭐⭐⭐
Buatlah program yang menghasilkan berbagai pola berdasarkan input.

**Input:** 
- Jenis pola (1-5) 
- Ukuran n

**Pola yang tersedia:**
1. Segitiga angka
2. Diamond bintang  
3. Pola Pascal triangle
4. Spiral numbers
5. Hollow rectangle

**Contoh Output untuk n=5:**
```
Pola 1:          Pola 2:
1                  *
1 2              * * *
1 2 3          * * * * *
1 2 3 4          * * *
1 2 3 4 5          *
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Pola I](https://tlx.toki.id/courses/basic/chapters/05/problems/D)
- [Pemrograman Dasar - Pola II](https://tlx.toki.id/courses/basic/chapters/05/problems/E)

---

## **SOAL 5: Digital Root Calculator** ⭐⭐
Hitung digital root dari sebuah bilangan (keep summing digits until single digit).

**Algorithm:**
1. Sum all digits
2. If result > 9, repeat step 1
3. Continue until single digit

**Input:** Bilangan bulat positif
**Output:** Digital root dan proses perhitungan

**Contoh:**
```
Input: 9875
9 + 8 + 7 + 5 = 29
2 + 9 = 11  
1 + 1 = 2
Digital root: 2
```

🔗 **TLX Practice:**
- [Pemrograman Dasar - Digital Root](https://tlx.toki.id/courses/basic/chapters/05/problems/F)

---

## **SOAL 6: Perfect Number Finder** ⭐⭐⭐
Cari semua perfect numbers dalam range [1, n].
Perfect number = jumlah pembagi proper = bilangan itu sendiri

**Contoh:** 6 = 1 + 2 + 3 (pembagi proper: 1, 2, 3)

**Input:** Bilangan n (1 ≤ n ≤ 10000)
**Output:** Semua perfect numbers dan pembaginya

🔗 **TLX Practice:**
- [Pemrograman Dasar - Perfect Number](https://tlx.toki.id/courses/basic/chapters/05/problems/G)

---

## **SOAL 7: Matrix Operations** ⭐⭐⭐⭐
Implementasikan operasi matrix dasar:
1. Matrix addition
2. Matrix multiplication  
3. Matrix transpose
4. Matrix determinant (2x2, 3x3)

**Input:** 
- Operasi (1-4)
- Ukuran matrix dan elemen-elemennya

**Output:** Hasil operasi matrix

🔗 **TLX Practice:**
- [Pemrograman Dasar - Matrix](https://tlx.toki.id/courses/basic/chapters/06/problems/A)
- [TOKI Regular Open Contest - Matrix Ops](https://tlx.toki.id/problems/troc-4/B)

---

## **SOAL 8: Game of Life Simulation** ⭐⭐⭐⭐⭐
Implementasikan Conway's Game of Life untuk n generasi.

**Rules:**
1. Live cell with 2-3 neighbors survives
2. Dead cell with exactly 3 neighbors becomes alive  
3. All other cells die or stay dead

**Input:**
- Grid size m×n
- Initial configuration
- Number of generations

**Output:** Grid setiap generasi

🔗 **TLX Practice:**
- [TOKI Regular Open Contest - Cellular Automata](https://tlx.toki.id/problems/troc-5/C)

---

## **SOAL 9: Number Sequence Analyzer** ⭐⭐⭐
Analisis pola dalam sequence angka:
- Arithmetic progression
- Geometric progression  
- Fibonacci-like sequences
- Prime sequences

**Input:** Sequence of numbers
**Output:** Pattern type dan next numbers

🔗 **TLX Practice:**
- [Pemrograman Dasar - Sequence Analysis](https://tlx.toki.id/courses/basic/chapters/05/problems/H)

---

## **SOAL 10: Nested Loop Optimization** ⭐⭐⭐⭐
Given nested loops, optimize untuk minimize time complexity.

**Challenge:** 
- Count pairs (i,j) where i < j and arr[i] + arr[j] = target
- Find all subarrays with sum = k
- Count inversions dalam array

**Focus:** Loop optimization techniques dan time complexity

🔗 **TLX Practice:**
- [TOKI Regular Open Contest - Optimization](https://tlx.toki.id/problems/troc-6/A)

---

## 🎯 **Advanced Loop Patterns untuk OSN:**

### **Pattern 1: Two Pointers**
```cpp
// Find pair dengan sum tertentu
int left = 0, right = n - 1;
while (left < right) {
    int sum = arr[left] + arr[right];
    if (sum == target) return true;
    else if (sum < target) left++;
    else right--;
}
```

### **Pattern 2: Sliding Window**
```cpp
// Maximum sum subarray of size k
int maxSum = 0, windowSum = 0;
for (int i = 0; i < k; i++) windowSum += arr[i];
maxSum = windowSum;

for (int i = k; i < n; i++) {
    windowSum += arr[i] - arr[i-k];
    maxSum = max(maxSum, windowSum);
}
```

### **Pattern 3: Nested Optimization**
```cpp
// Instead of O(n³), optimize to O(n²)
for (int i = 0; i < n; i++) {
    unordered_set<int> seen;
    for (int j = i + 1; j < n; j++) {
        int needed = target - arr[i] - arr[j];
        if (seen.count(needed)) {
            // Found triplet
        }
        seen.insert(arr[j]);
    }
}
```

### **Pattern 4: Early Termination**
```cpp
// Break early when condition met
for (int i = 0; i < n && !found; i++) {
    for (int j = i + 1; j < n; j++) {
        if (condition_met) {
            found = true;
            break;
        }
    }
}
```

---

## 🧮 **Mathematical Loop Applications:**

### **Number Theory:**
- Sieve of Eratosthenes (prime generation)
- Euclidean algorithm (GCD/LCM)
- Modular exponentiation
- Factorization algorithms

### **Combinatorics:**
- Generating permutations
- Calculating combinations C(n,r)  
- Pascal's triangle construction
- Catalan numbers

### **Numerical Methods:**
- Newton-Raphson iteration
- Series summation (Taylor, Maclaurin)
- Numerical integration
- Matrix operations

Ready untuk practice advanced loop programming! 🚀