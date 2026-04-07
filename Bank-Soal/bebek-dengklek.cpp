#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>

using namespace std;

class BebekSolver {
private:
    int N;
    vector<int> bebek;  // array nilai bebek
    
    // Untuk game theory approach
    vector<vector<int>> dp_max;  // dp[i][j] = maximum score difference
    vector<vector<int>> dp_min;  // dp[i][j] = minimum score difference
    
public:
    void demonstrateApproaches() {
        cout << "🦆 BEBEK PAK DENGKLEK DAN BU DENGKLEK SOLVER 🦆" << endl;
        cout << "===============================================" << endl;
        cout << "\n🧠 POSSIBLE PROBLEM PATTERNS:" << endl;
        cout << "1. 🎯 Game Theory: Optimal play strategy" << endl;
        cout << "2. 📊 Array Partitioning: Fair division" << endl;
        cout << "3. 🔄 Dynamic Programming: Optimization" << endl;
        cout << "4. 🏃 Greedy Strategy: Local optimal choices" << endl;
        cout << "\nMari kita explore berbagai approaches! 🚀" << endl;
    }
    
    void input() {
        cout << "\n=== INPUT BEBEK PROBLEM ===" << endl;
        cout << "Masukkan N (jumlah bebek): ";
        cin >> N;
        
        bebek.resize(N);
        cout << "Masukkan " << N << " nilai bebek: ";
        for (int i = 0; i < N; i++) {
            cin >> bebek[i];
        }
        
        // Display input
        cout << "\nBebek values: [";
        for (int i = 0; i < N; i++) {
            cout << bebek[i];
            if (i < N-1) cout << ", ";
        }
        cout << "]" << endl;
    }
    
    // Approach 1: Game Theory - Optimal Play
    int gameTheoryOptimal(int left, int right, bool pakDengklek) {
        // Base case
        if (left > right) return 0;
        if (left == right) {
            return pakDengklek ? bebek[left] : -bebek[left];
        }
        
        if (pakDengklek) {
            // Pak Dengklek turn - maximize score
            int takeLeft = bebek[left] + gameTheoryOptimal(left + 1, right, false);
            int takeRight = bebek[right] + gameTheoryOptimal(left, right - 1, false);
            return max(takeLeft, takeRight);
        } else {
            // Bu Dengklek turn - minimize Pak Dengklek's score
            int takeLeft = -bebek[left] + gameTheoryOptimal(left + 1, right, true);
            int takeRight = -bebek[right] + gameTheoryOptimal(left, right - 1, true);
            return min(takeLeft, takeRight);
        }
    }
    
    // Approach 2: Array Partitioning - Fair Division
    pair<int, int> fairPartitioning() {
        int totalSum = 0;
        for (int val : bebek) totalSum += val;
        
        // DP for subset sum closest to total/2
        int target = totalSum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;
        
        for (int val : bebek) {
            for (int j = target; j >= val; j--) {
                dp[j] = dp[j] || dp[j - val];
            }
        }
        
        // Find closest sum to target
        int closestSum = 0;
        for (int i = target; i >= 0; i--) {
            if (dp[i]) {
                closestSum = i;
                break;
            }
        }
        
        int pakDengklekSum = closestSum;
        int buDengklekSum = totalSum - closestSum;
        
        return {pakDengklekSum, buDengklekSum};
    }
    
    // Approach 3: Dynamic Programming - Maximum Subarray Difference
    int dpMaxDifference() {
        if (N == 0) return 0;
        if (N == 1) return bebek[0];
        
        // dp[i] = maximum score difference ending at position i
        vector<int> dp(N);
        dp[0] = bebek[0];
        
        int maxDiff = dp[0];
        
        for (int i = 1; i < N; i++) {
            // Either start new sequence or extend previous
            dp[i] = max(bebek[i], dp[i-1] + bebek[i]);
            maxDiff = max(maxDiff, dp[i]);
        }
        
        return maxDiff;
    }
    
    // Approach 4: Greedy Strategy - Alternating Picks
    pair<vector<int>, vector<int>> greedyAlternating() {
        vector<pair<int, int>> indexed_bebek;
        for (int i = 0; i < N; i++) {
            indexed_bebek.push_back({bebek[i], i});
        }
        
        // Sort by value descending
        sort(indexed_bebek.begin(), indexed_bebek.end(), greater<pair<int, int>>());
        
        vector<int> pakDengklek, buDengklek;
        
        for (int i = 0; i < N; i++) {
            if (i % 2 == 0) {
                pakDengklek.push_back(indexed_bebek[i].first);
            } else {
                buDengklek.push_back(indexed_bebek[i].first);
            }
        }
        
        return {pakDengklek, buDengklek};
    }
    
    // Approach 5: Two Pointer Technique
    pair<int, int> twoPointerOptimal() {
        int left = 0, right = N - 1;
        int pakScore = 0, buScore = 0;
        bool pakTurn = true;
        
        while (left <= right) {
            if (bebek[left] >= bebek[right]) {
                if (pakTurn) {
                    pakScore += bebek[left];
                } else {
                    buScore += bebek[left];
                }
                left++;
            } else {
                if (pakTurn) {
                    pakScore += bebek[right];
                } else {
                    buScore += bebek[right];
                }
                right--;
            }
            pakTurn = !pakTurn;
        }
        
        return {pakScore, buScore};
    }
    
    void solve() {
        cout << "\n🦆 === SOLVING WITH MULTIPLE APPROACHES === 🦆" << endl;
        
        // Approach 1: Game Theory
        cout << "\n🎲 APPROACH 1: Game Theory Optimal Play" << endl;
        int gameResult = gameTheoryOptimal(0, N - 1, true);
        cout << "Optimal score difference (Pak - Bu): " << gameResult << endl;
        
        // Approach 2: Fair Partitioning
        cout << "\n⚖️ APPROACH 2: Fair Array Partitioning" << endl;
        auto fairResult = fairPartitioning();
        cout << "Pak Dengklek sum: " << fairResult.first << endl;
        cout << "Bu Dengklek sum: " << fairResult.second << endl;
        cout << "Difference: " << abs(fairResult.first - fairResult.second) << endl;
        
        // Approach 3: DP Maximum Subarray
        cout << "\n📈 APPROACH 3: DP Maximum Difference" << endl;
        int dpResult = dpMaxDifference();
        cout << "Maximum subarray sum: " << dpResult << endl;
        
        // Approach 4: Greedy Alternating
        cout << "\n🏃 APPROACH 4: Greedy Alternating Picks" << endl;
        auto greedyResult = greedyAlternating();
        int greedyPakSum = 0, greedyBuSum = 0;
        for (int val : greedyResult.first) greedyPakSum += val;
        for (int val : greedyResult.second) greedyBuSum += val;
        cout << "Pak Dengklek (greedy): " << greedyPakSum << endl;
        cout << "Bu Dengklek (greedy): " << greedyBuSum << endl;
        cout << "Difference: " << greedyPakSum - greedyBuSum << endl;
        
        // Approach 5: Two Pointer
        cout << "\n👈👉 APPROACH 5: Two Pointer Strategy" << endl;
        auto twoPointerResult = twoPointerOptimal();
        cout << "Pak Dengklek (two-pointer): " << twoPointerResult.first << endl;
        cout << "Bu Dengklek (two-pointer): " << twoPointerResult.second << endl;
        cout << "Difference: " << twoPointerResult.first - twoPointerResult.second << endl;
        
        // Summary
        cout << "\n📊 === APPROACH COMPARISON ===" << endl;
        cout << "Game Theory result: " << gameResult << endl;
        cout << "Fair partition diff: " << abs(fairResult.first - fairResult.second) << endl;
        cout << "DP max subarray: " << dpResult << endl;
        cout << "Greedy difference: " << greedyPakSum - greedyBuSum << endl;
        cout << "Two-pointer diff: " << twoPointerResult.first - twoPointerResult.second << endl;
    }
    
    void explainComplexity() {
        cout << "\n⚡ === COMPLEXITY ANALYSIS === ⚡" << endl;
        cout << "🎲 Game Theory: O(2^N) → O(N²) with memoization" << endl;
        cout << "⚖️ Fair Partition: O(N × Sum) dynamic programming" << endl;
        cout << "📈 DP Max Subarray: O(N) linear scan" << endl;
        cout << "🏃 Greedy Alternating: O(N log N) sorting" << endl;
        cout << "👈👉 Two Pointer: O(N) linear scan" << endl;
        cout << "\n🎯 Choose approach based on problem constraints!" << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    BebekSolver solver;
    
    solver.demonstrateApproaches();
    solver.input();
    solver.solve();
    solver.explainComplexity();
    
    return 0;
}