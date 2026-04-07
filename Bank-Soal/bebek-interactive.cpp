#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>
#include <map>

using namespace std;

class BebekInteractiveSolver {
private:
    int N;
    vector<int> bebek;
    map<pair<pair<int,int>, bool>, int> memo;  // Memoization for game theory
    
public:
    void explainProblem() {
        cout << "🦆 === BEBEK PAK DENGKLEK DAN BU DENGKLEK === 🦆" << endl;
        cout << "=============================================" << endl;
        cout << "\n📖 PROBLEM UNDERSTANDING:" << endl;
        cout << "Pak Dengklek dan Bu Dengklek punya N bebek dengan nilai tertentu." << endl;
        cout << "Mereka bermain secara bergantian mengambil bebek." << endl;
        cout << "Goal: Maksimalkan selisih score antara Pak dan Bu Dengklek!" << endl;
        cout << "\n🎯 DIFFERENT INTERPRETATIONS:" << endl;
        cout << "1. Game Theory: Optimal alternating picks" << endl;
        cout << "2. Partition: Bagi bebek jadi 2 grup fair" << endl;
        cout << "3. Subarray: Cari subarray dengan sum maksimum" << endl;
        cout << "4. Greedy: Ambil bebek terbesar dulu" << endl;
        cout << "5. Two-pointer: Pilih dari ujung array" << endl;
    }
    
    void input() {
        cout << "\n=== INPUT SECTION ===" << endl;
        cout << "Masukkan N (jumlah bebek): ";
        cin >> N;
        
        bebek.resize(N);
        cout << "Masukkan " << N << " nilai bebek: ";
        for (int i = 0; i < N; i++) {
            cin >> bebek[i];
        }
        
        cout << "\n🦆 Bebek lineup: ";
        for (int i = 0; i < N; i++) {
            cout << "[" << i << ":" << bebek[i] << "] ";
        }
        cout << endl;
    }
    
    // DETAILED GAME THEORY APPROACH
    int gameTheoryWithSteps(int left, int right, bool pakTurn, int depth = 0) {
        string indent(depth * 2, ' ');
        cout << indent << "🎲 Turn: " << (pakTurn ? "Pak" : "Bu") 
             << ", Range: [" << left << ".." << right << "]" << endl;
        
        // Base cases
        if (left > right) {
            cout << indent << "❌ No bebek left, return 0" << endl;
            return 0;
        }
        
        if (left == right) {
            int result = pakTurn ? bebek[left] : -bebek[left];
            cout << indent << "🦆 Last bebek[" << left << "]=" << bebek[left] 
                 << ", result=" << result << endl;
            return result;
        }
        
        // Memoization check
        auto key = make_pair(make_pair(left, right), pakTurn);
        if (memo.find(key) != memo.end()) {
            cout << indent << "💾 Memoized result: " << memo[key] << endl;
            return memo[key];
        }
        
        int result;
        if (pakTurn) {
            // Pak's turn - maximize
            cout << indent << "🎯 Pak choosing between:" << endl;
            cout << indent << "   Left: bebek[" << left << "]=" << bebek[left] << endl;
            cout << indent << "   Right: bebek[" << right << "]=" << bebek[right] << endl;
            
            int takeLeft = bebek[left] + gameTheoryWithSteps(left + 1, right, false, depth + 1);
            int takeRight = bebek[right] + gameTheoryWithSteps(left, right - 1, false, depth + 1);
            
            result = max(takeLeft, takeRight);
            cout << indent << "✅ Pak chooses " 
                 << (takeLeft >= takeRight ? "LEFT" : "RIGHT") 
                 << " with result=" << result << endl;
        } else {
            // Bu's turn - minimize Pak's advantage
            cout << indent << "🎯 Bu choosing between:" << endl;
            cout << indent << "   Left: bebek[" << left << "]=" << bebek[left] << endl;
            cout << indent << "   Right: bebek[" << right << "]=" << bebek[right] << endl;
            
            int takeLeft = -bebek[left] + gameTheoryWithSteps(left + 1, right, true, depth + 1);
            int takeRight = -bebek[right] + gameTheoryWithSteps(left, right - 1, true, depth + 1);
            
            result = min(takeLeft, takeRight);
            cout << indent << "✅ Bu chooses " 
                 << (takeLeft <= takeRight ? "LEFT" : "RIGHT") 
                 << " with result=" << result << endl;
        }
        
        memo[key] = result;
        return result;
    }
    
    // STEP-BY-STEP TWO POINTER
    void twoPointerWithVisualization() {
        cout << "\n👈👉 === TWO POINTER VISUALIZATION ===" << endl;
        
        int left = 0, right = N - 1;
        int pakScore = 0, buScore = 0;
        bool pakTurn = true;
        vector<string> moves;
        
        while (left <= right) {
            cout << "\nStep " << moves.size() + 1 << ":" << endl;
            cout << "Current array: ";
            for (int i = left; i <= right; i++) {
                cout << bebek[i] << " ";
            }
            cout << endl;
            
            cout << "Turn: " << (pakTurn ? "Pak Dengklek" : "Bu Dengklek") << endl;
            cout << "Options: Left=" << bebek[left] << ", Right=" << bebek[right] << endl;
            
            string choice;
            int chosen_value;
            
            if (bebek[left] >= bebek[right]) {
                choice = "LEFT";
                chosen_value = bebek[left];
                left++;
            } else {
                choice = "RIGHT";
                chosen_value = bebek[right];
                right--;
            }
            
            if (pakTurn) {
                pakScore += chosen_value;
                cout << "🎯 Pak chooses " << choice << " (value=" << chosen_value 
                     << "), Pak score: " << pakScore << endl;
            } else {
                buScore += chosen_value;
                cout << "🎯 Bu chooses " << choice << " (value=" << chosen_value 
                     << "), Bu score: " << buScore << endl;
            }
            
            pakTurn = !pakTurn;
            string move_description = string(pakTurn ? "Bu" : "Pak") + " took " + choice + "(" + to_string(chosen_value) + ")";
            moves.push_back(move_description);
        }
        
        cout << "\n📊 FINAL RESULTS:" << endl;
        cout << "Pak Dengklek total: " << pakScore << endl;
        cout << "Bu Dengklek total: " << buScore << endl;
        cout << "Difference (Pak - Bu): " << pakScore - buScore << endl;
    }
    
    // GREEDY WITH EXPLANATION
    void greedyWithExplanation() {
        cout << "\n🏃 === GREEDY STRATEGY EXPLANATION ===" << endl;
        
        vector<pair<int, int>> indexed_bebek;
        for (int i = 0; i < N; i++) {
            indexed_bebek.push_back({bebek[i], i});
        }
        
        cout << "Original bebek: ";
        for (auto& p : indexed_bebek) {
            cout << p.first << " ";
        }
        cout << endl;
        
        sort(indexed_bebek.begin(), indexed_bebek.end(), greater<pair<int, int>>());
        
        cout << "Sorted by value: ";
        for (auto& p : indexed_bebek) {
            cout << p.first << " ";
        }
        cout << endl;
        
        vector<int> pakPicks, buPicks;
        int pakSum = 0, buSum = 0;
        
        cout << "\nPicking process:" << endl;
        for (int i = 0; i < N; i++) {
            if (i % 2 == 0) {
                pakPicks.push_back(indexed_bebek[i].first);
                pakSum += indexed_bebek[i].first;
                cout << "Turn " << i+1 << ": Pak picks " << indexed_bebek[i].first 
                     << " (Pak total: " << pakSum << ")" << endl;
            } else {
                buPicks.push_back(indexed_bebek[i].first);
                buSum += indexed_bebek[i].first;
                cout << "Turn " << i+1 << ": Bu picks " << indexed_bebek[i].first 
                     << " (Bu total: " << buSum << ")" << endl;
            }
        }
        
        cout << "\n📊 Greedy Results:" << endl;
        cout << "Pak's bebek: ";
        for (int val : pakPicks) cout << val << " ";
        cout << " (sum=" << pakSum << ")" << endl;
        cout << "Bu's bebek: ";
        for (int val : buPicks) cout << val << " ";
        cout << " (sum=" << buSum << ")" << endl;
        cout << "Difference: " << pakSum - buSum << endl;
    }
    
    void interactiveSolve() {
        cout << "\n🎮 === INTERACTIVE PROBLEM SOLVING ===" << endl;
        
        int choice;
        do {
            cout << "\nPilih approach untuk dijalankan:" << endl;
            cout << "1. 🎲 Game Theory (dengan step-by-step)" << endl;
            cout << "2. 👈👉 Two Pointer (dengan visualisasi)" << endl;
            cout << "3. 🏃 Greedy Strategy (dengan penjelasan)" << endl;
            cout << "4. 📊 Compare all approaches" << endl;
            cout << "0. Exit" << endl;
            cout << "Pilihan: ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                    cout << "\n🎲 === GAME THEORY STEP-BY-STEP ===" << endl;
                    memo.clear();
                    gameTheoryWithSteps(0, N-1, true);
                    break;
                    
                case 2:
                    twoPointerWithVisualization();
                    break;
                    
                case 3:
                    greedyWithExplanation();
                    break;
                    
                case 4:
                    compareAllApproaches();
                    break;
                    
                case 0:
                    cout << "Thanks for learning! 🦆" << endl;
                    break;
                    
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 0);
    }
    
    void compareAllApproaches() {
        cout << "\n📊 === COMPREHENSIVE COMPARISON ===" << endl;
        
        // Game Theory
        memo.clear();
        int gameResult = gameTheoryOptimal(0, N-1, true);
        
        // Two Pointer
        auto twoPointerResult = twoPointerOptimal();
        
        // Greedy
        auto greedyResult = greedyAlternating();
        int greedyDiff = 0;
        for (int val : greedyResult.first) greedyDiff += val;
        for (int val : greedyResult.second) greedyDiff -= val;
        
        cout << "\n🎯 RESULTS SUMMARY:" << endl;
        cout << "┌─────────────────┬──────────┬─────────────────────┐" << endl;
        cout << "│ Approach        │ Result   │ Time Complexity     │" << endl;
        cout << "├─────────────────┼──────────┼─────────────────────┤" << endl;
        cout << "│ Game Theory     │ " << setw(8) << gameResult << " │ O(N²) memoized      │" << endl;
        cout << "│ Two Pointer     │ " << setw(8) << twoPointerResult.first - twoPointerResult.second << " │ O(N) linear         │" << endl;
        cout << "│ Greedy          │ " << setw(8) << greedyDiff << " │ O(N log N) sort     │" << endl;
        cout << "└─────────────────┴──────────┴─────────────────────┘" << endl;
        
        cout << "\n💡 INSIGHTS:" << endl;
        cout << "• Game Theory gives OPTIMAL result for turn-based game" << endl;
        cout << "• Two Pointer is fastest but may not be optimal" << endl;
        cout << "• Greedy works well when larger values preferred" << endl;
        cout << "• Choice depends on specific problem constraints!" << endl;
    }
    
private:
    int gameTheoryOptimal(int left, int right, bool pakTurn) {
        if (left > right) return 0;
        if (left == right) return pakTurn ? bebek[left] : -bebek[left];
        
        auto key = make_pair(make_pair(left, right), pakTurn);
        if (memo.find(key) != memo.end()) return memo[key];
        
        int result;
        if (pakTurn) {
            int takeLeft = bebek[left] + gameTheoryOptimal(left + 1, right, false);
            int takeRight = bebek[right] + gameTheoryOptimal(left, right - 1, false);
            result = max(takeLeft, takeRight);
        } else {
            int takeLeft = -bebek[left] + gameTheoryOptimal(left + 1, right, true);
            int takeRight = -bebek[right] + gameTheoryOptimal(left, right - 1, true);
            result = min(takeLeft, takeRight);
        }
        
        return memo[key] = result;
    }
    
    pair<int, int> twoPointerOptimal() {
        int left = 0, right = N - 1;
        int pakScore = 0, buScore = 0;
        bool pakTurn = true;
        
        while (left <= right) {
            if (bebek[left] >= bebek[right]) {
                if (pakTurn) pakScore += bebek[left];
                else buScore += bebek[left];
                left++;
            } else {
                if (pakTurn) pakScore += bebek[right];
                else buScore += bebek[right];
                right--;
            }
            pakTurn = !pakTurn;
        }
        
        return {pakScore, buScore};
    }
    
    pair<vector<int>, vector<int>> greedyAlternating() {
        vector<pair<int, int>> indexed_bebek;
        for (int i = 0; i < N; i++) {
            indexed_bebek.push_back({bebek[i], i});
        }
        sort(indexed_bebek.begin(), indexed_bebek.end(), greater<pair<int, int>>());
        
        vector<int> pakPicks, buPicks;
        for (int i = 0; i < N; i++) {
            if (i % 2 == 0) pakPicks.push_back(indexed_bebek[i].first);
            else buPicks.push_back(indexed_bebek[i].first);
        }
        
        return {pakPicks, buPicks};
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    BebekInteractiveSolver solver;
    
    solver.explainProblem();
    solver.input();
    solver.interactiveSolve();
    
    return 0;
}