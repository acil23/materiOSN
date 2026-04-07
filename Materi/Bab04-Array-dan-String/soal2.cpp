#include <bits/stdc++.h>
using namespace std;

// Fungsi untuk mencari pattern dalam teks menggunakan naive algorithm
vector<int> naiveSearch(const string& text, const string& pattern) {
    vector<int> matches;
    int n = text.length();
    int m = pattern.length();
    
    for (int i = 0; i <= n - m; i++) {
        bool found = true;
        for (int j = 0; j < m; j++) {
            if (text[i + j] != pattern[j]) {
                found = false;
                break;
            }
        }
        if (found) {
            matches.push_back(i);
        }
    }
    
    return matches;
}

// Fungsi untuk mencari pattern case-insensitive
vector<int> caseInsensitiveSearch(string text, string pattern) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    transform(pattern.begin(), pattern.end(), pattern.begin(), ::tolower);
    return naiveSearch(text, pattern);
}

// Fungsi untuk mengganti semua kemunculan pattern
string replaceAll(string text, const string& pattern, const string& replacement) {
    size_t pos = 0;
    while ((pos = text.find(pattern, pos)) != string::npos) {
        text.replace(pos, pattern.length(), replacement);
        pos += replacement.length();
    }
    return text;
}

// Fungsi untuk menghitung kata dalam teks
int countWords(const string& text) {
    istringstream iss(text);
    string word;
    int count = 0;
    while (iss >> word) {
        count++;
    }
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string text, pattern;
    int choice;
    
    cout << "=== STRING PATTERN MATCHER ===" << endl;
    cout << "Masukkan teks: ";
    getline(cin, text);
    
    while (true) {
        cout << "\nMenu:" << endl;
        cout << "1. Cari pattern (case-sensitive)" << endl;
        cout << "2. Cari pattern (case-insensitive)" << endl;
        cout << "3. Ganti pattern" << endl;
        cout << "4. Hitung kata" << endl;
        cout << "5. Analisis karakter" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        cin.ignore(); // Clear buffer
        
        switch (choice) {
            case 1: {
                cout << "Masukkan pattern: ";
                getline(cin, pattern);
                
                vector<int> matches = naiveSearch(text, pattern);
                if (matches.empty()) {
                    cout << "Pattern tidak ditemukan." << endl;
                } else {
                    cout << "Pattern '" << pattern << "' ditemukan pada posisi: ";
                    for (int i = 0; i < matches.size(); i++) {
                        cout << matches[i];
                        if (i < matches.size() - 1) cout << ", ";
                    }
                    cout << endl;
                    cout << "Total kemunculan: " << matches.size() << endl;
                }
                break;
            }
            
            case 2: {
                cout << "Masukkan pattern: ";
                getline(cin, pattern);
                
                vector<int> matches = caseInsensitiveSearch(text, pattern);
                if (matches.empty()) {
                    cout << "Pattern tidak ditemukan." << endl;
                } else {
                    cout << "Pattern '" << pattern << "' ditemukan pada posisi: ";
                    for (int i = 0; i < matches.size(); i++) {
                        cout << matches[i];
                        if (i < matches.size() - 1) cout << ", ";
                    }
                    cout << endl;
                    cout << "Total kemunculan: " << matches.size() << endl;
                }
                break;
            }
            
            case 3: {
                string replacement;
                cout << "Masukkan pattern yang akan diganti: ";
                getline(cin, pattern);
                cout << "Masukkan pengganti: ";
                getline(cin, replacement);
                
                string new_text = replaceAll(text, pattern, replacement);
                cout << "Teks setelah penggantian:" << endl;
                cout << new_text << endl;
                
                char save_choice;
                cout << "Simpan perubahan? (y/n): ";
                cin >> save_choice;
                cin.ignore();
                if (save_choice == 'y' || save_choice == 'Y') {
                    text = new_text;
                    cout << "Perubahan disimpan." << endl;
                }
                break;
            }
            
            case 4: {
                int word_count = countWords(text);
                cout << "Jumlah kata: " << word_count << endl;
                cout << "Jumlah karakter: " << text.length() << endl;
                
                // Hitung karakter tanpa spasi
                int non_space_chars = 0;
                for (char c : text) {
                    if (c != ' ') non_space_chars++;
                }
                cout << "Karakter tanpa spasi: " << non_space_chars << endl;
                break;
            }
            
            case 5: {
                map<char, int> char_freq;
                for (char c : text) {
                    if (isalpha(c)) {
                        char_freq[tolower(c)]++;
                    }
                }
                
                cout << "\nAnalisis karakter (huruf saja):" << endl;
                for (auto& pair : char_freq) {
                    cout << "'" << pair.first << "': " << pair.second << " kali" << endl;
                }
                
                // Cari karakter paling sering muncul
                char most_frequent = ' ';
                int max_count = 0;
                for (auto& pair : char_freq) {
                    if (pair.second > max_count) {
                        max_count = pair.second;
                        most_frequent = pair.first;
                    }
                }
                
                if (max_count > 0) {
                    cout << "Karakter tersering: '" << most_frequent << "' (" << max_count << " kali)" << endl;
                }
                break;
            }
            
            case 6:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}