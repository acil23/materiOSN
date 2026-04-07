# 🚀 BAB 5: ALGORITMA LANJUT

> **"Advanced algorithms adalah jantung dari competitive programming - menguasai algoritma kompleks membuka pintu menuju OSN tingkat nasional"**

## 🎯 **Tujuan Pembelajaran**

Setelah menyelesaikan bab ini, siswa mampu:
1. **Graph Algorithm Mastery**: BFS, DFS, shortest path algorithms (Dijkstra, Floyd-Warshall)
2. **Dynamic Programming**: Memoization, tabulation, optimization problems
3. **Greedy Algorithms**: Activity selection, fractional knapsack, Huffman coding
4. **Divide & Conquer**: Merge sort, quick sort, binary search variants
5. **Number Theory**: GCD/LCM, prime algorithms, modular arithmetic
6. **Advanced Data Structures**: Stack, queue, priority queue applications
7. **Computational Complexity**: Time/space analysis, optimization strategies
8. **OSN Problem Solving**: Pattern recognition dan algorithmic thinking

---

## 🌐 **SUBBAB 5.1: GRAPH ALGORITHMS**

### **5.1.1 Graph Representation**

Graph adalah struktur data yang terdiri dari **vertices (nodes)** dan **edges** yang menghubungkan vertices tersebut:

```cpp
#include <bits/stdc++.h>
using namespace std;

// ADJACENCY LIST REPRESENTATION (Recommended)
class Graph {
private:
    int vertices;
    vector<vector<int>> adj;
    bool isDirected;
    
public:
    Graph(int v, bool directed = false) : vertices(v), isDirected(directed) {
        adj.resize(v);
    }
    
    void addEdge(int u, int v, int weight = 1) {
        adj[u].push_back(v);
        if (!isDirected) {
            adj[v].push_back(u);  // Undirected graph
        }
    }
    
    void printGraph() {
        for (int i = 0; i < vertices; i++) {
            cout << "Vertex " << i << ": ";
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
            cout << endl;
        }
    }
    
    vector<vector<int>>& getAdjList() { return adj; }
    int getVertices() { return vertices; }
};

// ADJACENCY MATRIX REPRESENTATION (for dense graphs)
class GraphMatrix {
private:
    int vertices;
    vector<vector<int>> matrix;
    
public:
    GraphMatrix(int v) : vertices(v) {
        matrix.assign(v, vector<int>(v, 0));
    }
    
    void addEdge(int u, int v, int weight = 1) {
        matrix[u][v] = weight;
        // For undirected: matrix[v][u] = weight;
    }
    
    void printMatrix() {
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << setw(3) << matrix[i][j];
            }
            cout << endl;
        }
    }
};
```

### **5.1.2 Breadth-First Search (BFS)**

BFS mengeksplorasi graph **level by level** menggunakan queue:

```cpp
class BFS {
public:
    // Basic BFS traversal
    static vector<int> bfsTraversal(Graph& g, int start) {
        vector<bool> visited(g.getVertices(), false);
        vector<int> result;
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            result.push_back(current);
            
            for (int neighbor : g.getAdjList()[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        
        return result;
    }
    
    // Shortest path dalam unweighted graph
    static vector<int> shortestPath(Graph& g, int start, int target) {
        vector<bool> visited(g.getVertices(), false);
        vector<int> parent(g.getVertices(), -1);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            
            if (current == target) {
                // Reconstruct path
                vector<int> path;
                int node = target;
                while (node != -1) {
                    path.push_back(node);
                    node = parent[node];
                }
                reverse(path.begin(), path.end());
                return path;
            }
            
            for (int neighbor : g.getAdjList()[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = current;
                    q.push(neighbor);
                }
            }
        }
        
        return {}; // No path found
    }
    
    // Level-order processing
    static vector<vector<int>> bfsLevels(Graph& g, int start) {
        vector<vector<int>> levels;
        vector<bool> visited(g.getVertices(), false);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int level_size = q.size();
            vector<int> current_level;
            
            for (int i = 0; i < level_size; i++) {
                int current = q.front();
                q.pop();
                current_level.push_back(current);
                
                for (int neighbor : g.getAdjList()[current]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
            
            levels.push_back(current_level);
        }
        
        return levels;
    }
};
```

### **5.1.3 Depth-First Search (DFS)**

DFS mengeksplorasi graph **as deep as possible** sebelum backtracking:

```cpp
class DFS {
public:
    // Recursive DFS traversal
    static void dfsRecursive(Graph& g, int start, vector<bool>& visited, vector<int>& result) {
        visited[start] = true;
        result.push_back(start);
        
        for (int neighbor : g.getAdjList()[start]) {
            if (!visited[neighbor]) {
                dfsRecursive(g, neighbor, visited, result);
            }
        }
    }
    
    static vector<int> dfsTraversal(Graph& g, int start) {
        vector<bool> visited(g.getVertices(), false);
        vector<int> result;
        dfsRecursive(g, start, visited, result);
        return result;
    }
    
    // Iterative DFS using stack
    static vector<int> dfsIterative(Graph& g, int start) {
        vector<bool> visited(g.getVertices(), false);
        vector<int> result;
        stack<int> s;
        
        s.push(start);
        
        while (!s.empty()) {
            int current = s.top();
            s.pop();
            
            if (!visited[current]) {
                visited[current] = true;
                result.push_back(current);
                
                // Add neighbors to stack (reverse order for correct traversal)
                auto& neighbors = g.getAdjList()[current];
                for (auto it = neighbors.rbegin(); it != neighbors.rend(); it++) {
                    if (!visited[*it]) {
                        s.push(*it);
                    }
                }
            }
        }
        
        return result;
    }
    
    // Detect cycle dalam undirected graph
    static bool hasCycleUndirected(Graph& g) {
        vector<bool> visited(g.getVertices(), false);
        
        for (int i = 0; i < g.getVertices(); i++) {
            if (!visited[i]) {
                if (dfsHasCycle(g, i, -1, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
    
private:
    static bool dfsHasCycle(Graph& g, int current, int parent, vector<bool>& visited) {
        visited[current] = true;
        
        for (int neighbor : g.getAdjList()[current]) {
            if (!visited[neighbor]) {
                if (dfsHasCycle(g, neighbor, current, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                return true; // Back edge found = cycle
            }
        }
        return false;
    }
};
```

### **5.1.4 Dijkstra's Shortest Path Algorithm**

Untuk **weighted graphs**, mencari shortest path dari satu source ke semua vertices:

```cpp
class Dijkstra {
public:
    struct Edge {
        int destination, weight;
        Edge(int dest, int w) : destination(dest), weight(w) {}
    };
    
    static pair<vector<int>, vector<int>> shortestPath(
        vector<vector<Edge>>& graph, int source) {
        
        int n = graph.size();
        vector<int> distance(n, INT_MAX);
        vector<int> parent(n, -1);
        
        // Priority queue: {distance, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        distance[source] = 0;
        pq.push({0, source});
        
        while (!pq.empty()) {
            int current_dist = pq.top().first;
            int current_vertex = pq.top().second;
            pq.pop();
            
            // Skip if we've already found a better path
            if (current_dist > distance[current_vertex]) continue;
            
            // Explore neighbors
            for (const Edge& edge : graph[current_vertex]) {
                int neighbor = edge.destination;
                int weight = edge.weight;
                int new_distance = distance[current_vertex] + weight;
                
                if (new_distance < distance[neighbor]) {
                    distance[neighbor] = new_distance;
                    parent[neighbor] = current_vertex;
                    pq.push({new_distance, neighbor});
                }
            }
        }
        
        return {distance, parent};
    }
    
    static vector<int> reconstructPath(const vector<int>& parent, int source, int target) {
        if (parent[target] == -1 && source != target) {
            return {}; // No path exists
        }
        
        vector<int> path;
        int current = target;
        
        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }
        
        reverse(path.begin(), path.end());
        return path;
    }
};
```

---

## 🧮 **SUBBAB 5.2: DYNAMIC PROGRAMMING**

### **5.2.1 Konsep Dasar DP**

Dynamic Programming memecah masalah kompleks menjadi **subproblems** yang overlap dan menyimpan hasilnya:

```cpp
// FIBONACCI - Classic DP Example
class FibonacciDP {
public:
    // Naive recursive (exponential time)
    static long long fibRecursive(int n) {
        if (n <= 1) return n;
        return fibRecursive(n-1) + fibRecursive(n-2);
    }
    
    // Memoization (top-down DP)
    static long long fibMemo(int n, vector<long long>& memo) {
        if (n <= 1) return n;
        if (memo[n] != -1) return memo[n];
        
        memo[n] = fibMemo(n-1, memo) + fibMemo(n-2, memo);
        return memo[n];
    }
    
    static long long fibonacciMemo(int n) {
        vector<long long> memo(n+1, -1);
        return fibMemo(n, memo);
    }
    
    // Tabulation (bottom-up DP)
    static long long fibonacciTab(int n) {
        if (n <= 1) return n;
        
        vector<long long> dp(n+1);
        dp[0] = 0;
        dp[1] = 1;
        
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i-1] + dp[i-2];
        }
        
        return dp[n];
    }
    
    // Space optimized (O(1) space)
    static long long fibonacciOptimal(int n) {
        if (n <= 1) return n;
        
        long long prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            long long current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
};
```

### **5.2.2 0/1 Knapsack Problem**

Classic optimization problem dengan **choice** pada setiap item:

```cpp
class Knapsack01 {
public:
    struct Item {
        int weight, value;
        Item(int w, int v) : weight(w), value(v) {}
    };
    
    // Memoization approach
    static int knapsackMemo(vector<Item>& items, int capacity, int index, 
                           vector<vector<int>>& memo) {
        // Base case
        if (index >= items.size() || capacity <= 0) {
            return 0;
        }
        
        // Check memo
        if (memo[index][capacity] != -1) {
            return memo[index][capacity];
        }
        
        int exclude = knapsackMemo(items, capacity, index + 1, memo);
        int include = 0;
        
        if (items[index].weight <= capacity) {
            include = items[index].value + 
                     knapsackMemo(items, capacity - items[index].weight, index + 1, memo);
        }
        
        memo[index][capacity] = max(include, exclude);
        return memo[index][capacity];
    }
    
    // Tabulation approach
    static int knapsackTab(vector<Item>& items, int capacity) {
        int n = items.size();
        vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
        
        // Build table dp[][] in bottom-up manner
        for (int i = 1; i <= n; i++) {
            for (int w = 1; w <= capacity; w++) {
                // Don't include current item
                dp[i][w] = dp[i-1][w];
                
                // Include current item if possible
                if (items[i-1].weight <= w) {
                    int include_value = items[i-1].value + dp[i-1][w - items[i-1].weight];
                    dp[i][w] = max(dp[i][w], include_value);
                }
            }
        }
        
        return dp[n][capacity];
    }
    
    // Space optimized (1D array)
    static int knapsackOptimized(vector<Item>& items, int capacity) {
        vector<int> dp(capacity + 1, 0);
        
        for (const Item& item : items) {
            // Traverse backwards to avoid using updated values
            for (int w = capacity; w >= item.weight; w--) {
                dp[w] = max(dp[w], dp[w - item.weight] + item.value);
            }
        }
        
        return dp[capacity];
    }
    
    // Backtrack to find actual items selected
    static pair<int, vector<int>> knapsackWithItems(vector<Item>& items, int capacity) {
        int n = items.size();
        vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
        
        // Fill DP table
        for (int i = 1; i <= n; i++) {
            for (int w = 1; w <= capacity; w++) {
                dp[i][w] = dp[i-1][w];
                if (items[i-1].weight <= w) {
                    dp[i][w] = max(dp[i][w], items[i-1].value + dp[i-1][w - items[i-1].weight]);
                }
            }
        }
        
        // Backtrack to find items
        vector<int> selected_items;
        int w = capacity;
        for (int i = n; i > 0 && dp[i][w] > 0; i--) {
            if (dp[i][w] != dp[i-1][w]) {
                selected_items.push_back(i-1); // Item index
                w -= items[i-1].weight;
            }
        }
        
        reverse(selected_items.begin(), selected_items.end());
        return {dp[n][capacity], selected_items};
    }
};
```

### **5.2.3 Longest Common Subsequence (LCS)**

Finding longest subsequence common to two sequences:

```cpp
class LCS {
public:
    // Basic LCS length
    static int lcsLength(const string& s1, const string& s2) {
        int m = s1.length(), n = s2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        return dp[m][n];
    }
    
    // LCS with actual subsequence
    static pair<int, string> lcsWithString(const string& s1, const string& s2) {
        int m = s1.length(), n = s2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        // Backtrack to find LCS
        string lcs = "";
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (s1[i-1] == s2[j-1]) {
                lcs = s1[i-1] + lcs;
                i--; j--;
            } else if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else {
                j--;
            }
        }
        
        return {dp[m][n], lcs};
    }
    
    // Space optimized LCS (only length)
    static int lcsOptimized(const string& s1, const string& s2) {
        int m = s1.length(), n = s2.length();
        vector<int> prev(n + 1, 0), curr(n + 1, 0);
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i-1] == s2[j-1]) {
                    curr[j] = prev[j-1] + 1;
                } else {
                    curr[j] = max(prev[j], curr[j-1]);
                }
            }
            prev = curr;
        }
        
        return curr[n];
    }
};
```

---

## 🎯 **SUBBAB 5.3: GREEDY ALGORITHMS**

### **5.3.1 Activity Selection Problem**

Memilih maximum number of non-overlapping activities:

```cpp
class GreedyAlgorithms {
public:
    struct Activity {
        int start, finish, index;
        Activity(int s, int f, int idx) : start(s), finish(f), index(idx) {}
    };
    
    // Activity Selection - select maximum activities
    static vector<int> activitySelection(vector<Activity>& activities) {
        // Sort by finish time
        sort(activities.begin(), activities.end(), 
             [](const Activity& a, const Activity& b) {
                 return a.finish < b.finish;
             });
        
        vector<int> selected;
        if (activities.empty()) return selected;
        
        selected.push_back(activities[0].index);
        int last_finish = activities[0].finish;
        
        for (int i = 1; i < activities.size(); i++) {
            if (activities[i].start >= last_finish) {
                selected.push_back(activities[i].index);
                last_finish = activities[i].finish;
            }
        }
        
        return selected;
    }
    
    // Fractional Knapsack
    struct FractionalItem {
        int weight, value;
        double ratio;
        int index;
        
        FractionalItem(int w, int v, int idx) : weight(w), value(v), index(idx) {
            ratio = (double)v / w;
        }
    };
    
    static pair<double, vector<pair<int, double>>> fractionalKnapsack(
        vector<FractionalItem>& items, int capacity) {
        
        // Sort by value-to-weight ratio (descending)
        sort(items.begin(), items.end(), 
             [](const FractionalItem& a, const FractionalItem& b) {
                 return a.ratio > b.ratio;
             });
        
        double total_value = 0.0;
        vector<pair<int, double>> solution; // {item_index, fraction_taken}
        
        for (const auto& item : items) {
            if (capacity >= item.weight) {
                // Take full item
                capacity -= item.weight;
                total_value += item.value;
                solution.push_back({item.index, 1.0});
            } else if (capacity > 0) {
                // Take fractional item
                double fraction = (double)capacity / item.weight;
                total_value += item.value * fraction;
                solution.push_back({item.index, fraction});
                capacity = 0;
                break;
            }
        }
        
        return {total_value, solution};
    }
    
    // Coin Change (Greedy - works only for certain coin systems)
    static pair<int, vector<int>> coinChangeGreedy(vector<int>& coins, int amount) {
        // Sort coins in descending order
        sort(coins.begin(), coins.end(), greater<int>());
        
        vector<int> result;
        int count = 0;
        
        for (int coin : coins) {
            while (amount >= coin) {
                amount -= coin;
                result.push_back(coin);
                count++;
            }
        }
        
        if (amount > 0) {
            return {-1, {}}; // Cannot make exact change
        }
        
        return {count, result};
    }
    
    // Huffman Coding (basic implementation)
    struct HuffmanNode {
        char character;
        int frequency;
        HuffmanNode* left;
        HuffmanNode* right;
        
        HuffmanNode(char c, int freq) : character(c), frequency(freq), left(nullptr), right(nullptr) {}
    };
    
    struct Compare {
        bool operator()(HuffmanNode* a, HuffmanNode* b) {
            return a->frequency > b->frequency; // Min heap
        }
    };
    
    static void generateCodes(HuffmanNode* root, const string& code, map<char, string>& codes) {
        if (!root) return;
        
        if (root->character != '\0') { // Leaf node
            codes[root->character] = code.empty() ? "0" : code;
            return;
        }
        
        generateCodes(root->left, code + "0", codes);
        generateCodes(root->right, code + "1", codes);
    }
    
    static map<char, string> huffmanCoding(const string& text) {
        // Count frequency
        map<char, int> frequency;
        for (char c : text) {
            frequency[c]++;
        }
        
        // Create priority queue
        priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> pq;
        
        for (auto& pair : frequency) {
            pq.push(new HuffmanNode(pair.first, pair.second));
        }
        
        // Build Huffman tree
        while (pq.size() > 1) {
            HuffmanNode* right = pq.top(); pq.pop();
            HuffmanNode* left = pq.top(); pq.pop();
            
            HuffmanNode* merged = new HuffmanNode('\0', left->frequency + right->frequency);
            merged->left = left;
            merged->right = right;
            
            pq.push(merged);
        }
        
        HuffmanNode* root = pq.top();
        
        // Generate codes
        map<char, string> codes;
        generateCodes(root, "", codes);
        
        return codes;
    }
};
```

---

## 🔢 **SUBBAB 5.4: NUMBER THEORY & MATHEMATICS**

### **5.4.1 GCD, LCM, dan Extended Euclidean**

```cpp
class NumberTheory {
public:
    // Greatest Common Divisor (Euclidean Algorithm)
    static long long gcd(long long a, long long b) {
        while (b != 0) {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    
    // Least Common Multiple
    static long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b; // Avoid overflow
    }
    
    // Extended Euclidean Algorithm
    // Returns gcd(a, b) and finds x, y such that ax + by = gcd(a, b)
    static long long extendedGCD(long long a, long long b, long long& x, long long& y) {
        if (b == 0) {
            x = 1;
            y = 0;
            return a;
        }
        
        long long x1, y1;
        long long gcd_val = extendedGCD(b, a % b, x1, y1);
        
        x = y1;
        y = x1 - (a / b) * y1;
        
        return gcd_val;
    }
    
    // Modular multiplicative inverse
    static long long modInverse(long long a, long long m) {
        long long x, y;
        long long g = extendedGCD(a, m, x, y);
        
        if (g != 1) return -1; // Inverse doesn't exist
        
        return (x % m + m) % m; // Make positive
    }
    
    // Fast exponentiation with modulo
    static long long fastPower(long long base, long long exp, long long mod) {
        long long result = 1;
        base %= mod;
        
        while (exp > 0) {
            if (exp & 1) {
                result = (result * base) % mod;
            }
            base = (base * base) % mod;
            exp >>= 1;
        }
        
        return result;
    }
    
    // Sieve of Eratosthenes
    static vector<bool> sieveOfEratosthenes(int n) {
        vector<bool> is_prime(n + 1, true);
        is_prime[0] = is_prime[1] = false;
        
        for (int i = 2; i * i <= n; i++) {
            if (is_prime[i]) {
                for (int j = i * i; j <= n; j += i) {
                    is_prime[j] = false;
                }
            }
        }
        
        return is_prime;
    }
    
    // Get all primes up to n
    static vector<int> getAllPrimes(int n) {
        vector<bool> is_prime = sieveOfEratosthenes(n);
        vector<int> primes;
        
        for (int i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.push_back(i);
            }
        }
        
        return primes;
    }
    
    // Prime factorization
    static map<int, int> primeFactorization(int n) {
        map<int, int> factors;
        
        for (int i = 2; i * i <= n; i++) {
            while (n % i == 0) {
                factors[i]++;
                n /= i;
            }
        }
        
        if (n > 1) {
            factors[n]++;
        }
        
        return factors;
    }
    
    // Check if number is prime (optimized)
    static bool isPrime(long long n) {
        if (n < 2) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        
        for (long long i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        
        return true;
    }
    
    // Euler's Totient Function
    static int eulerTotient(int n) {
        int result = n;
        
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                while (n % i == 0) {
                    n /= i;
                }
                result -= result / i;
            }
        }
        
        if (n > 1) {
            result -= result / n;
        }
        
        return result;
    }
};
```

---

## 📚 **SUBBAB 5.5: ADVANCED DATA STRUCTURES**

### **5.5.1 Stack Applications**

```cpp
class StackApplications {
public:
    // Balanced parentheses checker
    static bool isBalanced(const string& expr) {
        stack<char> s;
        map<char, char> pairs = {{')', '('}, {'}', '{'}, {']', '['}};
        
        for (char c : expr) {
            if (c == '(' || c == '{' || c == '[') {
                s.push(c);
            } else if (c == ')' || c == '}' || c == ']') {
                if (s.empty() || s.top() != pairs[c]) {
                    return false;
                }
                s.pop();
            }
        }
        
        return s.empty();
    }
    
    // Infix to postfix conversion
    static string infixToPostfix(const string& infix) {
        stack<char> s;
        string result = "";
        
        auto precedence = [](char op) {
            switch (op) {
                case '+': case '-': return 1;
                case '*': case '/': return 2;
                case '^': return 3;
                default: return 0;
            }
        };
        
        auto isOperator = [](char c) {
            return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
        };
        
        for (char c : infix) {
            if (isalnum(c)) {
                result += c;
            } else if (c == '(') {
                s.push(c);
            } else if (c == ')') {
                while (!s.empty() && s.top() != '(') {
                    result += s.top();
                    s.pop();
                }
                if (!s.empty()) s.pop(); // Remove '('
            } else if (isOperator(c)) {
                while (!s.empty() && precedence(s.top()) >= precedence(c)) {
                    result += s.top();
                    s.pop();
                }
                s.push(c);
            }
        }
        
        while (!s.empty()) {
            result += s.top();
            s.pop();
        }
        
        return result;
    }
    
    // Next Greater Element
    static vector<int> nextGreaterElement(const vector<int>& arr) {
        int n = arr.size();
        vector<int> result(n, -1);
        stack<int> s; // Store indices
        
        for (int i = 0; i < n; i++) {
            while (!s.empty() && arr[s.top()] < arr[i]) {
                result[s.top()] = arr[i];
                s.pop();
            }
            s.push(i);
        }
        
        return result;
    }
    
    // Largest rectangle in histogram
    static int largestRectangleArea(const vector<int>& heights) {
        int n = heights.size();
        stack<int> s;
        int max_area = 0;
        
        for (int i = 0; i <= n; i++) {
            int h = (i == n) ? 0 : heights[i];
            
            while (!s.empty() && heights[s.top()] > h) {
                int height = heights[s.top()];
                s.pop();
                int width = s.empty() ? i : i - s.top() - 1;
                max_area = max(max_area, height * width);
            }
            
            s.push(i);
        }
        
        return max_area;
    }
};
```

### **5.5.2 Queue Applications & Deque**

```cpp
class QueueApplications {
public:
    // Sliding window maximum using deque
    static vector<int> slidingWindowMaximum(const vector<int>& nums, int k) {
        deque<int> dq; // Store indices
        vector<int> result;
        
        for (int i = 0; i < nums.size(); i++) {
            // Remove indices outside current window
            while (!dq.empty() && dq.front() <= i - k) {
                dq.pop_front();
            }
            
            // Remove indices of smaller elements
            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }
            
            dq.push_back(i);
            
            // Add result when we have a complete window
            if (i >= k - 1) {
                result.push_back(nums[dq.front()]);
            }
        }
        
        return result;
    }
    
    // First non-repeating character in stream
    static vector<char> firstNonRepeatingChar(const string& stream) {
        vector<char> result;
        queue<char> q;
        vector<int> freq(26, 0);
        
        for (char c : stream) {
            freq[c - 'a']++;
            q.push(c);
            
            // Remove characters that have frequency > 1
            while (!q.empty() && freq[q.front() - 'a'] > 1) {
                q.pop();
            }
            
            if (q.empty()) {
                result.push_back('*'); // No non-repeating character
            } else {
                result.push_back(q.front());
            }
        }
        
        return result;
    }
    
    // Generate binary numbers from 1 to n
    static vector<string> generateBinary(int n) {
        vector<string> result;
        queue<string> q;
        
        q.push("1");
        
        for (int i = 1; i <= n; i++) {
            string current = q.front();
            q.pop();
            
            result.push_back(current);
            
            // Generate next binary numbers
            q.push(current + "0");
            q.push(current + "1");
        }
        
        return result;
    }
};
```

---

## 🎯 **OSN PROBLEM PATTERNS & STRATEGIES**

### **Pattern 1: Graph Traversal Problems**
- **Maze solving**: BFS for shortest path
- **Connected components**: DFS for exploration
- **Cycle detection**: DFS with color coding
- **Shortest paths**: Dijkstra for weighted graphs

### **Pattern 2: Optimization Problems**
- **Resource allocation**: DP for optimal distribution
- **Sequence problems**: LCS, LIS for pattern finding
- **Selection problems**: Greedy for local optimum

### **Pattern 3: Mathematical Challenges**
- **Prime-related**: Sieve for efficient computation
- **Modular arithmetic**: Fast exponentiation
- **Combinatorics**: DP with mathematical insights

### **Pattern 4: Data Structure Applications**
- **Expression evaluation**: Stack-based parsing
- **Range queries**: Efficient data structure selection
- **Dynamic collections**: Priority queues for optimization

---

## 📝 **LATIHAN SOAL**

### **Soal 1**: Graph Explorer (BFS/DFS implementation)
### **Soal 2**: Dynamic Path Optimizer (Dijkstra's algorithm)
### **Soal 3**: Maximum Value Selector (0/1 Knapsack DP)
### **Soal 4**: Sequence Analyzer (LCS with variants)
### **Soal 5**: Activity Scheduler (Greedy algorithms)
### **Soal 6**: Prime Number Generator (Sieve + optimizations)
### **Soal 7**: Expression Evaluator (Stack applications)
### **Soal 8**: Advanced Problem Solver (Combined algorithms)

---

## 🏆 **NEXT: OSN COMPETITION PREPARATION**

Dengan menguasai algoritma lanjut ini, kamu siap untuk:
- **OSN Tingkat Kabupaten/Kota**: Advanced problem solving
- **OSN Tingkat Provinsi**: Complex algorithmic challenges  
- **OSN Tingkat Nasional**: Elite competitive programming
- **International Olympiad**: World-class algorithm mastery

**Master the algorithms, master the competition! 🚀🏆**