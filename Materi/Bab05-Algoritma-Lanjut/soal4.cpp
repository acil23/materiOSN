#include <bits/stdc++.h>
using namespace std;

// Sequence Analyzer using Longest Common Subsequence and variants
class SequenceAnalyzer {
private:
    vector<vector<int>> lcs_table;
    
public:
    // Problem 1: Longest Common Subsequence (LCS)
    pair<int, string> longestCommonSubsequence(const string& str1, const string& str2) {
        int m = str1.length();
        int n = str2.length();
        
        // DP table: dp[i][j] represents LCS length of str1[0...i-1] and str2[0...j-1]
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        cout << "\n=== LCS DP Table Construction ===" << endl;
        cout << "Building table for strings:" << endl;
        cout << "String 1: \"" << str1 << "\"" << endl;
        cout << "String 2: \"" << str2 << "\"" << endl;
        
        // Print header
        cout << "\n    ";
        for (int j = 0; j <= n; j++) {
            if (j == 0) cout << "  ε";
            else cout << setw(3) << str2[j-1];
        }
        cout << endl;
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            cout << setw(3) << str1[i-1] << " ";
            for (int j = 1; j <= n; j++) {
                if (str1[i-1] == str2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
                cout << setw(3) << dp[i][j];
            }
            cout << endl;
        }
        
        // Reconstruct the LCS
        string lcs = "";
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (str1[i-1] == str2[j-1]) {
                lcs = str1[i-1] + lcs;
                i--;
                j--;
            } else if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else {
                j--;
            }
        }
        
        lcs_table = dp; // Store for other operations
        return {dp[m][n], lcs};
    }
    
    // Problem 2: Longest Common Substring (continuous)
    pair<int, string> longestCommonSubstring(const string& str1, const string& str2) {
        int m = str1.length();
        int n = str2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int max_length = 0;
        int ending_pos_i = 0;
        
        cout << "\n=== LCS Substring DP Table ===" << endl;
        cout << "    ";
        for (int j = 0; j <= n; j++) {
            if (j == 0) cout << "  ε";
            else cout << setw(3) << str2[j-1];
        }
        cout << endl;
        
        for (int i = 1; i <= m; i++) {
            cout << setw(3) << str1[i-1] << " ";
            for (int j = 1; j <= n; j++) {
                if (str1[i-1] == str2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                    if (dp[i][j] > max_length) {
                        max_length = dp[i][j];
                        ending_pos_i = i;
                    }
                } else {
                    dp[i][j] = 0;
                }
                cout << setw(3) << dp[i][j];
            }
            cout << endl;
        }
        
        string lcs_substring = str1.substr(ending_pos_i - max_length, max_length);
        return {max_length, lcs_substring};
    }
    
    // Problem 3: Edit Distance with operations tracking
    struct EditOperation {
        string operation;
        int pos1, pos2;
        char ch1, ch2;
        
        EditOperation(const string& op, int p1, int p2, char c1, char c2 = '\0') 
            : operation(op), pos1(p1), pos2(p2), ch1(c1), ch2(c2) {}
    };
    
    pair<int, vector<EditOperation>> editDistanceWithOperations(const string& str1, const string& str2) {
        int m = str1.length();
        int n = str2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        vector<vector<string>> operations(m + 1, vector<string>(n + 1));
        
        // Initialize base cases
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i;
            operations[i][0] = "DELETE" + to_string(i);
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j;
            operations[0][j] = "INSERT" + to_string(j);
        }
        
        cout << "\n=== Edit Distance with Operations ===" << endl;
        cout << "    ";
        for (int j = 0; j <= min(n, 8); j++) {
            if (j == 0) cout << "    ε";
            else cout << setw(5) << str2[j-1];
        }
        cout << endl;
        
        // Fill the table
        for (int i = 1; i <= m; i++) {
            cout << setw(5) << str1[i-1];
            for (int j = 1; j <= n; j++) {
                if (str1[i-1] == str2[j-1]) {
                    dp[i][j] = dp[i-1][j-1];
                    operations[i][j] = "MATCH";
                } else {
                    int deletion = dp[i-1][j] + 1;
                    int insertion = dp[i][j-1] + 1;
                    int substitution = dp[i-1][j-1] + 1;
                    
                    if (deletion <= insertion && deletion <= substitution) {
                        dp[i][j] = deletion;
                        operations[i][j] = "DELETE";
                    } else if (insertion <= substitution) {
                        dp[i][j] = insertion;
                        operations[i][j] = "INSERT";
                    } else {
                        dp[i][j] = substitution;
                        operations[i][j] = "SUBSTITUTE";
                    }
                }
                if (j <= 8) cout << setw(5) << dp[i][j];
            }
            cout << endl;
        }
        
        // Reconstruct operations
        vector<EditOperation> ops;
        int i = m, j = n;
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0 && operations[i][j] == "MATCH") {
                ops.push_back(EditOperation("MATCH", i-1, j-1, str1[i-1], str2[j-1]));
                i--; j--;
            } else if (i > 0 && j > 0 && operations[i][j] == "SUBSTITUTE") {
                ops.push_back(EditOperation("SUBSTITUTE", i-1, j-1, str1[i-1], str2[j-1]));
                i--; j--;
            } else if (i > 0 && operations[i][j] == "DELETE") {
                ops.push_back(EditOperation("DELETE", i-1, j, str1[i-1]));
                i--;
            } else if (j > 0 && operations[i][j] == "INSERT") {
                ops.push_back(EditOperation("INSERT", i, j-1, str2[j-1]));
                j--;
            }
        }
        
        reverse(ops.begin(), ops.end());
        return {dp[m][n], ops};
    }
    
    // Problem 4: Sequence Alignment with scoring
    pair<int, pair<string, string>> sequenceAlignment(const string& seq1, const string& seq2, 
                                                     int match_score = 2, 
                                                     int mismatch_penalty = -1, 
                                                     int gap_penalty = -1) {
        int m = seq1.length();
        int n = seq2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        
        // Initialize with gap penalties
        for (int i = 0; i <= m; i++) dp[i][0] = i * gap_penalty;
        for (int j = 0; j <= n; j++) dp[0][j] = j * gap_penalty;
        
        cout << "\n=== Sequence Alignment (Needleman-Wunsch) ===" << endl;
        cout << "Scoring: Match=" << match_score << ", Mismatch=" << mismatch_penalty 
             << ", Gap=" << gap_penalty << endl;
        
        // Fill the table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                int match = dp[i-1][j-1] + (seq1[i-1] == seq2[j-1] ? match_score : mismatch_penalty);
                int delete_op = dp[i-1][j] + gap_penalty;
                int insert_op = dp[i][j-1] + gap_penalty;
                
                dp[i][j] = max({match, delete_op, insert_op});
            }
        }
        
        // Reconstruct alignment
        string aligned1 = "", aligned2 = "";
        int i = m, j = n;
        
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0) {
                int current_score = dp[i][j];
                int match_score_here = dp[i-1][j-1] + (seq1[i-1] == seq2[j-1] ? match_score : mismatch_penalty);
                
                if (current_score == match_score_here) {
                    aligned1 = seq1[i-1] + aligned1;
                    aligned2 = seq2[j-1] + aligned2;
                    i--; j--;
                    continue;
                }
            }
            
            if (i > 0 && dp[i][j] == dp[i-1][j] + gap_penalty) {
                aligned1 = seq1[i-1] + aligned1;
                aligned2 = "-" + aligned2;
                i--;
            } else if (j > 0) {
                aligned1 = "-" + aligned1;
                aligned2 = seq2[j-1] + aligned2;
                j--;
            }
        }
        
        return {dp[m][n], {aligned1, aligned2}};
    }
    
    // Problem 5: Palindrome-related operations
    int longestPalindromicSubsequence(const string& str) {
        string rev_str = str;
        reverse(rev_str.begin(), rev_str.end());
        
        cout << "\n=== Longest Palindromic Subsequence ===" << endl;
        cout << "Finding LCS of string and its reverse:" << endl;
        cout << "Original: \"" << str << "\"" << endl;
        cout << "Reversed: \"" << rev_str << "\"" << endl;
        
        auto [length, lcs] = longestCommonSubsequence(str, rev_str);
        
        cout << "Longest Palindromic Subsequence: \"" << lcs << "\"" << endl;
        return length;
    }
    
    // Problem 6: Multiple sequence analysis
    vector<vector<int>> multipleSequenceComparison(const vector<string>& sequences) {
        int n = sequences.size();
        vector<vector<int>> similarity_matrix(n, vector<int>(n));
        
        cout << "\n=== Multiple Sequence Comparison ===" << endl;
        cout << "Computing pairwise LCS lengths:" << endl;
        
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (i == j) {
                    similarity_matrix[i][j] = sequences[i].length();
                } else {
                    auto [length, lcs] = longestCommonSubsequence(sequences[i], sequences[j]);
                    similarity_matrix[i][j] = similarity_matrix[j][i] = length;
                }
            }
        }
        
        // Print similarity matrix
        cout << "\nSimilarity Matrix (LCS lengths):" << endl;
        cout << "    ";
        for (int i = 0; i < n; i++) {
            cout << setw(4) << i;
        }
        cout << endl;
        
        for (int i = 0; i < n; i++) {
            cout << setw(3) << i << ":";
            for (int j = 0; j < n; j++) {
                cout << setw(4) << similarity_matrix[i][j];
            }
            cout << endl;
        }
        
        return similarity_matrix;
    }
    
    // Utility function to calculate sequence similarity percentage
    double calculateSimilarity(const string& str1, const string& str2) {
        auto [lcs_length, lcs] = longestCommonSubsequence(str1, str2);
        int max_length = max(str1.length(), str2.length());
        return (double)lcs_length / max_length * 100.0;
    }
    
    // Advanced: Find all LCS (there might be multiple)
    void findAllLCS(const string& str1, const string& str2, int i, int j, string current_lcs, set<string>& all_lcs) {
        if (i == 0 || j == 0) {
            reverse(current_lcs.begin(), current_lcs.end());
            all_lcs.insert(current_lcs);
            return;
        }
        
        if (str1[i-1] == str2[j-1]) {
            current_lcs += str1[i-1];
            findAllLCS(str1, str2, i-1, j-1, current_lcs, all_lcs);
        } else {
            if (lcs_table[i-1][j] >= lcs_table[i][j-1]) {
                findAllLCS(str1, str2, i-1, j, current_lcs, all_lcs);
            }
            if (lcs_table[i][j-1] >= lcs_table[i-1][j]) {
                findAllLCS(str1, str2, i, j-1, current_lcs, all_lcs);
            }
        }
    }
};

void printEditOperations(const vector<SequenceAnalyzer::EditOperation>& operations) {
    cout << "\nEdit Operations Sequence:" << endl;
    cout << "Step | Operation    | Position | Characters" << endl;
    cout << "-----|--------------|----------|------------" << endl;
    
    for (int i = 0; i < operations.size(); i++) {
        cout << setw(4) << i+1 << " | " << setw(12) << operations[i].operation 
             << " | " << setw(8) << operations[i].pos1;
        
        if (operations[i].operation == "MATCH") {
            cout << " | " << operations[i].ch1 << " = " << operations[i].ch2 << endl;
        } else if (operations[i].operation == "SUBSTITUTE") {
            cout << " | " << operations[i].ch1 << " -> " << operations[i].ch2 << endl;
        } else if (operations[i].operation == "DELETE") {
            cout << " | " << operations[i].ch1 << " (delete)" << endl;
        } else if (operations[i].operation == "INSERT") {
            cout << " | " << operations[i].ch1 << " (insert)" << endl;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    SequenceAnalyzer analyzer;
    
    int choice;
    while (true) {
        cout << "\n=== SEQUENCE ANALYZER ===" << endl;
        cout << "1. Longest Common Subsequence (LCS)" << endl;
        cout << "2. Longest Common Substring (Continuous)" << endl;
        cout << "3. Edit Distance with Operations" << endl;
        cout << "4. Sequence Alignment (Bioinformatics)" << endl;
        cout << "5. Longest Palindromic Subsequence" << endl;
        cout << "6. Multiple Sequence Comparison" << endl;
        cout << "7. All Possible LCS" << endl;
        cout << "8. Sequence Similarity Analysis" << endl;
        cout << "9. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                string str1, str2;
                cout << "Masukkan string pertama: ";
                cin >> str1;
                cout << "Masukkan string kedua: ";
                cin >> str2;
                
                auto start_time = chrono::high_resolution_clock::now();
                auto [length, lcs] = analyzer.longestCommonSubsequence(str1, str2);
                auto end_time = chrono::high_resolution_clock::now();
                
                cout << "\n=== LCS RESULTS ===" << endl;
                cout << "LCS Length: " << length << endl;
                cout << "LCS String: \"" << lcs << "\"" << endl;
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Computation Time: " << duration.count() << " microseconds" << endl;
                
                cout << "\nComplexity: O(m×n) time, O(m×n) space" << endl;
                cout << "Where m = " << str1.length() << ", n = " << str2.length() << endl;
                break;
            }
            
            case 2: {
                string str1, str2;
                cout << "Masukkan string pertama: ";
                cin >> str1;
                cout << "Masukkan string kedua: ";
                cin >> str2;
                
                auto [length, substring] = analyzer.longestCommonSubstring(str1, str2);
                
                cout << "\n=== LONGEST COMMON SUBSTRING RESULTS ===" << endl;
                cout << "Substring Length: " << length << endl;
                cout << "Common Substring: \"" << substring << "\"" << endl;
                
                if (length > 0) {
                    size_t pos1 = str1.find(substring);
                    size_t pos2 = str2.find(substring);
                    cout << "Position in string 1: " << pos1 << endl;
                    cout << "Position in string 2: " << pos2 << endl;
                }
                break;
            }
            
            case 3: {
                string str1, str2;
                cout << "Masukkan string asal: ";
                cin >> str1;
                cout << "Masukkan string target: ";
                cin >> str2;
                
                auto [distance, operations] = analyzer.editDistanceWithOperations(str1, str2);
                
                cout << "\n=== EDIT DISTANCE RESULTS ===" << endl;
                cout << "Minimum Edit Distance: " << distance << endl;
                cout << "Total Operations Required: " << operations.size() << endl;
                
                printEditOperations(operations);
                
                cout << "\nTransformation Preview:" << endl;
                cout << "\"" << str1 << "\" -> \"" << str2 << "\"" << endl;
                break;
            }
            
            case 4: {
                string seq1, seq2;
                int match, mismatch, gap;
                
                cout << "Masukkan sequence pertama: ";
                cin >> seq1;
                cout << "Masukkan sequence kedua: ";
                cin >> seq2;
                cout << "Match score (default 2): ";
                cin >> match;
                cout << "Mismatch penalty (default -1): ";
                cin >> mismatch;
                cout << "Gap penalty (default -1): ";
                cin >> gap;
                
                auto [score, alignment] = analyzer.sequenceAlignment(seq1, seq2, match, mismatch, gap);
                
                cout << "\n=== SEQUENCE ALIGNMENT RESULTS ===" << endl;
                cout << "Alignment Score: " << score << endl;
                cout << "\nOptimal Alignment:" << endl;
                cout << "Seq1: " << alignment.first << endl;
                cout << "      ";
                for (int i = 0; i < alignment.first.length(); i++) {
                    if (alignment.first[i] == alignment.second[i]) {
                        cout << "|";
                    } else if (alignment.first[i] == '-' || alignment.second[i] == '-') {
                        cout << " ";
                    } else {
                        cout << ":";
                    }
                }
                cout << endl;
                cout << "Seq2: " << alignment.second << endl;
                
                // Calculate alignment statistics
                int matches = 0, mismatches = 0, gaps = 0;
                for (int i = 0; i < alignment.first.length(); i++) {
                    if (alignment.first[i] == '-' || alignment.second[i] == '-') {
                        gaps++;
                    } else if (alignment.first[i] == alignment.second[i]) {
                        matches++;
                    } else {
                        mismatches++;
                    }
                }
                
                cout << "\nAlignment Statistics:" << endl;
                cout << "Matches: " << matches << endl;
                cout << "Mismatches: " << mismatches << endl;
                cout << "Gaps: " << gaps << endl;
                cout << "Identity: " << fixed << setprecision(1) 
                     << (double)matches / alignment.first.length() * 100 << "%" << endl;
                break;
            }
            
            case 5: {
                string str;
                cout << "Masukkan string: ";
                cin >> str;
                
                int lps_length = analyzer.longestPalindromicSubsequence(str);
                
                cout << "\n=== PALINDROMIC ANALYSIS ===" << endl;
                cout << "String: \"" << str << "\"" << endl;
                cout << "Longest Palindromic Subsequence Length: " << lps_length << endl;
                
                // Calculate minimum deletions to make palindrome
                int min_deletions = str.length() - lps_length;
                cout << "Minimum deletions to make palindrome: " << min_deletions << endl;
                break;
            }
            
            case 6: {
                int n;
                cout << "Masukkan jumlah sequences: ";
                cin >> n;
                
                vector<string> sequences(n);
                cout << "Masukkan sequences:" << endl;
                for (int i = 0; i < n; i++) {
                    cout << "Sequence " << i+1 << ": ";
                    cin >> sequences[i];
                }
                
                cout << "\nSequences:" << endl;
                for (int i = 0; i < n; i++) {
                    cout << i << ": \"" << sequences[i] << "\"" << endl;
                }
                
                vector<vector<int>> similarity = analyzer.multipleSequenceComparison(sequences);
                
                cout << "\nSimilarity Percentages:" << endl;
                cout << "    ";
                for (int i = 0; i < n; i++) {
                    cout << setw(6) << i;
                }
                cout << endl;
                
                for (int i = 0; i < n; i++) {
                    cout << setw(3) << i << ":";
                    for (int j = 0; j < n; j++) {
                        if (i == j) {
                            cout << setw(6) << "100%";
                        } else {
                            double percentage = analyzer.calculateSimilarity(sequences[i], sequences[j]);
                            cout << setw(5) << fixed << setprecision(1) << percentage << "%";
                        }
                    }
                    cout << endl;
                }
                break;
            }
            
            case 7: {
                string str1, str2;
                cout << "Masukkan string pertama: ";
                cin >> str1;
                cout << "Masukkan string kedua: ";
                cin >> str2;
                
                // First get the LCS length and table
                auto [length, one_lcs] = analyzer.longestCommonSubsequence(str1, str2);
                
                cout << "\n=== ALL POSSIBLE LCS ===" << endl;
                cout << "LCS Length: " << length << endl;
                cout << "One LCS example: \"" << one_lcs << "\"" << endl;
                
                set<string> all_lcs;
                analyzer.findAllLCS(str1, str2, str1.length(), str2.length(), "", all_lcs);
                
                cout << "\nAll possible LCS (" << all_lcs.size() << " total):" << endl;
                int count = 1;
                for (const string& lcs : all_lcs) {
                    cout << count++ << ". \"" << lcs << "\"" << endl;
                    if (count > 10) {
                        cout << "... and " << (all_lcs.size() - 10) << " more" << endl;
                        break;
                    }
                }
                break;
            }
            
            case 8: {
                string str1, str2;
                cout << "Masukkan string pertama: ";
                cin >> str1;
                cout << "Masukkan string kedua: ";
                cin >> str2;
                
                cout << "\n=== COMPREHENSIVE SIMILARITY ANALYSIS ===" << endl;
                
                // LCS analysis
                auto [lcs_length, lcs] = analyzer.longestCommonSubsequence(str1, str2);
                cout << "LCS Length: " << lcs_length << endl;
                cout << "LCS: \"" << lcs << "\"" << endl;
                
                // Substring analysis
                auto [substring_length, common_substring] = analyzer.longestCommonSubstring(str1, str2);
                cout << "Longest Common Substring: \"" << common_substring << "\" (length: " << substring_length << ")" << endl;
                
                // Edit distance
                auto [edit_dist, operations] = analyzer.editDistanceWithOperations(str1, str2);
                cout << "Edit Distance: " << edit_dist << endl;
                
                // Similarity metrics
                double lcs_similarity = analyzer.calculateSimilarity(str1, str2);
                double edit_similarity = 1.0 - (double)edit_dist / max(str1.length(), str2.length());
                double jaccard_similarity = (double)lcs_length / (str1.length() + str2.length() - lcs_length);
                
                cout << "\nSimilarity Metrics:" << endl;
                cout << "LCS-based similarity: " << fixed << setprecision(1) << lcs_similarity << "%" << endl;
                cout << "Edit-based similarity: " << edit_similarity * 100 << "%" << endl;
                cout << "Jaccard similarity: " << jaccard_similarity * 100 << "%" << endl;
                
                cout << "\nRecommendation: ";
                if (lcs_similarity > 80) {
                    cout << "Highly similar sequences" << endl;
                } else if (lcs_similarity > 50) {
                    cout << "Moderately similar sequences" << endl;
                } else {
                    cout << "Low similarity sequences" << endl;
                }
                break;
            }
            
            case 9:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}