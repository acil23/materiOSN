#include <bits/stdc++.h>
using namespace std;

// Fungsi untuk menampilkan array
void displayArray(const vector<int>& arr, const string& title) {
    cout << title << ": ";
    for (int i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i < arr.size() - 1) cout << ", ";
    }
    cout << endl;
}

// Bubble Sort dengan visualisasi
void bubbleSort(vector<int>& arr, bool show_steps = false) {
    int n = arr.size();
    int comparisons = 0, swaps = 0;
    
    cout << "\n=== BUBBLE SORT ===" << endl;
    if (show_steps) displayArray(arr, "Initial");
    
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
                swaps++;
                
                if (show_steps) {
                    cout << "Swap " << arr[j + 1] << " and " << arr[j] << " -> ";
                    displayArray(arr, "");
                }
            }
        }
        
        if (!swapped) {
            cout << "Array sudah terurut pada iterasi " << i + 1 << endl;
            break;
        }
        
        if (show_steps) {
            cout << "After pass " << i + 1 << ": ";
            displayArray(arr, "");
        }
    }
    
    cout << "Comparisons: " << comparisons << ", Swaps: " << swaps << endl;
}

// Selection Sort dengan visualisasi
void selectionSort(vector<int>& arr, bool show_steps = false) {
    int n = arr.size();
    int comparisons = 0, swaps = 0;
    
    cout << "\n=== SELECTION SORT ===" << endl;
    if (show_steps) displayArray(arr, "Initial");
    
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        
        if (min_idx != i) {
            if (show_steps) {
                cout << "Select minimum " << arr[min_idx] << " from position " << min_idx << " to position " << i << endl;
            }
            swap(arr[i], arr[min_idx]);
            swaps++;
            
            if (show_steps) displayArray(arr, "After swap");
        }
    }
    
    cout << "Comparisons: " << comparisons << ", Swaps: " << swaps << endl;
}

// Insertion Sort dengan visualisasi
void insertionSort(vector<int>& arr, bool show_steps = false) {
    int n = arr.size();
    int comparisons = 0, shifts = 0;
    
    cout << "\n=== INSERTION SORT ===" << endl;
    if (show_steps) displayArray(arr, "Initial");
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        if (show_steps) {
            cout << "Inserting " << key << " into sorted portion" << endl;
        }
        
        while (j >= 0 && arr[j] > key) {
            comparisons++;
            arr[j + 1] = arr[j];
            j--;
            shifts++;
        }
        if (j >= 0) comparisons++; // Last comparison
        
        arr[j + 1] = key;
        
        if (show_steps) {
            cout << "After inserting " << key << ": ";
            displayArray(arr, "");
        }
    }
    
    cout << "Comparisons: " << comparisons << ", Shifts: " << shifts << endl;
}

// Quick Sort (menggunakan STL untuk efisiensi)
void quickSort(vector<int>& arr) {
    cout << "\n=== QUICK SORT (STL) ===" << endl;
    auto start = chrono::high_resolution_clock::now();
    
    sort(arr.begin(), arr.end());
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "STL sort completed in " << duration.count() << " microseconds" << endl;
}

// Merge Sort implementation
void merge(vector<int>& arr, int left, int mid, int right, int& comparisons) {
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;
    
    while (i <= mid && j <= right) {
        comparisons++;
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    
    for (i = left, k = 0; i <= right; i++, k++) {
        arr[i] = temp[k];
    }
}

void mergeSort(vector<int>& arr, int left, int right, int& comparisons) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, comparisons);
        mergeSort(arr, mid + 1, right, comparisons);
        merge(arr, left, mid, right, comparisons);
    }
}

void mergeSortWrapper(vector<int>& arr) {
    cout << "\n=== MERGE SORT ===" << endl;
    int comparisons = 0;
    mergeSort(arr, 0, arr.size() - 1, comparisons);
    cout << "Comparisons: " << comparisons << endl;
}

// Performance comparison
void performanceTest(vector<int> original_data) {
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    cout << "Testing dengan " << original_data.size() << " elemen..." << endl;
    
    // Test Bubble Sort
    vector<int> data = original_data;
    auto start = chrono::high_resolution_clock::now();
    bubbleSort(data, false);
    auto end = chrono::high_resolution_clock::now();
    auto bubble_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Test Selection Sort
    data = original_data;
    start = chrono::high_resolution_clock::now();
    selectionSort(data, false);
    end = chrono::high_resolution_clock::now();
    auto selection_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Test Insertion Sort
    data = original_data;
    start = chrono::high_resolution_clock::now();
    insertionSort(data, false);
    end = chrono::high_resolution_clock::now();
    auto insertion_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Test Merge Sort
    data = original_data;
    start = chrono::high_resolution_clock::now();
    mergeSortWrapper(data);
    end = chrono::high_resolution_clock::now();
    auto merge_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Test STL Sort
    data = original_data;
    start = chrono::high_resolution_clock::now();
    sort(data.begin(), data.end());
    end = chrono::high_resolution_clock::now();
    auto stl_time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "\nWaktu eksekusi:" << endl;
    cout << "Bubble Sort:    " << bubble_time.count() << " μs" << endl;
    cout << "Selection Sort: " << selection_time.count() << " μs" << endl;
    cout << "Insertion Sort: " << insertion_time.count() << " μs" << endl;
    cout << "Merge Sort:     " << merge_time.count() << " μs" << endl;
    cout << "STL Sort:       " << stl_time.count() << " μs" << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "=== EFFICIENT ARRAY SORTER ===" << endl;
    
    int choice;
    cout << "Pilih input method:" << endl;
    cout << "1. Manual input" << endl;
    cout << "2. Random data untuk testing" << endl;
    cout << "Pilihan: ";
    cin >> choice;
    
    vector<int> data;
    
    if (choice == 1) {
        int n;
        cout << "Masukkan jumlah elemen: ";
        cin >> n;
        
        data.resize(n);
        cout << "Masukkan " << n << " elemen: ";
        for (int i = 0; i < n; i++) {
            cin >> data[i];
        }
    } else {
        int n;
        cout << "Masukkan jumlah elemen random: ";
        cin >> n;
        
        data.resize(n);
        srand(time(nullptr));
        for (int i = 0; i < n; i++) {
            data[i] = rand() % 1000; // Random numbers 0-999
        }
        
        if (n <= 20) {
            displayArray(data, "Random data generated");
        } else {
            cout << "Generated " << n << " random elements (0-999)" << endl;
        }
    }
    
    vector<int> original_data = data;
    
    while (true) {
        cout << "\n=== MENU SORTING ===" << endl;
        cout << "1. Bubble Sort (dengan visualisasi)" << endl;
        cout << "2. Selection Sort (dengan visualisasi)" << endl;
        cout << "3. Insertion Sort (dengan visualisasi)" << endl;
        cout << "4. Merge Sort" << endl;
        cout << "5. Quick Sort (STL)" << endl;
        cout << "6. Performance Comparison" << endl;
        cout << "7. Reset data" << endl;
        cout << "8. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                data = original_data;
                bool show_steps = false;
                if (data.size() <= 15) {
                    char vis;
                    cout << "Tampilkan langkah-langkah? (y/n): ";
                    cin >> vis;
                    show_steps = (vis == 'y' || vis == 'Y');
                }
                bubbleSort(data, show_steps);
                if (data.size() <= 50) displayArray(data, "Sorted");
                break;
            }
            
            case 2: {
                data = original_data;
                bool show_steps = false;
                if (data.size() <= 15) {
                    char vis;
                    cout << "Tampilkan langkah-langkah? (y/n): ";
                    cin >> vis;
                    show_steps = (vis == 'y' || vis == 'Y');
                }
                selectionSort(data, show_steps);
                if (data.size() <= 50) displayArray(data, "Sorted");
                break;
            }
            
            case 3: {
                data = original_data;
                bool show_steps = false;
                if (data.size() <= 15) {
                    char vis;
                    cout << "Tampilkan langkah-langkah? (y/n): ";
                    cin >> vis;
                    show_steps = (vis == 'y' || vis == 'Y');
                }
                insertionSort(data, show_steps);
                if (data.size() <= 50) displayArray(data, "Sorted");
                break;
            }
            
            case 4: {
                data = original_data;
                mergeSortWrapper(data);
                if (data.size() <= 50) displayArray(data, "Sorted");
                break;
            }
            
            case 5: {
                data = original_data;
                quickSort(data);
                if (data.size() <= 50) displayArray(data, "Sorted");
                break;
            }
            
            case 6: {
                performanceTest(original_data);
                break;
            }
            
            case 7: {
                cout << "Data direset ke kondisi awal." << endl;
                data = original_data;
                if (data.size() <= 50) displayArray(data, "Original data");
                break;
            }
            
            case 8:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}