#include <bits/stdc++.h>
using namespace std;

// Struktur untuk menyimpan informasi karakter
struct CharInfo {
    char character;
    int frequency;
    double percentage;
    
    CharInfo(char c, int freq, double perc) : character(c), frequency(freq), percentage(perc) {}
};

// Comparator untuk sorting berdasarkan frekuensi
bool compareByFrequency(const CharInfo& a, const CharInfo& b) {
    if (a.frequency == b.frequency) {
        return a.character < b.character; // Jika frekuensi sama, sort by alphabetical
    }
    return a.frequency > b.frequency; // Sort by frequency (descending)
}

// Fungsi untuk menganalisis frekuensi karakter
void analyzeCharacterFrequency(const string& text) {
    map<char, int> char_frequency;
    int total_chars = 0;
    int alphabetic_chars = 0;
    int numeric_chars = 0;
    int special_chars = 0;
    int spaces = 0;
    
    // Hitung frekuensi setiap karakter
    for (char c : text) {
        char_frequency[c]++;
        total_chars++;
        
        if (isalpha(c)) {
            alphabetic_chars++;
        } else if (isdigit(c)) {
            numeric_chars++;
        } else if (c == ' ') {
            spaces++;
        } else {
            special_chars++;
        }
    }
    
    cout << "\n=== ANALISIS KARAKTER ===" << endl;
    cout << "Total karakter: " << total_chars << endl;
    cout << "Huruf: " << alphabetic_chars << " (" << fixed << setprecision(1) 
         << (double)alphabetic_chars/total_chars*100 << "%)" << endl;
    cout << "Angka: " << numeric_chars << " (" << fixed << setprecision(1) 
         << (double)numeric_chars/total_chars*100 << "%)" << endl;
    cout << "Spasi: " << spaces << " (" << fixed << setprecision(1) 
         << (double)spaces/total_chars*100 << "%)" << endl;
    cout << "Simbol khusus: " << special_chars << " (" << fixed << setprecision(1) 
         << (double)special_chars/total_chars*100 << "%)" << endl;
    
    // Konversi ke vector untuk sorting
    vector<CharInfo> char_info;
    for (auto& pair : char_frequency) {
        double percentage = (double)pair.second / total_chars * 100;
        char_info.emplace_back(pair.first, pair.second, percentage);
    }
    
    // Sort berdasarkan frekuensi
    sort(char_info.begin(), char_info.end(), compareByFrequency);
    
    // Tampilkan tabel frekuensi
    cout << "\n=== TABEL FREKUENSI KARAKTER ===" << endl;
    cout << "Karakter | Frekuensi | Persentase | Visualisasi" << endl;
    cout << "---------|-----------|------------|-------------" << endl;
    
    int count = 0;
    for (const auto& info : char_info) {
        char display_char = info.character;
        string char_name;
        
        // Khusus untuk karakter tidak terlihat
        if (display_char == ' ') {
            char_name = "[SPASI]";
        } else if (display_char == '\n') {
            char_name = "[NEWLINE]";
        } else if (display_char == '\t') {
            char_name = "[TAB]";
        } else {
            char_name = string(1, display_char);
        }
        
        // Buat visualisasi bar chart
        string bar = "";
        int bar_length = (int)(info.percentage / 2); // Skala 1% = 0.5 karakter
        for (int i = 0; i < bar_length; i++) {
            bar += "█";
        }
        
        cout << setw(8) << char_name << " | " 
             << setw(9) << info.frequency << " | " 
             << setw(9) << fixed << setprecision(2) << info.percentage << "% | " 
             << bar << endl;
        
        // Batasi tampilan untuk teks yang sangat panjang
        count++;
        if (count >= 20 && char_info.size() > 25) {
            cout << "... (dan " << char_info.size() - 20 << " karakter lainnya)" << endl;
            break;
        }
    }
}

// Analisis statistik huruf
void analyzeLetterStatistics(const string& text) {
    map<char, int> letter_freq;
    int total_letters = 0;
    
    // Hitung frekuensi huruf saja (case-insensitive)
    for (char c : text) {
        if (isalpha(c)) {
            letter_freq[tolower(c)]++;
            total_letters++;
        }
    }
    
    if (total_letters == 0) {
        cout << "\nTidak ada huruf dalam teks!" << endl;
        return;
    }
    
    cout << "\n=== ANALISIS HURUF (A-Z) ===" << endl;
    cout << "Total huruf: " << total_letters << endl;
    
    // Konversi ke vector dan sort
    vector<CharInfo> letter_info;
    for (char c = 'a'; c <= 'z'; c++) {
        if (letter_freq[c] > 0) {
            double percentage = (double)letter_freq[c] / total_letters * 100;
            letter_info.emplace_back(c, letter_freq[c], percentage);
        }
    }
    
    sort(letter_info.begin(), letter_info.end(), compareByFrequency);
    
    cout << "\nHuruf tersering:" << endl;
    for (int i = 0; i < min(10, (int)letter_info.size()); i++) {
        cout << i+1 << ". " << (char)toupper(letter_info[i].character) 
             << " (" << letter_info[i].frequency << " kali, " 
             << fixed << setprecision(1) << letter_info[i].percentage << "%)" << endl;
    }
    
    // Analisis vokal vs konsonan
    set<char> vowels = {'a', 'e', 'i', 'o', 'u'};
    int vowel_count = 0, consonant_count = 0;
    
    for (const auto& info : letter_info) {
        if (vowels.count(info.character)) {
            vowel_count += info.frequency;
        } else {
            consonant_count += info.frequency;
        }
    }
    
    cout << "\n=== ANALISIS VOKAL vs KONSONAN ===" << endl;
    cout << "Vokal: " << vowel_count << " (" 
         << fixed << setprecision(1) << (double)vowel_count/total_letters*100 << "%)" << endl;
    cout << "Konsonan: " << consonant_count << " (" 
         << fixed << setprecision(1) << (double)consonant_count/total_letters*100 << "%)" << endl;
}

// Analisis kata
void analyzeWords(const string& text) {
    istringstream iss(text);
    string word;
    map<string, int> word_frequency;
    vector<int> word_lengths;
    int total_words = 0;
    
    while (iss >> word) {
        // Clean word (remove punctuation)
        string clean_word = "";
        for (char c : word) {
            if (isalpha(c)) {
                clean_word += tolower(c);
            }
        }
        
        if (!clean_word.empty()) {
            word_frequency[clean_word]++;
            word_lengths.push_back(clean_word.length());
            total_words++;
        }
    }
    
    if (total_words == 0) {
        cout << "\nTidak ada kata dalam teks!" << endl;
        return;
    }
    
    cout << "\n=== ANALISIS KATA ===" << endl;
    cout << "Total kata: " << total_words << endl;
    cout << "Kata unik: " << word_frequency.size() << endl;
    
    // Panjang kata rata-rata
    double avg_length = 0;
    for (int len : word_lengths) {
        avg_length += len;
    }
    avg_length /= word_lengths.size();
    
    // Panjang kata terpendek dan terpanjang
    int min_length = *min_element(word_lengths.begin(), word_lengths.end());
    int max_length = *max_element(word_lengths.begin(), word_lengths.end());
    
    cout << "Panjang rata-rata: " << fixed << setprecision(2) << avg_length << " karakter" << endl;
    cout << "Kata terpendek: " << min_length << " karakter" << endl;
    cout << "Kata terpanjang: " << max_length << " karakter" << endl;
    
    // Kata tersering
    vector<pair<string, int>> sorted_words(word_frequency.begin(), word_frequency.end());
    sort(sorted_words.begin(), sorted_words.end(), 
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return a.second > b.second;
         });
    
    cout << "\nKata tersering:" << endl;
    for (int i = 0; i < min(10, (int)sorted_words.size()); i++) {
        cout << i+1 << ". \"" << sorted_words[i].first << "\" (" 
             << sorted_words[i].second << " kali)" << endl;
    }
}

// Deteksi pola dalam teks
void detectPatterns(const string& text) {
    cout << "\n=== DETEKSI POLA ===" << endl;
    
    // Cek palindrome
    bool is_palindrome = true;
    string clean_text = "";
    for (char c : text) {
        if (isalnum(c)) {
            clean_text += tolower(c);
        }
    }
    
    int n = clean_text.length();
    for (int i = 0; i < n/2; i++) {
        if (clean_text[i] != clean_text[n-1-i]) {
            is_palindrome = false;
            break;
        }
    }
    
    cout << "Palindrome: " << (is_palindrome ? "YA" : "TIDAK") << endl;
    
    // Cek substring berulang
    map<string, vector<int>> substring_positions;
    
    // Cari substring panjang 3-5 karakter yang muncul lebih dari sekali
    for (int len = 3; len <= min(5, (int)text.length()); len++) {
        for (int i = 0; i <= (int)text.length() - len; i++) {
            string substr = text.substr(i, len);
            substring_positions[substr].push_back(i);
        }
    }
    
    cout << "\nSubstring berulang:" << endl;
    bool found_repeats = false;
    for (auto& pair : substring_positions) {
        if (pair.second.size() > 1 && pair.first.find_first_not_of(" \t\n") != string::npos) {
            cout << "\"" << pair.first << "\" muncul " << pair.second.size() << " kali pada posisi: ";
            for (int i = 0; i < pair.second.size(); i++) {
                cout << pair.second[i];
                if (i < pair.second.size() - 1) cout << ", ";
            }
            cout << endl;
            found_repeats = true;
        }
    }
    
    if (!found_repeats) {
        cout << "Tidak ditemukan substring berulang yang signifikan." << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string text;
    
    cout << "=== CHARACTER FREQUENCY ANALYZER ===" << endl;
    cout << "Masukkan teks (tekan Enter dua kali untuk selesai):" << endl;
    
    string line;
    while (getline(cin, line)) {
        if (line.empty() && !text.empty()) {
            break;
        }
        if (!text.empty()) {
            text += "\n";
        }
        text += line;
    }
    
    if (text.empty()) {
        cout << "Tidak ada teks yang dimasukkan!" << endl;
        return 1;
    }
    
    int choice;
    while (true) {
        cout << "\n=== MENU ANALISIS ===" << endl;
        cout << "1. Analisis semua karakter" << endl;
        cout << "2. Analisis huruf (A-Z)" << endl;
        cout << "3. Analisis kata" << endl;
        cout << "4. Deteksi pola" << endl;
        cout << "5. Analisis lengkap" << endl;
        cout << "6. Ganti teks" << endl;
        cout << "7. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        cin.ignore();
        
        switch (choice) {
            case 1:
                analyzeCharacterFrequency(text);
                break;
                
            case 2:
                analyzeLetterStatistics(text);
                break;
                
            case 3:
                analyzeWords(text);
                break;
                
            case 4:
                detectPatterns(text);
                break;
                
            case 5:
                analyzeCharacterFrequency(text);
                analyzeLetterStatistics(text);
                analyzeWords(text);
                detectPatterns(text);
                break;
                
            case 6:
                cout << "Masukkan teks baru (tekan Enter dua kali untuk selesai):" << endl;
                text = "";
                while (getline(cin, line)) {
                    if (line.empty() && !text.empty()) {
                        break;
                    }
                    if (!text.empty()) {
                        text += "\n";
                    }
                    text += line;
                }
                cout << "Teks berhasil diganti!" << endl;
                break;
                
            case 7:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}