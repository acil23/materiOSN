#include <bits/stdc++.h>
using namespace std;

// Struktur untuk menyimpan informasi array
struct ArrayInfo {
    vector<int> data;
    string name;
    
    ArrayInfo(const vector<int>& arr, const string& n) : data(arr), name(n) {}
};

// Merge dua sorted array menjadi satu sorted array
vector<int> mergeTwoSortedArrays(const vector<int>& arr1, const vector<int>& arr2) {
    vector<int> result;
    int i = 0, j = 0;
    
    while (i < arr1.size() && j < arr2.size()) {
        if (arr1[i] <= arr2[j]) {
            result.push_back(arr1[i++]);
        } else {
            result.push_back(arr2[j++]);
        }
    }
    
    // Tambahkan sisa elemen
    while (i < arr1.size()) result.push_back(arr1[i++]);
    while (j < arr2.size()) result.push_back(arr2[j++]);
    
    return result;
}

// Merge multiple sorted arrays menggunakan priority queue
vector<int> mergeMultipleSortedArrays(const vector<vector<int>>& arrays) {
    // Priority queue: {value, array_index, element_index}
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    
    // Initialize priority queue dengan elemen pertama dari setiap array
    for (int i = 0; i < arrays.size(); i++) {
        if (!arrays[i].empty()) {
            pq.push({arrays[i][0], {i, 0}});
        }
    }
    
    vector<int> result;
    
    while (!pq.empty()) {
        auto current = pq.top();
        pq.pop();
        
        int value = current.first;
        int array_idx = current.second.first;
        int element_idx = current.second.second;
        
        result.push_back(value);
        
        // Tambahkan elemen berikutnya dari array yang sama
        if (element_idx + 1 < arrays[array_idx].size()) {
            pq.push({arrays[array_idx][element_idx + 1], {array_idx, element_idx + 1}});
        }
    }
    
    return result;
}

// Union dua array (tanpa duplikasi)
vector<int> arrayUnion(const vector<int>& arr1, const vector<int>& arr2) {
    set<int> union_set;
    
    for (int x : arr1) union_set.insert(x);
    for (int x : arr2) union_set.insert(x);
    
    return vector<int>(union_set.begin(), union_set.end());
}

// Intersection dua array
vector<int> arrayIntersection(const vector<int>& arr1, const vector<int>& arr2) {
    set<int> set1(arr1.begin(), arr1.end());
    set<int> intersection;
    
    for (int x : arr2) {
        if (set1.count(x)) {
            intersection.insert(x);
        }
    }
    
    return vector<int>(intersection.begin(), intersection.end());
}

// Difference (arr1 - arr2)
vector<int> arrayDifference(const vector<int>& arr1, const vector<int>& arr2) {
    set<int> set2(arr2.begin(), arr2.end());
    set<int> difference;
    
    for (int x : arr1) {
        if (!set2.count(x)) {
            difference.insert(x);
        }
    }
    
    return vector<int>(difference.begin(), difference.end());
}

// Merge dengan custom comparator
vector<int> mergeWithComparator(vector<int> arr1, vector<int> arr2, bool ascending = true) {
    if (ascending) {
        sort(arr1.begin(), arr1.end());
        sort(arr2.begin(), arr2.end());
    } else {
        sort(arr1.begin(), arr1.end(), greater<int>());
        sort(arr2.begin(), arr2.end(), greater<int>());
    }
    
    vector<int> result;
    int i = 0, j = 0;
    
    while (i < arr1.size() && j < arr2.size()) {
        if (ascending ? arr1[i] <= arr2[j] : arr1[i] >= arr2[j]) {
            result.push_back(arr1[i++]);
        } else {
            result.push_back(arr2[j++]);
        }
    }
    
    while (i < arr1.size()) result.push_back(arr1[i++]);
    while (j < arr2.size()) result.push_back(arr2[j++]);
    
    return result;
}

// Merge dengan alternating pattern
vector<int> alternatingMerge(const vector<int>& arr1, const vector<int>& arr2) {
    vector<int> result;
    int i = 0, j = 0;
    bool take_from_first = true;
    
    while (i < arr1.size() && j < arr2.size()) {
        if (take_from_first) {
            result.push_back(arr1[i++]);
        } else {
            result.push_back(arr2[j++]);
        }
        take_from_first = !take_from_first;
    }
    
    // Tambahkan sisa elemen
    while (i < arr1.size()) result.push_back(arr1[i++]);
    while (j < arr2.size()) result.push_back(arr2[j++]);
    
    return result;
}

// Merge dan remove duplicates
vector<int> mergeRemoveDuplicates(const vector<int>& arr1, const vector<int>& arr2) {
    set<int> unique_elements;
    
    for (int x : arr1) unique_elements.insert(x);
    for (int x : arr2) unique_elements.insert(x);
    
    return vector<int>(unique_elements.begin(), unique_elements.end());
}

// Weighted merge (berdasarkan nilai tertinggi)
vector<int> weightedMerge(const vector<int>& arr1, const vector<int>& arr2, double weight1 = 0.5) {
    vector<pair<int, double>> weighted_elements;
    
    // Tambahkan elemen dari arr1 dengan weight1
    for (int x : arr1) {
        weighted_elements.push_back({x, x * weight1});
    }
    
    // Tambahkan elemen dari arr2 dengan weight2 
    double weight2 = 1.0 - weight1;
    for (int x : arr2) {
        weighted_elements.push_back({x, x * weight2});
    }
    
    // Sort berdasarkan weighted value
    sort(weighted_elements.begin(), weighted_elements.end(), 
         [](const pair<int, double>& a, const pair<int, double>& b) {
             return a.second > b.second;
         });
    
    vector<int> result;
    for (auto& p : weighted_elements) {
        result.push_back(p.first);
    }
    
    return result;
}

// Fungsi untuk menampilkan array
void displayArray(const vector<int>& arr, const string& title) {
    cout << title << ": [";
    for (int i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i < arr.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
    cout << "Size: " << arr.size() << " elements" << endl;
}

// Statistik array
void displayArrayStats(const vector<int>& arr, const string& name) {
    if (arr.empty()) {
        cout << name << " is empty!" << endl;
        return;
    }
    
    int sum = accumulate(arr.begin(), arr.end(), 0);
    double average = (double)sum / arr.size();
    int min_val = *min_element(arr.begin(), arr.end());
    int max_val = *max_element(arr.begin(), arr.end());
    
    cout << "\n=== " << name << " STATISTICS ===" << endl;
    cout << "Size: " << arr.size() << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << fixed << setprecision(2) << average << endl;
    cout << "Min: " << min_val << endl;
    cout << "Max: " << max_val << endl;
    cout << "Range: " << max_val - min_val << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "=== ADVANCED ARRAY MERGER ===" << endl;
    
    vector<ArrayInfo> arrays;
    
    // Input arrays
    int num_arrays;
    cout << "Berapa array yang ingin di-merge? ";
    cin >> num_arrays;
    
    for (int i = 0; i < num_arrays; i++) {
        int size;
        cout << "\nArray " << i + 1 << ":" << endl;
        cout << "Masukkan ukuran array: ";
        cin >> size;
        
        vector<int> arr(size);
        cout << "Masukkan " << size << " elemen: ";
        for (int j = 0; j < size; j++) {
            cin >> arr[j];
        }
        
        arrays.emplace_back(arr, "Array " + to_string(i + 1));
        displayArray(arr, "Array " + to_string(i + 1));
    }
    
    int choice;
    while (true) {
        cout << "\n=== MENU MERGE OPERATIONS ===" << endl;
        cout << "1. Merge 2 sorted arrays" << endl;
        cout << "2. Merge multiple sorted arrays" << endl;
        cout << "3. Array Union (no duplicates)" << endl;
        cout << "4. Array Intersection" << endl;
        cout << "5. Array Difference" << endl;
        cout << "6. Custom sorted merge" << endl;
        cout << "7. Alternating merge" << endl;
        cout << "8. Merge + remove duplicates" << endl;
        cout << "9. Weighted merge" << endl;
        cout << "10. Array statistics comparison" << endl;
        cout << "11. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                // Sort arrays first
                vector<int> sorted1 = arrays[idx1-1].data;
                vector<int> sorted2 = arrays[idx2-1].data;
                sort(sorted1.begin(), sorted1.end());
                sort(sorted2.begin(), sorted2.end());
                
                vector<int> merged = mergeTwoSortedArrays(sorted1, sorted2);
                displayArray(merged, "Merged Sorted Array");
                break;
            }
            
            case 2: {
                cout << "\n=== MERGE ALL ARRAYS (SORTED) ===" << endl;
                
                // Convert ArrayInfo to vector of vectors and sort each
                vector<vector<int>> sorted_arrays;
                for (auto& arr_info : arrays) {
                    vector<int> sorted_arr = arr_info.data;
                    sort(sorted_arr.begin(), sorted_arr.end());
                    sorted_arrays.push_back(sorted_arr);
                }
                
                vector<int> result = mergeMultipleSortedArrays(sorted_arrays);
                displayArray(result, "Merged Multiple Arrays");
                break;
            }
            
            case 3: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                vector<int> union_result = arrayUnion(arrays[idx1-1].data, arrays[idx2-1].data);
                displayArray(union_result, "Union (A ∪ B)");
                break;
            }
            
            case 4: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                vector<int> intersection_result = arrayIntersection(arrays[idx1-1].data, arrays[idx2-1].data);
                displayArray(intersection_result, "Intersection (A ∩ B)");
                break;
            }
            
            case 5: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                vector<int> diff_result = arrayDifference(arrays[idx1-1].data, arrays[idx2-1].data);
                displayArray(diff_result, "Difference (A - B)");
                
                vector<int> diff_result2 = arrayDifference(arrays[idx2-1].data, arrays[idx1-1].data);
                displayArray(diff_result2, "Difference (B - A)");
                break;
            }
            
            case 6: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                char order;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                cout << "Urutan (a)scending atau (d)escending? ";
                cin >> order;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                bool ascending = (order == 'a' || order == 'A');
                vector<int> custom_merge = mergeWithComparator(arrays[idx1-1].data, arrays[idx2-1].data, ascending);
                displayArray(custom_merge, ascending ? "Custom Merge (Ascending)" : "Custom Merge (Descending)");
                break;
            }
            
            case 7: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                vector<int> alt_merge = alternatingMerge(arrays[idx1-1].data, arrays[idx2-1].data);
                displayArray(alt_merge, "Alternating Merge");
                break;
            }
            
            case 8: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size()) {
                    cout << "Index tidak valid!" << endl;
                    break;
                }
                
                vector<int> no_dup_merge = mergeRemoveDuplicates(arrays[idx1-1].data, arrays[idx2-1].data);
                displayArray(no_dup_merge, "Merge (No Duplicates)");
                break;
            }
            
            case 9: {
                if (arrays.size() < 2) {
                    cout << "Perlu minimal 2 array!" << endl;
                    break;
                }
                
                int idx1, idx2;
                double weight;
                cout << "Pilih array pertama (1-" << arrays.size() << "): ";
                cin >> idx1;
                cout << "Pilih array kedua (1-" << arrays.size() << "): ";
                cin >> idx2;
                cout << "Weight untuk array pertama (0.0-1.0): ";
                cin >> weight;
                
                if (idx1 < 1 || idx1 > arrays.size() || idx2 < 1 || idx2 > arrays.size() || 
                    weight < 0.0 || weight > 1.0) {
                    cout << "Input tidak valid!" << endl;
                    break;
                }
                
                vector<int> weighted_result = weightedMerge(arrays[idx1-1].data, arrays[idx2-1].data, weight);
                displayArray(weighted_result, "Weighted Merge (weight1=" + to_string(weight) + ")");
                break;
            }
            
            case 10: {
                cout << "\n=== ARRAY STATISTICS COMPARISON ===" << endl;
                for (int i = 0; i < arrays.size(); i++) {
                    displayArrayStats(arrays[i].data, arrays[i].name);
                }
                break;
            }
            
            case 11:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}