# 📊 BAB 4: ARRAY DAN STRING

> **"Arrays dan strings adalah struktur data fundamental yang memungkinkan kita menyimpan dan memproses koleksi data secara efisien"**

## 🎯 **Tujuan Pembelajaran**

Setelah menyelesaikan bab ini, siswa mampu:
1. **Array Mastery**: Mendeklarasi, inisialisasi, dan manipulasi array 1D dan 2D
2. **String Processing**: Mengolah karakter dan string dengan berbagai algoritma
3. **Data Structure Thinking**: Memahami konsep indeks, bounds checking, dan memory layout
4. **Algorithm Implementation**: Searching, sorting, dan pattern matching pada collections
5. **Performance Awareness**: Time dan space complexity untuk operasi array/string
6. **Real-world Applications**: Implementasi aplikasi data processing yang praktis

---

## 📚 **SUBBAB 4.1: ARRAY 1 DIMENSI**

### **4.1.1 Konsep Dasar Array**

Array adalah **koleksi elemen dengan tipe data sama** yang disimpan dalam memori secara berurutan:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Deklarasi dan inisialisasi
    int arr1[5] = {10, 20, 30, 40, 50};        // Static initialization
    int arr2[100];                              // Uninitialized array
    int arr3[5] = {1, 2};                      // Partial initialization: {1, 2, 0, 0, 0}
    
    // Input array dari user
    int n;
    cout << "Masukkan ukuran array: ";
    cin >> n;
    
    int numbers[n];  // Variable Length Array (VLA) - C99 feature
    cout << "Masukkan " << n << " angka:\n";
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
    }
    
    // Output array
    cout << "Array yang dimasukkan: ";
    for (int i = 0; i < n; i++) {
        cout << numbers[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;
    
    return 0;
}
```

### **4.1.2 Indexing dan Bounds**

```cpp
// Array indexing dimulai dari 0
int data[5] = {100, 200, 300, 400, 500};

cout << "Element pertama: " << data[0] << endl;     // 100
cout << "Element terakhir: " << data[4] << endl;    // 500

// ❌ BAHAYA: Out of bounds access
// cout << data[5];  // Undefined behavior!
// cout << data[-1]; // Undefined behavior!

// ✅ SAFE: Selalu check bounds
for (int i = 0; i < 5; i++) {  // i < size, bukan i <= size
    cout << "data[" << i << "] = " << data[i] << endl;
}
```

### **4.1.3 Array Operations**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    // 1. PENJUMLAHAN ELEMEN
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    cout << "Total: " << sum << endl;
    
    // 2. MENCARI MAKSIMUM
    int max_val = arr[0];
    int max_idx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
            max_idx = i;
        }
    }
    cout << "Maximum: " << max_val << " at index " << max_idx << endl;
    
    // 3. REVERSE ARRAY
    for (int i = 0; i < n/2; i++) {
        swap(arr[i], arr[n-1-i]);
    }
    
    cout << "Reversed: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    return 0;
}
```

---

## 🔍 **SUBBAB 4.2: SEARCHING DAN SORTING ARRAY**

### **4.2.1 Linear Search**

```cpp
// Mencari elemen dalam array tidak terurut
int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;  // Return index jika ditemukan
        }
    }
    return -1;  // Return -1 jika tidak ditemukan
}

// Implementasi dengan multiple occurrences
vector<int> findAllOccurrences(int arr[], int n, int target) {
    vector<int> indices;
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            indices.push_back(i);
        }
    }
    return indices;
}
```

### **4.2.2 Binary Search**

```cpp
// Hanya untuk array yang sudah terurut!
int binarySearch(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;  // Avoid overflow
        
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;  // Not found
}

// Time Complexity: O(log n) vs O(n) untuk linear search
```

### **4.2.3 Bubble Sort**

```cpp
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;  // Optimization: early termination
        
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        
        // Jika tidak ada swap, array sudah terurut
        if (!swapped) break;
    }
}

// Time Complexity: O(n²) worst case, O(n) best case (optimized)
```

### **4.2.4 Selection Sort**

```cpp
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        // Cari minimum element di unsorted portion
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        
        // Swap dengan elemen pertama unsorted portion
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
        }
    }
}

// Time Complexity: O(n²), tapi fewer swaps than bubble sort
```

---

## 🔤 **SUBBAB 4.3: STRING FUNDAMENTALS**

### **4.3.1 C-Style Strings vs C++ Strings**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // C-STYLE STRINGS (char arrays)
    char cstr1[100] = "Hello World";
    char cstr2[] = "OSN 2026";  // Size automatically calculated
    
    cout << "C-string length: " << strlen(cstr1) << endl;
    
    // C++ STRINGS (string class)
    string str1 = "Hello World";
    string str2("OSN 2026");
    string str3;  // Empty string
    
    cout << "C++ string length: " << str1.length() << endl;
    cout << "C++ string size: " << str1.size() << endl;  // Same as length()
    
    // INPUT STRINGS
    string name;
    cout << "Enter your name: ";
    cin >> name;          // Stops at first whitespace
    
    string full_line;
    cout << "Enter full sentence: ";
    cin.ignore();         // Clear input buffer
    getline(cin, full_line);  // Read entire line including spaces
    
    cout << "Name: " << name << endl;
    cout << "Sentence: " << full_line << endl;
    
    return 0;
}
```

### **4.3.2 String Operations**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string str1 = "Hello";
    string str2 = "World";
    
    // 1. CONCATENATION
    string result = str1 + " " + str2;  // "Hello World"
    cout << "Concatenated: " << result << endl;
    
    // 2. COMPARISON
    if (str1 == str2) {
        cout << "Strings are equal" << endl;
    } else if (str1 < str2) {  // Lexicographical comparison
        cout << str1 << " comes before " << str2 << endl;
    } else {
        cout << str1 << " comes after " << str2 << endl;
    }
    
    // 3. SUBSTRING
    string text = "Programming";
    cout << "Substring (2,5): " << text.substr(2, 5) << endl;  // "ogram"
    cout << "From index 4: " << text.substr(4) << endl;       // "ramming"
    
    // 4. CHARACTER ACCESS
    for (int i = 0; i < text.length(); i++) {
        cout << "text[" << i << "] = " << text[i] << endl;
    }
    
    // 5. FIND OPERATIONS
    string sentence = "The quick brown fox jumps over the lazy dog";
    size_t pos = sentence.find("fox");
    if (pos != string::npos) {
        cout << "Found 'fox' at position: " << pos << endl;
    }
    
    return 0;
}
```

### **4.3.3 String Algorithms**

```cpp
// PALINDROME CHECK
bool isPalindrome(const string& str) {
    int n = str.length();
    for (int i = 0; i < n/2; i++) {
        if (str[i] != str[n-1-i]) {
            return false;
        }
    }
    return true;
}

// CHARACTER FREQUENCY COUNT
map<char, int> countCharacters(const string& str) {
    map<char, int> freq;
    for (char c : str) {
        freq[c]++;
    }
    return freq;
}

// REVERSE STRING
string reverseString(string str) {
    int n = str.length();
    for (int i = 0; i < n/2; i++) {
        swap(str[i], str[n-1-i]);
    }
    return str;
}

// ANAGRAM CHECK
bool areAnagrams(string str1, string str2) {
    if (str1.length() != str2.length()) {
        return false;
    }
    
    sort(str1.begin(), str1.end());
    sort(str2.begin(), str2.end());
    
    return str1 == str2;
}
```

---

## 📋 **SUBBAB 4.4: ARRAY 2 DIMENSI (MATRIKS)**

### **4.4.1 Matrix Declaration dan Initialization**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // DEKLARASI MATRIX
    int matrix1[3][4];                    // 3 rows, 4 columns
    int matrix2[3][3] = {                 // Square matrix dengan initialization
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    
    // DYNAMIC SIZE MATRIX INPUT
    int rows, cols;
    cout << "Enter matrix dimensions (rows cols): ";
    cin >> rows >> cols;
    
    int matrix[rows][cols];
    
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << "matrix[" << i << "][" << j << "]: ";
            cin >> matrix[i][j];
        }
    }
    
    // DISPLAY MATRIX
    cout << "\nMatrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(4) << matrix[i][j];  // Formatted output
        }
        cout << endl;
    }
    
    return 0;
}
```

### **4.4.2 Matrix Operations**

```cpp
// MATRIX ADDITION
void addMatrices(int a[][100], int b[][100], int result[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// MATRIX TRANSPOSE
void transposeMatrix(int matrix[][100], int transposed[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

// MATRIX MULTIPLICATION
void multiplyMatrices(int a[][100], int b[][100], int result[][100], 
                     int r1, int c1, int c2) {
    // Initialize result matrix
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
        }
    }
    
    // Multiplication algorithm
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            for (int k = 0; k < c1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}
```

### **4.4.3 Matrix Algorithms**

```cpp
// DIAGONAL SUMS (Square Matrix)
pair<int, int> calculateDiagonalSums(int matrix[][100], int n) {
    int primary_sum = 0, secondary_sum = 0;
    
    for (int i = 0; i < n; i++) {
        primary_sum += matrix[i][i];              // Main diagonal
        secondary_sum += matrix[i][n-1-i];        // Anti-diagonal
    }
    
    return {primary_sum, secondary_sum};
}

// SPIRAL MATRIX TRAVERSAL
void spiralTraversal(int matrix[][100], int rows, int cols) {
    int top = 0, bottom = rows - 1;
    int left = 0, right = cols - 1;
    
    while (top <= bottom && left <= right) {
        // Traverse right
        for (int i = left; i <= right; i++) {
            cout << matrix[top][i] << " ";
        }
        top++;
        
        // Traverse down
        for (int i = top; i <= bottom; i++) {
            cout << matrix[i][right] << " ";
        }
        right--;
        
        // Traverse left (if still have rows)
        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                cout << matrix[bottom][i] << " ";
            }
            bottom--;
        }
        
        // Traverse up (if still have columns)
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                cout << matrix[i][left] << " ";
            }
            left++;
        }
    }
    cout << endl;
}
```

---

## 🔧 **SUBBAB 4.5: ADVANCED ARRAY TECHNIQUES**

### **4.5.1 Vector - Dynamic Arrays**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // VECTOR INITIALIZATION
    vector<int> v1;                    // Empty vector
    vector<int> v2(5);                 // 5 elements, all 0
    vector<int> v3(5, 10);             // 5 elements, all 10
    vector<int> v4 = {1, 2, 3, 4, 5}; // Direct initialization
    
    // DYNAMIC OPERATIONS
    v1.push_back(100);     // Add element to end
    v1.push_back(200);
    v1.push_back(300);
    
    cout << "Vector size: " << v1.size() << endl;
    cout << "Vector capacity: " << v1.capacity() << endl;
    
    // ITERATING
    cout << "Elements: ";
    for (int i = 0; i < v1.size(); i++) {
        cout << v1[i] << " ";
    }
    cout << endl;
    
    // RANGE-BASED FOR LOOP (C++11)
    cout << "Using range-based for: ";
    for (int x : v1) {
        cout << x << " ";
    }
    cout << endl;
    
    // USEFUL OPERATIONS
    v1.pop_back();                    // Remove last element
    v1.insert(v1.begin() + 1, 150);  // Insert 150 at index 1
    v1.erase(v1.begin() + 2);        // Remove element at index 2
    
    // SORTING AND SEARCHING
    sort(v1.begin(), v1.end());
    auto it = find(v1.begin(), v1.end(), 150);
    if (it != v1.end()) {
        cout << "Found 150 at index: " << it - v1.begin() << endl;
    }
    
    return 0;
}
```

### **4.5.2 Frequency Analysis**

```cpp
// CHARACTER FREQUENCY IN STRING
void analyzeCharacterFrequency(const string& text) {
    map<char, int> frequency;
    
    for (char c : text) {
        if (isalpha(c)) {  // Only count alphabetic characters
            frequency[tolower(c)]++;
        }
    }
    
    cout << "Character Frequency Analysis:\n";
    for (auto& pair : frequency) {
        cout << "'" << pair.first << "': " << pair.second << " times\n";
    }
    
    // Find most frequent character
    char most_frequent = ' ';
    int max_count = 0;
    for (auto& pair : frequency) {
        if (pair.second > max_count) {
            max_count = pair.second;
            most_frequent = pair.first;
        }
    }
    
    cout << "Most frequent character: '" << most_frequent 
         << "' (" << max_count << " times)\n";
}

// ARRAY MODE (most frequent element)
int findMode(int arr[], int n) {
    map<int, int> frequency;
    
    for (int i = 0; i < n; i++) {
        frequency[arr[i]]++;
    }
    
    int mode = arr[0];
    int max_freq = 0;
    
    for (auto& pair : frequency) {
        if (pair.second > max_freq) {
            max_freq = pair.second;
            mode = pair.first;
        }
    }
    
    return mode;
}
```

### **4.5.3 Two Pointer Technique**

```cpp
// TWO SUM PROBLEM (sorted array)
pair<int, int> twoSum(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    
    while (left < right) {
        int current_sum = arr[left] + arr[right];
        
        if (current_sum == target) {
            return {left, right};
        } else if (current_sum < target) {
            left++;
        } else {
            right--;
        }
    }
    
    return {-1, -1};  // Not found
}

// REMOVE DUPLICATES FROM SORTED ARRAY
int removeDuplicates(int arr[], int n) {
    if (n <= 1) return n;
    
    int unique_idx = 0;  // Index for unique elements
    
    for (int i = 1; i < n; i++) {
        if (arr[i] != arr[unique_idx]) {
            unique_idx++;
            arr[unique_idx] = arr[i];
        }
    }
    
    return unique_idx + 1;  // New length
}

// LONGEST PALINDROMIC SUBSTRING
string longestPalindrome(const string& s) {
    int n = s.length();
    int start = 0, max_len = 1;
    
    // Check all possible centers
    for (int center = 0; center < n; center++) {
        // Odd length palindromes
        int left = center, right = center;
        while (left >= 0 && right < n && s[left] == s[right]) {
            if (right - left + 1 > max_len) {
                start = left;
                max_len = right - left + 1;
            }
            left--;
            right++;
        }
        
        // Even length palindromes
        left = center;
        right = center + 1;
        while (left >= 0 && right < n && s[left] == s[right]) {
            if (right - left + 1 > max_len) {
                start = left;
                max_len = right - left + 1;
            }
            left--;
            right++;
        }
    }
    
    return s.substr(start, max_len);
}
```

---

## ⚡ **SUBBAB 4.6: PERFORMANCE OPTIMIZATION**

### **4.6.1 Time Complexity Analysis**

```cpp
// O(n) - Linear Search
int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {        // n operations
        if (arr[i] == target) return i;
    }
    return -1;
}

// O(log n) - Binary Search (sorted array required)
int binarySearch(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {              // log n operations
        int mid = (left + right) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// O(n²) - Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {      // n iterations
        for (int j = 0; j < n-i-1; j++) { // n iterations each
            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
            }
        }
    }
}

// O(n log n) - STL sort (typically introsort)
void efficientSort(vector<int>& arr) {
    sort(arr.begin(), arr.end());        // Much faster for large arrays!
}
```

### **4.6.2 Memory Optimization**

```cpp
// SPACE-EFFICIENT ALGORITHMS
class ArrayOptimizer {
public:
    // In-place array reverse (O(1) space)
    static void reverseInPlace(int arr[], int n) {
        for (int i = 0; i < n/2; i++) {
            swap(arr[i], arr[n-1-i]);
        }
    }
    
    // In-place duplicate removal (O(1) space)
    static int removeDuplicatesInPlace(int arr[], int n) {
        if (n <= 1) return n;
        
        int write_idx = 1;
        for (int read_idx = 1; read_idx < n; read_idx++) {
            if (arr[read_idx] != arr[read_idx - 1]) {
                arr[write_idx++] = arr[read_idx];
            }
        }
        return write_idx;
    }
    
    // Counting sort for limited range (O(k) space where k = range)
    static void countingSort(int arr[], int n, int max_val) {
        vector<int> count(max_val + 1, 0);
        
        // Count frequencies
        for (int i = 0; i < n; i++) {
            count[arr[i]]++;
        }
        
        // Reconstruct sorted array
        int idx = 0;
        for (int val = 0; val <= max_val; val++) {
            while (count[val]-- > 0) {
                arr[idx++] = val;
            }
        }
    }
};
```

### **4.6.3 Cache-Friendly Programming**

```cpp
// ROW-MAJOR vs COLUMN-MAJOR ACCESS
void matrixProcessingOptimized() {
    const int SIZE = 1000;
    int matrix[SIZE][SIZE];
    
    // ✅ CACHE-FRIENDLY: Row-major access
    auto start = chrono::high_resolution_clock::now();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = i * j;  // Sequential memory access
        }
    }
    auto end = chrono::high_resolution_clock::now();
    auto row_major_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // ❌ CACHE-UNFRIENDLY: Column-major access
    start = chrono::high_resolution_clock::now();
    for (int j = 0; j < SIZE; j++) {
        for (int i = 0; i < SIZE; i++) {
            matrix[i][j] = i * j;  // Non-sequential memory access
        }
    }
    end = chrono::high_resolution_clock::now();
    auto col_major_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Row-major time: " << row_major_time.count() << " μs\n";
    cout << "Col-major time: " << col_major_time.count() << " μs\n";
    cout << "Performance ratio: " << (double)col_major_time.count() / row_major_time.count() << "x\n";
}
```

---

## 🎯 **OSN PROBLEM PATTERNS**

### **Pattern 1: Array Manipulation**
- **Contoh**: Rotate array, find peak element, missing number
- **Teknik**: Two pointers, sliding window, in-place operations

### **Pattern 2: String Processing**  
- **Contoh**: Anagram detection, palindrome variants, pattern matching
- **Teknik**: Character frequency, two pointers, KMP algorithm

### **Pattern 3: Matrix Operations**
- **Contoh**: Spiral traversal, diagonal processing, path finding
- **Teknik**: Direction arrays, boundary management, state tracking

### **Pattern 4: Search dan Sort**
- **Contoh**: Binary search variants, custom sorting criteria
- **Teknik**: Modified binary search, comparator functions, stable sorting

---

## 📝 **LATIHAN SOAL**

### **Soal 1**: Array Statistics Calculator
### **Soal 2**: String Pattern Matcher  
### **Soal 3**: Matrix Diagonal Processor
### **Soal 4**: Efficient Array Sorter
### **Soal 5**: Character Frequency Analyzer
### **Soal 6**: 2D Array Path Finder
### **Soal 7**: String Palindrome Generator
### **Soal 8**: Advanced Array Merger

---

## 🏆 **NEXT: BAB 5 - ALGORITMA LANJUT**

Dengan menguasai array dan string, kamu siap untuk:
- **Algoritma Sorting Lanjut**: Merge sort, quick sort, heap sort
- **Graph Algorithms**: BFS, DFS dengan adjacency matrix
- **Dynamic Programming**: Memoization dengan arrays
- **Advanced Data Structures**: Stack, queue, tree dengan array implementation

**Keep coding, keep growing! 🚀**