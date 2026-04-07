#include <bits/stdc++.h>
using namespace std;

// Cek apakah string adalah palindrome
bool isPalindrome(const string& s) {
    int n = s.length();
    for (int i = 0; i < n/2; i++) {
        if (s[i] != s[n-1-i]) {
            return false;
        }
    }
    return true;
}

// Generate palindrome dengan menambahkan karakter di awal
string generatePalindromeByPrefix(const string& s) {
    string result = s;
    int n = s.length();
    
    // Coba tambahkan karakter dari belakang ke depan
    for (int i = n-1; i >= 0; i--) {
        string candidate = s.substr(i) + s;
        if (isPalindrome(candidate)) {
            return candidate;
        }
    }
    
    return s + string(s.rbegin(), s.rend()); // Worst case
}

// Generate palindrome dengan menambahkan karakter di akhir
string generatePalindromeBySuffix(const string& s) {
    string result = s;
    int n = s.length();
    
    // Coba tambahkan karakter dari depan ke belakang
    for (int i = 0; i < n; i++) {
        string candidate = s + string(s.rbegin() + i, s.rend());
        if (isPalindrome(candidate)) {
            return candidate;
        }
    }
    
    return s + string(s.rbegin(), s.rend()); // Worst case
}

// Cari substring palindrome terpanjang
string longestPalindromeSubstring(const string& s) {
    int n = s.length();
    int start = 0, max_len = 1;
    
    // Cek semua kemungkinan center
    for (int center = 0; center < n; center++) {
        // Palindrome panjang ganjil
        int left = center, right = center;
        while (left >= 0 && right < n && s[left] == s[right]) {
            if (right - left + 1 > max_len) {
                start = left;
                max_len = right - left + 1;
            }
            left--;
            right++;
        }
        
        // Palindrome panjang genap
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

// Generate semua permutasi palindrome dari karakter yang diberikan
vector<string> generatePalindromePermutations(const string& chars) {
    map<char, int> freq;
    for (char c : chars) {
        freq[c]++;
    }
    
    // Cek apakah bisa membentuk palindrome
    int odd_count = 0;
    char odd_char = '\0';
    
    for (auto& pair : freq) {
        if (pair.second % 2 == 1) {
            odd_count++;
            odd_char = pair.first;
        }
    }
    
    if (odd_count > 1) {
        return {}; // Tidak bisa membentuk palindrome
    }
    
    // Buat setengah pertama palindrome
    string half = "";
    for (auto& pair : freq) {
        for (int i = 0; i < pair.second / 2; i++) {
            half += pair.first;
        }
    }
    
    // Generate semua permutasi dari setengah pertama
    vector<string> palindromes;
    sort(half.begin(), half.end());
    
    do {
        string palindrome = half;
        if (odd_char != '\0') {
            palindrome += odd_char;
        }
        // Tambahkan reverse dari setengah pertama
        reverse(half.begin(), half.end());
        palindrome += half;
        reverse(half.begin(), half.end()); // Restore untuk iterasi berikutnya
        
        palindromes.push_back(palindrome);
    } while (next_permutation(half.begin(), half.end()));
    
    return palindromes;
}

// Expand palindrome dari tengah
string expandFromCenter(const string& s, int left, int right) {
    while (left >= 0 && right < s.length() && s[left] == s[right]) {
        left--;
        right++;
    }
    return s.substr(left + 1, right - left - 1);
}

// Cari semua substring palindrome
vector<string> findAllPalindromeSubstrings(const string& s) {
    set<string> palindromes_set; // Gunakan set untuk menghindari duplikasi
    int n = s.length();
    
    for (int i = 0; i < n; i++) {
        // Palindrome dengan center di i (panjang ganjil)
        string palindrome1 = expandFromCenter(s, i, i);
        if (palindrome1.length() > 0) {
            palindromes_set.insert(palindrome1);
        }
        
        // Palindrome dengan center di i dan i+1 (panjang genap)
        string palindrome2 = expandFromCenter(s, i, i + 1);
        if (palindrome2.length() > 0) {
            palindromes_set.insert(palindrome2);
        }
    }
    
    // Konversi set ke vector dan sort berdasarkan panjang
    vector<string> palindromes(palindromes_set.begin(), palindromes_set.end());
    sort(palindromes.begin(), palindromes.end(), [](const string& a, const string& b) {
        if (a.length() != b.length()) {
            return a.length() > b.length(); // Sort by length (descending)
        }
        return a < b; // Then by lexicographical order
    });
    
    return palindromes;
}

// Generate palindrome dengan pola tertentu
vector<string> generatePatternedPalindromes(int length, char fill_char = 'a') {
    vector<string> patterns;
    
    if (length <= 0) return patterns;
    
    // Pattern 1: Semua karakter sama
    patterns.push_back(string(length, fill_char));
    
    // Pattern 2: ABCBA style
    if (length >= 3) {
        string pattern = "";
        for (int i = 0; i < (length + 1) / 2; i++) {
            pattern += char('a' + i);
        }
        for (int i = (length - 1) / 2 - 1; i >= 0; i--) {
            pattern += char('a' + i);
        }
        patterns.push_back(pattern);
    }
    
    // Pattern 3: Numeric palindrome
    if (length >= 1) {
        string num_pattern = "";
        for (int i = 0; i < (length + 1) / 2; i++) {
            num_pattern += char('0' + i % 10);
        }
        for (int i = (length - 1) / 2 - 1; i >= 0; i--) {
            num_pattern += char('0' + i % 10);
        }
        patterns.push_back(num_pattern);
    }
    
    // Pattern 4: Mirror pattern dengan 2 karakter
    if (length >= 2) {
        string mirror = "";
        for (int i = 0; i < length; i++) {
            if (i < length / 2) {
                mirror += char('a' + i % 2);
            } else {
                mirror += char('a' + (length - 1 - i) % 2);
            }
        }
        patterns.push_back(mirror);
    }
    
    return patterns;
}

// Validasi dan analisis palindrome
void analyzePalindrome(const string& s) {
    cout << "\n=== ANALISIS PALINDROME ===" << endl;
    cout << "String: \"" << s << "\"" << endl;
    cout << "Panjang: " << s.length() << endl;
    cout << "Adalah palindrome: " << (isPalindrome(s) ? "YA" : "TIDAK") << endl;
    
    if (!isPalindrome(s)) {
        // Hitung minimum karakter yang perlu ditambah
        string prefix_palindrome = generatePalindromeByPrefix(s);
        string suffix_palindrome = generatePalindromeBySuffix(s);
        
        cout << "\nOpsi untuk membuat palindrome:" << endl;
        cout << "1. Tambah di depan (" << prefix_palindrome.length() - s.length() 
             << " karakter): \"" << prefix_palindrome << "\"" << endl;
        cout << "2. Tambah di belakang (" << suffix_palindrome.length() - s.length() 
             << " karakter): \"" << suffix_palindrome << "\"" << endl;
        
        // Pilih yang lebih efisien
        if (prefix_palindrome.length() <= suffix_palindrome.length()) {
            cout << "Rekomendasi: Gunakan opsi 1 (lebih efisien)" << endl;
        } else {
            cout << "Rekomendasi: Gunakan opsi 2 (lebih efisien)" << endl;
        }
    }
    
    // Cari substring palindrome terpanjang
    string longest = longestPalindromeSubstring(s);
    cout << "\nSubstring palindrome terpanjang: \"" << longest << "\" (panjang: " << longest.length() << ")" << endl;
    
    // Cari semua substring palindrome
    vector<string> all_palindromes = findAllPalindromeSubstrings(s);
    cout << "Jumlah substring palindrome unik: " << all_palindromes.size() << endl;
    
    if (all_palindromes.size() > 0) {
        cout << "Substring palindrome (diurutkan berdasarkan panjang):" << endl;
        for (int i = 0; i < min(10, (int)all_palindromes.size()); i++) {
            cout << i+1 << ". \"" << all_palindromes[i] << "\" (panjang: " << all_palindromes[i].length() << ")" << endl;
        }
        if (all_palindromes.size() > 10) {
            cout << "... dan " << all_palindromes.size() - 10 << " lainnya" << endl;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "=== STRING PALINDROME GENERATOR ===" << endl;
    
    int choice;
    while (true) {
        cout << "\n=== MENU ===" << endl;
        cout << "1. Cek dan analisis palindrome" << endl;
        cout << "2. Generate palindrome dari string" << endl;
        cout << "3. Generate palindrome dari permutasi karakter" << endl;
        cout << "4. Generate palindrome dengan pola" << endl;
        cout << "5. Cari substring palindrome" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        cin.ignore(); // Clear buffer
        
        switch (choice) {
            case 1: {
                string input;
                cout << "Masukkan string: ";
                getline(cin, input);
                
                analyzePalindrome(input);
                break;
            }
            
            case 2: {
                string input;
                cout << "Masukkan string: ";
                getline(cin, input);
                
                cout << "\n=== GENERATE PALINDROME ===" << endl;
                
                if (isPalindrome(input)) {
                    cout << "String sudah merupakan palindrome!" << endl;
                } else {
                    string prefix_result = generatePalindromeByPrefix(input);
                    string suffix_result = generatePalindromeBySuffix(input);
                    
                    cout << "Original: \"" << input << "\"" << endl;
                    cout << "Dengan prefix: \"" << prefix_result << "\" (+" << prefix_result.length() - input.length() << " karakter)" << endl;
                    cout << "Dengan suffix: \"" << suffix_result << "\" (+" << suffix_result.length() - input.length() << " karakter)" << endl;
                }
                break;
            }
            
            case 3: {
                string chars;
                cout << "Masukkan karakter untuk permutasi: ";
                getline(cin, chars);
                
                vector<string> permutation_palindromes = generatePalindromePermutations(chars);
                
                if (permutation_palindromes.empty()) {
                    cout << "Tidak dapat membentuk palindrome dari karakter tersebut!" << endl;
                    
                    // Analisis mengapa tidak bisa
                    map<char, int> freq;
                    for (char c : chars) freq[c]++;
                    
                    int odd_count = 0;
                    cout << "Frekuensi karakter:" << endl;
                    for (auto& pair : freq) {
                        cout << "'" << pair.first << "': " << pair.second << (pair.second % 2 == 1 ? " (ganjil)" : " (genap)") << endl;
                        if (pair.second % 2 == 1) odd_count++;
                    }
                    cout << "Untuk membentuk palindrome, maksimal 1 karakter boleh memiliki frekuensi ganjil." << endl;
                    cout << "Saat ini ada " << odd_count << " karakter dengan frekuensi ganjil." << endl;
                } else {
                    cout << "\nPalindrome yang dapat dibentuk:" << endl;
                    for (int i = 0; i < permutation_palindromes.size(); i++) {
                        cout << i+1 << ". \"" << permutation_palindromes[i] << "\"" << endl;
                    }
                }
                break;
            }
            
            case 4: {
                int length;
                cout << "Masukkan panjang palindrome yang diinginkan: ";
                cin >> length;
                
                vector<string> patterns = generatePatternedPalindromes(length);
                
                cout << "\nPola palindrome dengan panjang " << length << ":" << endl;
                for (int i = 0; i < patterns.size(); i++) {
                    cout << i+1 << ". \"" << patterns[i] << "\"" << endl;
                }
                break;
            }
            
            case 5: {
                string input;
                cout << "Masukkan string: ";
                getline(cin, input);
                
                vector<string> palindromes = findAllPalindromeSubstrings(input);
                
                cout << "\n=== SUBSTRING PALINDROME ===" << endl;
                cout << "String: \"" << input << "\"" << endl;
                cout << "Ditemukan " << palindromes.size() << " substring palindrome unik:" << endl;
                
                for (int i = 0; i < palindromes.size(); i++) {
                    cout << i+1 << ". \"" << palindromes[i] << "\" (panjang: " << palindromes[i].length() << ")" << endl;
                }
                
                if (!palindromes.empty()) {
                    cout << "\nSubstring palindrome terpanjang: \"" << palindromes[0] << "\"" << endl;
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