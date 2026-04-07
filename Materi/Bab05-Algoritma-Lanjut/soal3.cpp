#include <bits/stdc++.h>
using namespace std;

// Maximum Value Selector using Dynamic Programming
// Demonstrates Knapsack variants, Fibonacci optimization, and LIS

class DynamicProgramming {
private:
    vector<int> memo;
    vector<vector<int>> dp_table;
    int fibonacci_calls;
    
public:
    // Problem 1: 0/1 Knapsack Problem
    struct Item {
        int value, weight;
        double ratio; // value/weight ratio
        
        Item(int v, int w) : value(v), weight(w) {
            ratio = (w == 0) ? 0 : (double)v / w;
        }
    };
    
    // Naive recursive approach (exponential time)
    int knapsackRecursive(vector<Item>& items, int capacity, int index) {
        if (index >= items.size() || capacity <= 0) return 0;
        
        // Option 1: Don't include current item
        int without = knapsackRecursive(items, capacity, index + 1);
        
        // Option 2: Include current item (if it fits)
        int with = 0;
        if (items[index].weight <= capacity) {
            with = items[index].value + 
                   knapsackRecursive(items, capacity - items[index].weight, index + 1);
        }
        
        return max(without, with);
    }
    
    // Memoization approach (top-down DP)
    int knapsackMemo(vector<Item>& items, int capacity, int index, vector<vector<int>>& memo) {
        if (index >= items.size() || capacity <= 0) return 0;
        
        if (memo[index][capacity] != -1) return memo[index][capacity];
        
        // Don't include current item
        int without = knapsackMemo(items, capacity, index + 1, memo);
        
        // Include current item (if it fits)
        int with = 0;
        if (items[index].weight <= capacity) {
            with = items[index].value + 
                   knapsackMemo(items, capacity - items[index].weight, index + 1, memo);
        }
        
        memo[index][capacity] = max(without, with);
        return memo[index][capacity];
    }
    
    // Tabulation approach (bottom-up DP)
    pair<int, vector<int>> knapsackTabulation(vector<Item>& items, int capacity) {
        int n = items.size();
        vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
        
        cout << "\nKnapsack DP Table Construction:" << endl;
        cout << "Item\\Cap ";
        for (int w = 0; w <= min(10, capacity); w++) {
            cout << setw(4) << w;
        }
        if (capacity > 10) cout << " ...";
        cout << endl;
        
        // Fill the table
        for (int i = 1; i <= n; i++) {
            cout << "Item " << i-1 << "  ";
            for (int w = 0; w <= capacity; w++) {
                // Don't include item i-1
                dp[i][w] = dp[i-1][w];
                
                // Include item i-1 if it fits
                if (items[i-1].weight <= w) {
                    dp[i][w] = max(dp[i][w], 
                                   dp[i-1][w - items[i-1].weight] + items[i-1].value);
                }
                
                if (w <= 10) cout << setw(4) << dp[i][w];
            }
            if (capacity > 10) cout << " ...";
            cout << endl;
        }
        
        // Reconstruct solution
        vector<int> selected_items;
        int w = capacity;
        for (int i = n; i >= 1 && w >= 0; i--) {
            if (dp[i][w] != dp[i-1][w]) {
                selected_items.push_back(i-1);
                w -= items[i-1].weight;
            }
        }
        
        reverse(selected_items.begin(), selected_items.end());
        return {dp[n][capacity], selected_items};
    }
    
    // Problem 2: Fibonacci with DP optimization
    long long fibonacciNaive(int n) {
        fibonacci_calls++;
        if (n <= 1) return n;
        return fibonacciNaive(n-1) + fibonacciNaive(n-2);
    }
    
    long long fibonacciMemo(int n, vector<long long>& memo) {
        if (n <= 1) return n;
        if (memo[n] != -1) return memo[n];
        
        memo[n] = fibonacciMemo(n-1, memo) + fibonacciMemo(n-2, memo);
        return memo[n];
    }
    
    long long fibonacciTabulation(int n) {
        if (n <= 1) return n;
        
        vector<long long> dp(n + 1);
        dp[0] = 0;
        dp[1] = 1;
        
        cout << "Fibonacci DP sequence: ";
        cout << dp[0] << ", " << dp[1];
        
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i-1] + dp[i-2];
            if (i <= 10) cout << ", " << dp[i];
        }
        if (n > 10) cout << ", ..., " << dp[n];
        cout << endl;
        
        return dp[n];
    }
    
    // Space-optimized Fibonacci (O(1) space)
    long long fibonacciOptimized(int n) {
        if (n <= 1) return n;
        
        long long prev2 = 0, prev1 = 1, current = 0;
        
        cout << "Space-optimized Fibonacci: ";
        cout << prev2 << ", " << prev1;
        
        for (int i = 2; i <= n; i++) {
            current = prev1 + prev2;
            if (i <= 10) cout << ", " << current;
            prev2 = prev1;
            prev1 = current;
        }
        if (n > 10) cout << ", ..., " << current;
        cout << endl;
        
        return current;
    }
    
    // Problem 3: Longest Increasing Subsequence (LIS)
    pair<int, vector<int>> longestIncreasingSubsequence(vector<int>& arr) {
        int n = arr.size();
        if (n == 0) return {0, {}};
        
        vector<int> dp(n, 1);
        vector<int> parent(n, -1);
        
        cout << "\nLIS DP Process:" << endl;
        cout << "Index: ";
        for (int i = 0; i < n; i++) {
            cout << setw(4) << i;
        }
        cout << endl;
        
        cout << "Value: ";
        for (int i = 0; i < n; i++) {
            cout << setw(4) << arr[i];
        }
        cout << endl;
        
        // Fill DP table
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[j] < arr[i] && dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    parent[i] = j;
                }
            }
            
            cout << "DP[" << i << "]: ";
            for (int k = 0; k <= i; k++) {
                cout << setw(4) << dp[k];
            }
            cout << endl;
        }
        
        // Find maximum length and its ending position
        int max_length = dp[0];
        int max_pos = 0;
        for (int i = 1; i < n; i++) {
            if (dp[i] > max_length) {
                max_length = dp[i];
                max_pos = i;
            }
        }
        
        // Reconstruct LIS
        vector<int> lis;
        int current = max_pos;
        while (current != -1) {
            lis.push_back(arr[current]);
            current = parent[current];
        }
        reverse(lis.begin(), lis.end());
        
        return {max_length, lis};
    }
    
    // Problem 4: Edit Distance (Levenshtein Distance)
    int editDistance(const string& str1, const string& str2) {
        int m = str1.length();
        int n = str2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        
        // Initialize base cases
        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;
        
        cout << "\nEdit Distance DP Table:" << endl;
        cout << "    ";
        for (int j = 0; j <= n; j++) {
            if (j == 0) cout << setw(4) << "ε";
            else cout << setw(4) << str2[j-1];
        }
        cout << endl;
        
        // Fill the table
        for (int i = 1; i <= m; i++) {
            cout << setw(4) << str1[i-1];
            for (int j = 1; j <= n; j++) {
                if (str1[i-1] == str2[j-1]) {
                    dp[i][j] = dp[i-1][j-1]; // No operation needed
                } else {
                    dp[i][j] = 1 + min({
                        dp[i-1][j],     // Deletion
                        dp[i][j-1],     // Insertion
                        dp[i-1][j-1]    // Substitution
                    });
                }
                cout << setw(4) << dp[i][j];
            }
            cout << endl;
        }
        
        return dp[m][n];
    }
    
    // Problem 5: Coin Change Problem
    pair<int, vector<int>> coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, INT_MAX);
        vector<int> parent(amount + 1, -1);
        
        dp[0] = 0;
        
        cout << "\nCoin Change DP Progress:" << endl;
        cout << "Amount | Min Coins | Last Coin Used" << endl;
        cout << "-------|-----------|----------------" << endl;
        
        for (int i = 1; i <= amount; i++) {
            for (int j = 0; j < coins.size(); j++) {
                if (coins[j] <= i && dp[i - coins[j]] != INT_MAX) {
                    if (dp[i - coins[j]] + 1 < dp[i]) {
                        dp[i] = dp[i - coins[j]] + 1;
                        parent[i] = coins[j];
                    }
                }
            }
            
            cout << setw(6) << i << " | ";
            if (dp[i] == INT_MAX) {
                cout << setw(9) << "∞" << " | " << setw(14) << "-" << endl;
            } else {
                cout << setw(9) << dp[i] << " | " << setw(14) << parent[i] << endl;
            }
        }
        
        // Reconstruct coin sequence
        vector<int> coins_used;
        int current = amount;
        while (current > 0 && parent[current] != -1) {
            coins_used.push_back(parent[current]);
            current -= parent[current];
        }
        
        return {dp[amount] == INT_MAX ? -1 : dp[amount], coins_used};
    }
    
    void resetFibonacciCalls() { fibonacci_calls = 0; }
    int getFibonacciCalls() { return fibonacci_calls; }
};

void printItemDetails(const vector<DynamicProgramming::Item>& items) {
    cout << "\nItem Details:" << endl;
    cout << "Item | Value | Weight | Ratio" << endl;
    cout << "-----|-------|--------|-------" << endl;
    for (int i = 0; i < items.size(); i++) {
        cout << setw(4) << i << " | " << setw(5) << items[i].value 
             << " | " << setw(6) << items[i].weight 
             << " | " << setw(5) << fixed << setprecision(2) << items[i].ratio << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    DynamicProgramming dp;
    
    int choice;
    while (true) {
        cout << "\n=== MAXIMUM VALUE SELECTOR (DYNAMIC PROGRAMMING) ===" << endl;
        cout << "1. 0/1 Knapsack Problem" << endl;
        cout << "2. Fibonacci Sequence Optimization" << endl;
        cout << "3. Longest Increasing Subsequence (LIS)" << endl;
        cout << "4. Edit Distance (String Similarity)" << endl;
        cout << "5. Coin Change Problem" << endl;
        cout << "6. Compare DP vs Naive Approaches" << endl;
        cout << "7. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int n, capacity;
                cout << "Masukkan jumlah item: ";
                cin >> n;
                cout << "Masukkan kapasitas knapsack: ";
                cin >> capacity;
                
                vector<DynamicProgramming::Item> items;
                cout << "Masukkan item (value weight):" << endl;
                for (int i = 0; i < n; i++) {
                    int value, weight;
                    cin >> value >> weight;
                    items.push_back(DynamicProgramming::Item(value, weight));
                }
                
                printItemDetails(items);
                
                cout << "\n=== KNAPSACK SOLUTIONS ===" << endl;
                
                // Tabulation approach (most efficient for display)
                auto [max_value, selected] = dp.knapsackTabulation(items, capacity);
                
                cout << "\nOptimal Solution:" << endl;
                cout << "Maximum Value: " << max_value << endl;
                cout << "Selected Items: ";
                int total_weight = 0;
                for (int idx : selected) {
                    cout << idx << " ";
                    total_weight += items[idx].weight;
                }
                cout << endl;
                cout << "Total Weight: " << total_weight << "/" << capacity << endl;
                
                cout << "\nSelected Item Details:" << endl;
                cout << "Item | Value | Weight" << endl;
                cout << "-----|-------|--------" << endl;
                for (int idx : selected) {
                    cout << setw(4) << idx << " | " << setw(5) << items[idx].value 
                         << " | " << setw(6) << items[idx].weight << endl;
                }
                break;
            }
            
            case 2: {
                int n;
                cout << "Masukkan nilai n untuk Fibonacci: ";
                cin >> n;
                
                if (n < 0) {
                    cout << "Fibonacci tidak didefinisikan untuk bilangan negatif!" << endl;
                    break;
                }
                
                cout << "\n=== FIBONACCI OPTIMIZATION COMPARISON ===" << endl;
                
                // Memoization approach
                vector<long long> memo(n + 1, -1);
                auto start_time = chrono::high_resolution_clock::now();
                long long result_memo = dp.fibonacciMemo(n, memo);
                auto end_time = chrono::high_resolution_clock::now();
                auto memo_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                cout << "Memoization result: " << result_memo 
                     << " (Time: " << memo_time.count() << " μs)" << endl;
                
                // Tabulation approach
                start_time = chrono::high_resolution_clock::now();
                long long result_tab = dp.fibonacciTabulation(n);
                end_time = chrono::high_resolution_clock::now();
                auto tab_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                cout << "Tabulation result: " << result_tab 
                     << " (Time: " << tab_time.count() << " μs)" << endl;
                
                // Space-optimized approach
                start_time = chrono::high_resolution_clock::now();
                long long result_opt = dp.fibonacciOptimized(n);
                end_time = chrono::high_resolution_clock::now();
                auto opt_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                cout << "Space-optimized result: " << result_opt 
                     << " (Time: " << opt_time.count() << " μs)" << endl;
                
                // Naive approach (only for small n)
                if (n <= 35) {
                    dp.resetFibonacciCalls();
                    start_time = chrono::high_resolution_clock::now();
                    long long result_naive = dp.fibonacciNaive(n);
                    end_time = chrono::high_resolution_clock::now();
                    auto naive_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                    
                    cout << "Naive recursion result: " << result_naive 
                         << " (Time: " << naive_time.count() << " μs, Calls: " 
                         << dp.getFibonacciCalls() << ")" << endl;
                }
                
                cout << "\nComplexity Analysis:" << endl;
                cout << "Naive recursion: O(2^n) time, O(n) space" << endl;
                cout << "Memoization: O(n) time, O(n) space" << endl;
                cout << "Tabulation: O(n) time, O(n) space" << endl;
                cout << "Space-optimized: O(n) time, O(1) space" << endl;
                break;
            }
            
            case 3: {
                int n;
                cout << "Masukkan panjang array: ";
                cin >> n;
                
                vector<int> arr(n);
                cout << "Masukkan elemen array: ";
                for (int i = 0; i < n; i++) {
                    cin >> arr[i];
                }
                
                cout << "\n=== LONGEST INCREASING SUBSEQUENCE ===" << endl;
                auto [length, lis] = dp.longestIncreasingSubsequence(arr);
                
                cout << "\nResults:" << endl;
                cout << "LIS Length: " << length << endl;
                cout << "LIS Sequence: ";
                for (int i = 0; i < lis.size(); i++) {
                    cout << lis[i];
                    if (i < lis.size() - 1) cout << " -> ";
                }
                cout << endl;
                break;
            }
            
            case 4: {
                string str1, str2;
                cout << "Masukkan string pertama: ";
                cin >> str1;
                cout << "Masukkan string kedua: ";
                cin >> str2;
                
                cout << "\n=== EDIT DISTANCE ANALYSIS ===" << endl;
                int distance = dp.editDistance(str1, str2);
                
                cout << "\nResults:" << endl;
                cout << "String 1: \"" << str1 << "\"" << endl;
                cout << "String 2: \"" << str2 << "\"" << endl;
                cout << "Edit Distance: " << distance << endl;
                
                double similarity = 1.0 - (double)distance / max(str1.length(), str2.length());
                cout << "Similarity: " << fixed << setprecision(2) 
                     << similarity * 100 << "%" << endl;
                break;
            }
            
            case 5: {
                int num_coins, amount;
                cout << "Masukkan jumlah jenis koin: ";
                cin >> num_coins;
                
                vector<int> coins(num_coins);
                cout << "Masukkan nilai koin: ";
                for (int i = 0; i < num_coins; i++) {
                    cin >> coins[i];
                }
                
                cout << "Masukkan jumlah target: ";
                cin >> amount;
                
                cout << "\n=== COIN CHANGE SOLUTION ===" << endl;
                auto [min_coins, coins_used] = dp.coinChange(coins, amount);
                
                cout << "\nResults:" << endl;
                if (min_coins == -1) {
                    cout << "Tidak mungkin membuat jumlah " << amount << endl;
                } else {
                    cout << "Minimum coins needed: " << min_coins << endl;
                    cout << "Coins used: ";
                    for (int i = 0; i < coins_used.size(); i++) {
                        cout << coins_used[i];
                        if (i < coins_used.size() - 1) cout << " + ";
                    }
                    cout << " = " << amount << endl;
                }
                break;
            }
            
            case 6: {
                cout << "\n=== ALGORITHM COMPARISON ===" << endl;
                cout << "Comparing DP vs Naive approaches..." << endl;
                
                // Fibonacci comparison
                int fib_n = 30;
                cout << "\nFibonacci(" << fib_n << ") comparison:" << endl;
                
                dp.resetFibonacciCalls();
                auto start = chrono::high_resolution_clock::now();
                long long naive_fib = dp.fibonacciNaive(fib_n);
                auto end = chrono::high_resolution_clock::now();
                auto naive_time = chrono::duration_cast<chrono::microseconds>(end - start);
                
                vector<long long> memo(fib_n + 1, -1);
                start = chrono::high_resolution_clock::now();
                long long dp_fib = dp.fibonacciMemo(fib_n, memo);
                end = chrono::high_resolution_clock::now();
                auto dp_time = chrono::duration_cast<chrono::microseconds>(end - start);
                
                cout << "Naive: " << naive_time.count() << " μs (" 
                     << dp.getFibonacciCalls() << " calls)" << endl;
                cout << "DP:    " << dp_time.count() << " μs" << endl;
                cout << "Speedup: " << (double)naive_time.count() / dp_time.count() 
                     << "x faster" << endl;
                
                cout << "\nKey DP Principles:" << endl;
                cout << "1. Overlapping Subproblems: Same subproblems solved multiple times" << endl;
                cout << "2. Optimal Substructure: Optimal solution contains optimal subsolutions" << endl;
                cout << "3. Memoization: Top-down approach with caching" << endl;
                cout << "4. Tabulation: Bottom-up approach building solution iteratively" << endl;
                break;
            }
            
            case 7:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}