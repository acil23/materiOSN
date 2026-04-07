#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cout << "Masukkan jumlah nilai: ";
    cin >> n;
    
    vector<int> values(n);
    cout << "Masukkan " << n << " nilai: ";
    for (int i = 0; i < n; i++) {
        cin >> values[i];
    }
    
    // Hitung statistik
    int sum = 0;
    int min_val = values[0], max_val = values[0];
    int min_idx = 0, max_idx = 0;
    
    for (int i = 0; i < n; i++) {
        sum += values[i];
        
        if (values[i] < min_val) {
            min_val = values[i];
            min_idx = i;
        }
        
        if (values[i] > max_val) {
            max_val = values[i];
            max_idx = i;
        }
    }
    
    double average = (double)sum / n;
    
    // Hitung median
    vector<int> sorted_values = values;
    sort(sorted_values.begin(), sorted_values.end());
    
    double median;
    if (n % 2 == 0) {
        median = (sorted_values[n/2 - 1] + sorted_values[n/2]) / 2.0;
    } else {
        median = sorted_values[n/2];
    }
    
    // Tampilkan hasil
    cout << "\n=== STATISTIK ARRAY ===" << endl;
    cout << "Array: ";
    for (int i = 0; i < n; i++) {
        cout << values[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;
    
    cout << "Jumlah: " << sum << endl;
    cout << "Rata-rata: " << fixed << setprecision(2) << average << endl;
    cout << "Median: " << fixed << setprecision(2) << median << endl;
    cout << "Minimum: " << min_val << " (index " << min_idx << ")" << endl;
    cout << "Maksimum: " << max_val << " (index " << max_idx << ")" << endl;
    
    // Hitung frekuensi
    map<int, int> frequency;
    for (int val : values) {
        frequency[val]++;
    }
    
    cout << "\nFrekuensi nilai:" << endl;
    for (auto& pair : frequency) {
        cout << "Nilai " << pair.first << ": " << pair.second << " kali" << endl;
    }
    
    // Cari modus
    int mode = values[0];
    int max_freq = 0;
    for (auto& pair : frequency) {
        if (pair.second > max_freq) {
            max_freq = pair.second;
            mode = pair.first;
        }
    }
    
    cout << "Modus: " << mode << " (muncul " << max_freq << " kali)" << endl;
    
    return 0;
}