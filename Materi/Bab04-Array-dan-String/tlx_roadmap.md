# 🛣️ TLX ROADMAP: BAB 4 - ARRAY DAN STRING

> **Platform**: [Training Gate Indonesia (TLX)](https://tlx.toki.id/)  
> **Target**: Menguasai struktur data array dan string untuk OSN  
> **Prerequisites**: Bab 1-3 (Variables, Control Flow, Loops) ✅

## 🎯 **LEARNING PATH OVERVIEW**

| **Week** | **TLX Chapters** | **Local Programs** | **Focus Area** | **Success Target** |
|----------|------------------|-------------------|----------------|-------------------|
| **Week 1** | Chapter 6A-6B | Soal 1-2 | Array fundamentals | 4/4 AC |
| **Week 2** | Chapter 6C-6D | Soal 3-4 | Sorting & searching | 4/4 AC |
| **Week 3** | Chapter 7A-7C | Soal 5-6 | String processing | 5/5 AC |
| **Week 4** | Chapter 6E-6F + 7D | Soal 7-8 | Advanced techniques | 6/6 AC |

---

## 📊 **CHAPTER 6: ARRAY (LARIK)**

### **6A: Array Dasar**
**Konsep**: Declaration, initialization, indexing, basic operations

**Soal Wajib**:
1. **Input/Output Array** - Basic array I/O
2. **Statistik Array** - Min, max, sum, average
3. **Reverse Array** - Membalik urutan elemen
4. **Copy Array** - Menyalin array ke array lain

**Korelasi dengan Materi**:
- ✅ Soal 1 (Array Statistics Calculator) - Covers statistical operations
- ✅ README Subbab 4.1 - Array fundamentals

**Tips & Tricks**:
```cpp
// Efficient array input
int n; cin >> n;
vector<int> arr(n);
for (int& x : arr) cin >> x;  // Reference untuk input langsung

// Safe array bounds checking  
if (i >= 0 && i < n) {  // Always check bounds!
    arr[i] = value;
}
```

---

### **6B: Operasi Array**
**Konsep**: Searching, frequency counting, array manipulation

**Soal Wajib**:
1. **Linear Search** - Mencari elemen dalam array
2. **Frequency Count** - Menghitung kemunculan elemen
3. **Array Rotation** - Memutar array ke kiri/kanan  
4. **Duplicate Removal** - Menghapus elemen duplikat

**Korelasi dengan Materi**:
- ✅ Soal 1 (Statistics) - Frequency analysis
- ✅ README Subbab 4.2 - Searching algorithms

**Performance Tips**:
```cpp
// O(n) frequency counting dengan map
map<int, int> freq;
for (int x : arr) freq[x]++;

// O(1) average lookup time
if (freq.find(target) != freq.end()) {
    cout << "Found with frequency: " << freq[target] << endl;
}
```

---

### **6C: Algoritma Pengurutan**
**Konsep**: Bubble sort, selection sort, insertion sort basics

**Soal Wajib**:
1. **Bubble Sort Implementation** - Manual bubble sort
2. **Selection Sort Analysis** - Count comparisons & swaps
3. **Sort Validation** - Cek apakah array sudah terurut
4. **Partial Sorting** - Sort hanya sebagian array

**Korelasi dengan Materi**:
- ✅ Soal 4 (Efficient Array Sorter) - Multiple sorting algorithms
- ✅ README Subbab 4.2 - Sorting theory & implementation

**Optimization Insights**:
```cpp
// Early termination bubble sort
bool swapped = false;
for (int j = 0; j < n-i-1; j++) {
    if (arr[j] > arr[j+1]) {
        swap(arr[j], arr[j+1]);
        swapped = true;
    }
}
if (!swapped) break;  // Already sorted!
```

---

### **6D: Binary Search**
**Konsep**: Binary search algorithm, sorted array requirements

**Soal Wajib**:
1. **Basic Binary Search** - Find element in sorted array
2. **First/Last Occurrence** - Find boundaries in sorted array
3. **Search Insert Position** - Where to insert element
4. **Peak Element** - Find local maximum

**Korelasi dengan Materi**:
- ✅ README Subbab 4.2 - Binary search implementation
- ✅ Soal 4 - Includes STL sort for preparation

**Algorithm Template**:
```cpp
int binarySearch(vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;  // Overflow safe
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;  // Not found
}
```

---

### **6E: Array 2D (Matriks)**
**Konsep**: 2D arrays, matrix operations, traversal patterns

**Soal Wajib**:
1. **Matrix Input/Output** - Basic matrix I/O dengan formatting
2. **Matrix Addition** - Penjumlahan dua matriks
3. **Diagonal Sums** - Primary & secondary diagonal
4. **Spiral Traversal** - Matrix traversal dalam pola spiral

**Korelasi dengan Materi**:
- ✅ Soal 3 (Matrix Diagonal Processor) - Complete matrix operations
- ✅ README Subbab 4.4 - 2D array theory & algorithms

**Matrix Patterns**:
```cpp
// Row-major traversal (cache-friendly)
for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
        process(matrix[i][j]);
    }
}

// Diagonal access patterns
// Primary: matrix[i][i]
// Secondary: matrix[i][n-1-i]
```

---

### **6F: Advanced Array Techniques**
**Konsep**: Two pointers, sliding window, prefix sums

**Soal Wajib**:
1. **Two Sum Problem** - Find pair with target sum
2. **Subarray Maximum Sum** - Kadane's algorithm introduction
3. **Array Partitioning** - Rearrange by condition
4. **Merge Intervals** - Overlapping interval problems

**Korelasi dengan Materi**:
- ✅ Soal 8 (Advanced Array Merger) - Complex merging techniques
- ✅ README Subbab 4.5 - Two pointer technique

**Two Pointer Template**:
```cpp
// Two pointers for sorted array
int left = 0, right = n - 1;
while (left < right) {
    int sum = arr[left] + arr[right];
    if (sum == target) return true;
    else if (sum < target) left++;
    else right--;
}
```

---

## 🔤 **CHAPTER 7: STRING**

### **7A: String Dasar**
**Konsep**: String declaration, input/output, basic operations

**Soal Wajib**:
1. **String I/O** - Input string dengan spasi
2. **String Length & Access** - Length calculation & character access
3. **String Concatenation** - Menggabungkan string
4. **Character Classification** - Alphabetic, numeric, special chars

**Korelasi dengan Materi**:
- ✅ Soal 5 (Character Frequency Analyzer) - Complete character analysis
- ✅ README Subbab 4.3 - String fundamentals

**String I/O Best Practices**:
```cpp
// For single word
string word;
cin >> word;

// For full line with spaces
string line;
getline(cin, line);

// Clear input buffer before getline
cin.ignore();
getline(cin, line);
```

---

### **7B: String Operations** 
**Konsep**: Substring, find operations, string manipulation

**Soal Wajib**:
1. **Substring Operations** - Extract parts of string
2. **String Search** - Find pattern in text
3. **String Replace** - Replace all occurrences
4. **Case Conversion** - Upper/lowercase conversion

**Korelasi dengan Materi**:
- ✅ Soal 2 (String Pattern Matcher) - Advanced pattern matching
- ✅ README Subbab 4.3 - String operations

**Efficient String Operations**:
```cpp
// Case-insensitive comparison
string lower1 = str1, lower2 = str2;
transform(lower1.begin(), lower1.end(), lower1.begin(), ::tolower);
transform(lower2.begin(), lower2.end(), lower2.begin(), ::tolower);
return lower1 == lower2;
```

---

### **7C: String Algorithms**
**Konsep**: Palindrome, anagram, pattern matching algorithms  

**Soal Wajib**:
1. **Palindrome Check** - Various palindrome problems
2. **Anagram Detection** - Check if two strings are anagrams
3. **String Reversal** - Multiple reversal techniques
4. **Longest Common Substring** - DP introduction

**Korelasi dengan Materi**:
- ✅ Soal 7 (String Palindrome Generator) - Comprehensive palindrome analysis
- ✅ README Subbab 4.3 - String algorithms

**Palindrome Optimization**:
```cpp
// Efficient palindrome check
bool isPalindrome(const string& s) {
    int n = s.length();
    for (int i = 0; i < n/2; i++) {
        if (s[i] != s[n-1-i]) return false;
    }
    return true;
}
```

---

### **7D: Advanced String Processing**
**Konsep**: KMP algorithm introduction, string hashing, advanced patterns

**Soal Wajib**:
1. **String Matching** - Efficient pattern search
2. **String Compression** - Basic compression algorithms
3. **Lexicographic Ordering** - String comparison & sorting
4. **String Permutations** - Generate all permutations

**Korelasi dengan Materi**:
- ✅ Soal 6 (2D Array Path Finder) - Path representation as strings
- ✅ Soal 7 (Palindrome Generator) - Permutation algorithms

---

## 🎯 **MILESTONE ASSESSMENTS**

### **Week 1 Checkpoint: Array Mastery**
**Must Complete**:
- TLX 6A: 4/4 problems ✅
- TLX 6B: 4/4 problems ✅  
- Local Soal 1: Array Statistics Calculator ✅
- Local Soal 2: String Pattern Matcher ✅

**Success Criteria**: 
- Can handle array I/O efficiently
- Understands indexing and bounds checking
- Implements basic search algorithms
- Analyzes algorithm time complexity

---

### **Week 2 Checkpoint: Sorting & Searching**
**Must Complete**:
- TLX 6C: 4/4 problems ✅
- TLX 6D: 4/4 problems ✅
- Local Soal 3: Matrix Diagonal Processor ✅  
- Local Soal 4: Efficient Array Sorter ✅

**Success Criteria**:
- Masters bubble, selection, insertion sort
- Implements binary search correctly
- Handles 2D array operations
- Compares sorting algorithm performance

---

### **Week 3 Checkpoint: String Processing**  
**Must Complete**:
- TLX 7A: 4/4 problems ✅
- TLX 7B: 4/4 problems ✅
- TLX 7C: 4/4 problems ✅
- Local Soal 5: Character Frequency Analyzer ✅
- Local Soal 6: 2D Array Path Finder ✅

**Success Criteria**:
- Proficient in string I/O and manipulation
- Implements palindrome and anagram algorithms
- Handles character frequency analysis
- Solves basic 2D pathfinding problems

---

### **Week 4 Checkpoint: Advanced Techniques**
**Must Complete**:
- TLX 6E: 4/4 problems ✅  
- TLX 6F: 4/4 problems ✅
- TLX 7D: 4/4 problems ✅
- Local Soal 7: String Palindrome Generator ✅
- Local Soal 8: Advanced Array Merger ✅

**Success Criteria**:
- Masters advanced array techniques (two pointers, merging)
- Implements complex string algorithms
- Ready for competitive programming problems
- Understands space/time complexity tradeoffs

---

## 🚀 **BEYOND TLX: OSN PREPARATION**

### **Competitive Programming Patterns**
After completing TLX Chapters 6-7, focus on these OSN-specific patterns:

1. **Array Manipulation**: Rotation, partitioning, rearrangement
2. **String Processing**: Pattern matching, text processing, lexicographic problems  
3. **Matrix Operations**: Pathfinding, transformation, optimization
4. **Merge Techniques**: Complex data combination and analysis

### **Performance Optimization**
- **Memory Usage**: Prefer `vector` over fixed arrays for dynamic sizing
- **Cache Efficiency**: Use row-major access for 2D arrays
- **Algorithm Selection**: Choose appropriate sorting/searching algorithm based on constraints
- **Input/Output**: Use fast I/O techniques for large datasets

### **Common OSN Problem Types**
1. **Data Processing**: Statistical analysis, frequency counting
2. **Pattern Recognition**: String matching, sequence analysis  
3. **Path Problems**: Matrix traversal, shortest paths
4. **Optimization**: Minimize operations, maximize efficiency

---

## 📈 **PROGRESS TRACKING SHEET**

### **TLX Chapter Completion**
- [ ] **6A**: Array Dasar (4 problems)
- [ ] **6B**: Operasi Array (4 problems)  
- [ ] **6C**: Algoritma Pengurutan (4 problems)
- [ ] **6D**: Binary Search (4 problems)
- [ ] **6E**: Array 2D (4 problems)
- [ ] **6F**: Advanced Array (4 problems)
- [ ] **7A**: String Dasar (4 problems)
- [ ] **7B**: String Operations (4 problems)
- [ ] **7C**: String Algorithms (4 problems)
- [ ] **7D**: Advanced String (4 problems)

### **Local Problem Completion**
- [ ] **Soal 1**: Array Statistics Calculator
- [ ] **Soal 2**: String Pattern Matcher  
- [ ] **Soal 3**: Matrix Diagonal Processor
- [ ] **Soal 4**: Efficient Array Sorter
- [ ] **Soal 5**: Character Frequency Analyzer
- [ ] **Soal 6**: 2D Array Path Finder
- [ ] **Soal 7**: String Palindrome Generator
- [ ] **Soal 8**: Advanced Array Merger

### **Skill Assessment Rubric**
| **Skill Level** | **Array Operations** | **String Processing** | **Algorithm Design** | **Performance** |
|-----------------|---------------------|---------------------|---------------------|-----------------|
| **Beginner** | Basic I/O, simple operations | String input/output, length | Linear search, basic sort | O(n²) acceptable |
| **Intermediate** | Sorting, searching, 2D arrays | Pattern matching, palindrome | Binary search, two pointers | O(n log n) preferred |
| **Advanced** | Complex merging, optimization | Advanced algorithms, hashing | Custom comparators, space efficiency | O(n) or better when possible |

---

## 🎯 **FINAL OSN READINESS CHECK**

Before proceeding to **Bab 5 (Advanced Algorithms)**, ensure mastery of:

✅ **Array Fundamentals**: Declaration, indexing, bounds checking  
✅ **Sorting Algorithms**: Implementation and complexity analysis  
✅ **Search Techniques**: Linear and binary search variations  
✅ **String Processing**: Manipulation, pattern matching, algorithms  
✅ **2D Arrays**: Matrix operations, pathfinding basics  
✅ **Performance Awareness**: Time/space complexity considerations  

**Target Achievement**: **36/40 TLX problems + 8/8 local programs = 44/48 total (92% completion rate)**

Perfect foundation untuk advanced algorithmic thinking! 🔥📊➡️🏆