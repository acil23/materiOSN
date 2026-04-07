#include <bits/stdc++.h>
using namespace std;

// Advanced Problem Solver - Comprehensive algorithm showcase
class AdvancedProblemSolver {
private:
    // Union-Find (Disjoint Set Union) for connectivity problems
public:
    class UnionFind {
    public:
        vector<int> parent, rank, size;
        int components;
        
        UnionFind(int n) : parent(n), rank(n, 0), size(n, 1), components(n) {
            iota(parent.begin(), parent.end(), 0);
        }
        
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        bool unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return false;
            
            // Union by rank
            if (rank[px] < rank[py]) swap(px, py);
            parent[py] = px;
            size[px] += size[py];
            if (rank[px] == rank[py]) rank[px]++;
            components--;
            return true;
        }
        
        bool connected(int x, int y) {
            return find(x) == find(y);
        }
        
        int getSize(int x) {
            return size[find(x)];
        }
    };

private:
    // Segment Tree for range queries and updates
public:
    class SegmentTree {
    private:
        vector<long long> tree, lazy;
        int n;
        
        void push(int v, int tl, int tr) {
            if (lazy[v] != 0) {
                tree[v] += lazy[v] * (tr - tl + 1);
                if (tl != tr) {
                    lazy[2*v] += lazy[v];
                    lazy[2*v+1] += lazy[v];
                }
                lazy[v] = 0;
            }
        }
        
        void updateRange(int v, int tl, int tr, int l, int r, long long val) {
            push(v, tl, tr);
            if (l > r) return;
            if (l == tl && r == tr) {
                lazy[v] += val;
                push(v, tl, tr);
                return;
            }
            int tm = (tl + tr) / 2;
            updateRange(2*v, tl, tm, l, min(r, tm), val);
            updateRange(2*v+1, tm+1, tr, max(l, tm+1), r, val);
            push(2*v, tl, tm);
            push(2*v+1, tm+1, tr);
            tree[v] = tree[2*v] + tree[2*v+1];
        }
        
        long long queryRange(int v, int tl, int tr, int l, int r) {
            if (l > r) return 0;
            push(v, tl, tr);
            if (l == tl && r == tr) {
                return tree[v];
            }
            int tm = (tl + tr) / 2;
            return queryRange(2*v, tl, tm, l, min(r, tm)) +
                   queryRange(2*v+1, tm+1, tr, max(l, tm+1), r);
        }
        
    public:
        SegmentTree(vector<int>& arr) {
            n = arr.size();
            tree.assign(4 * n, 0);
            lazy.assign(4 * n, 0);
            build(arr, 1, 0, n-1);
        }
        
        void build(vector<int>& arr, int v, int tl, int tr) {
            if (tl == tr) {
                tree[v] = arr[tl];
            } else {
                int tm = (tl + tr) / 2;
                build(arr, 2*v, tl, tm);
                build(arr, 2*v+1, tm+1, tr);
                tree[v] = tree[2*v] + tree[2*v+1];
            }
        }
        
        void update(int l, int r, long long val) {
            updateRange(1, 0, n-1, l, r, val);
        }
        
        long long query(int l, int r) {
            return queryRange(1, 0, n-1, l, r);
        }
    };

private:
    // Trie for string operations
public:
    class Trie {
    private:
        struct TrieNode {
            map<char, TrieNode*> children;
            bool isEndOfWord;
            int count;
            
            TrieNode() : isEndOfWord(false), count(0) {}
        };
        
        TrieNode* root;
        
    public:
        Trie() {
            root = new TrieNode();
        }
        
        void insert(const string& word) {
            TrieNode* curr = root;
            for (char c : word) {
                if (curr->children.find(c) == curr->children.end()) {
                    curr->children[c] = new TrieNode();
                }
                curr = curr->children[c];
                curr->count++;
            }
            curr->isEndOfWord = true;
        }
        
        bool search(const string& word) {
            TrieNode* curr = root;
            for (char c : word) {
                if (curr->children.find(c) == curr->children.end()) {
                    return false;
                }
                curr = curr->children[c];
            }
            return curr->isEndOfWord;
        }
        
        int countPrefix(const string& prefix) {
            TrieNode* curr = root;
            for (char c : prefix) {
                if (curr->children.find(c) == curr->children.end()) {
                    return 0;
                }
                curr = curr->children[c];
            }
            return curr->count;
        }
        
        vector<string> getAllWords() {
            vector<string> words;
            string current = "";
            dfs(root, current, words);
            return words;
        }
        
    private:
        void dfs(TrieNode* node, string& current, vector<string>& words) {
            if (node->isEndOfWord) {
                words.push_back(current);
            }
            for (auto& [c, child] : node->children) {
                current.push_back(c);
                dfs(child, current, words);
                current.pop_back();
            }
        }
    };

public:
    // Problem 1: Network Connectivity (Union-Find application)
    void networkConnectivityProblem() {
        cout << "\n=== NETWORK CONNECTIVITY PROBLEM ===" << endl;
        cout << "Managing dynamic connectivity in a network" << endl;
        
        int n, queries;
        cout << "Masukkan jumlah node: ";
        cin >> n;
        cout << "Masukkan jumlah queries: ";
        cin >> queries;
        
        UnionFind uf(n);
        
        cout << "\nOperations: 1=connect, 2=check, 3=component_size, 4=total_components" << endl;
        cout << "Format: operation [node1] [node2]" << endl;
        
        cout << "\nQuery results:" << endl;
        cout << "Op | Node1 | Node2 | Result              | Components" << endl;
        cout << "---|-------|-------|---------------------|------------" << endl;
        
        for (int i = 0; i < queries; i++) {
            int op;
            cin >> op;
            
            cout << setw(2) << op << " | ";
            
            if (op == 1) { // Connect
                int u, v;
                cin >> u >> v;
                cout << setw(5) << u << " | " << setw(5) << v << " | ";
                
                if (uf.unite(u, v)) {
                    cout << setw(19) << "Connected" << " | ";
                } else {
                    cout << setw(19) << "Already connected" << " | ";
                }
                
            } else if (op == 2) { // Check connectivity
                int u, v;
                cin >> u >> v;
                cout << setw(5) << u << " | " << setw(5) << v << " | ";
                
                if (uf.connected(u, v)) {
                    cout << setw(19) << "Yes, connected" << " | ";
                } else {
                    cout << setw(19) << "No, not connected" << " | ";
                }
                
            } else if (op == 3) { // Component size
                int u;
                cin >> u;
                cout << setw(5) << u << " | " << setw(5) << "-" << " | ";
                cout << setw(19) << ("Size: " + to_string(uf.getSize(u))) << " | ";
                
            } else if (op == 4) { // Total components
                cout << setw(5) << "-" << " | " << setw(5) << "-" << " | ";
                cout << setw(19) << ("Total: " + to_string(uf.components)) << " | ";
            }
            
            cout << setw(10) << uf.components << endl;
        }
        
        cout << "\nFinal network state:" << endl;
        cout << "Total components: " << uf.components << endl;
        
        map<int, vector<int>> components;
        for (int i = 0; i < n; i++) {
            components[uf.find(i)].push_back(i);
        }
        
        int comp_num = 1;
        for (const auto& [root, nodes] : components) {
            cout << "Component " << comp_num++ << ": ";
            for (int node : nodes) {
                cout << node << " ";
            }
            cout << "(size: " << nodes.size() << ")" << endl;
        }
    }
    
    // Problem 2: Range Query and Update (Segment Tree application)
    void rangeQueryUpdateProblem() {
        cout << "\n=== RANGE QUERY AND UPDATE PROBLEM ===" << endl;
        cout << "Efficient range sum queries with range updates" << endl;
        
        int n;
        cout << "Masukkan ukuran array: ";
        cin >> n;
        
        vector<int> arr(n);
        cout << "Masukkan elemen array: ";
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        
        cout << "Initial array: ";
        for (int x : arr) cout << x << " ";
        cout << endl;
        
        SegmentTree st(arr);
        
        int queries;
        cout << "Masukkan jumlah queries: ";
        cin >> queries;
        
        cout << "\nOperations: 1=range_update, 2=range_query" << endl;
        cout << "Format: 1 l r val (add val to range [l,r])" << endl;
        cout << "Format: 2 l r (sum of range [l,r])" << endl;
        
        cout << "\nQuery results:" << endl;
        cout << "Query | Type   | Range   | Value | Result" << endl;
        cout << "------|--------|---------|-------|--------" << endl;
        
        for (int i = 0; i < queries; i++) {
            int type;
            cin >> type;
            
            cout << setw(5) << i+1 << " | ";
            
            if (type == 1) { // Range update
                int l, r, val;
                cin >> l >> r >> val;
                
                cout << setw(6) << "UPDATE" << " | " << setw(7) << ("[" + to_string(l) + "," + to_string(r) + "]")
                     << " | " << setw(5) << val << " | ";
                
                st.update(l, r, val);
                cout << "Updated" << endl;
                
            } else if (type == 2) { // Range query
                int l, r;
                cin >> l >> r;
                
                cout << setw(6) << "QUERY" << " | " << setw(7) << ("[" + to_string(l) + "," + to_string(r) + "]")
                     << " | " << setw(5) << "-" << " | ";
                
                long long sum = st.query(l, r);
                cout << sum << endl;
            }
        }
        
        cout << "\nFinal array state (via individual queries):" << endl;
        cout << "Index: ";
        for (int i = 0; i < n; i++) {
            cout << setw(6) << i;
        }
        cout << endl;
        cout << "Value: ";
        for (int i = 0; i < n; i++) {
            cout << setw(6) << st.query(i, i);
        }
        cout << endl;
    }
    
    // Problem 3: String Dictionary Operations (Trie application)
    void stringDictionaryProblem() {
        cout << "\n=== STRING DICTIONARY PROBLEM ===" << endl;
        cout << "Efficient string storage and retrieval using Trie" << endl;
        
        Trie trie;
        
        int operations;
        cout << "Masukkan jumlah operasi: ";
        cin >> operations;
        
        cout << "\nOperations: 1=insert, 2=search, 3=prefix_count, 4=list_all" << endl;
        
        cout << "\nOperation results:" << endl;
        cout << "Op | String     | Result" << endl;
        cout << "---|------------|--------" << endl;
        
        for (int i = 0; i < operations; i++) {
            int op;
            cin >> op;
            
            cout << setw(2) << op << " | ";
            
            if (op == 1) { // Insert
                string word;
                cin >> word;
                cout << setw(10) << word << " | ";
                
                trie.insert(word);
                cout << "Inserted" << endl;
                
            } else if (op == 2) { // Search
                string word;
                cin >> word;
                cout << setw(10) << word << " | ";
                
                if (trie.search(word)) {
                    cout << "Found" << endl;
                } else {
                    cout << "Not found" << endl;
                }
                
            } else if (op == 3) { // Prefix count
                string prefix;
                cin >> prefix;
                cout << setw(10) << prefix << " | ";
                
                int count = trie.countPrefix(prefix);
                cout << "Count: " << count << endl;
                
            } else if (op == 4) { // List all
                cout << setw(10) << "-" << " | ";
                
                vector<string> words = trie.getAllWords();
                cout << "Words: ";
                for (const string& word : words) {
                    cout << word << " ";
                }
                cout << "(" << words.size() << " total)" << endl;
            }
        }
    }
    
    // Problem 4: Advanced Graph Algorithms Integration
    void advancedGraphProblem() {
        cout << "\n=== ADVANCED GRAPH PROBLEM ===" << endl;
        cout << "Minimum Spanning Tree + Shortest Path integration" << endl;
        
        int n, m;
        cout << "Masukkan jumlah vertices dan edges: ";
        cin >> n >> m;
        
        vector<tuple<int, int, int>> edges; // {weight, u, v}
        vector<vector<pair<int, int>>> adj(n); // adjacency list
        
        cout << "Masukkan edges (u v weight):" << endl;
        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            edges.push_back({w, u, v});
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        
        // Kruskal's MST
        sort(edges.begin(), edges.end());
        UnionFind uf(n);
        
        cout << "\n=== MINIMUM SPANNING TREE (Kruskal) ===" << endl;
        cout << "Step | Edge    | Weight | Decision | MST Weight" << endl;
        cout << "-----|---------|--------|----------|------------" << endl;
        
        vector<tuple<int, int, int>> mst_edges;
        int mst_weight = 0;
        int step = 1;
        
        for (const auto& [w, u, v] : edges) {
            cout << setw(4) << step++ << " | " << setw(7) << ("(" + to_string(u) + "," + to_string(v) + ")")
                 << " | " << setw(6) << w << " | ";
            
            if (uf.unite(u, v)) {
                mst_edges.push_back({w, u, v});
                mst_weight += w;
                cout << setw(8) << "ACCEPT" << " | " << setw(10) << mst_weight << endl;
            } else {
                cout << setw(8) << "REJECT" << " | " << setw(10) << mst_weight << endl;
            }
        }
        
        cout << "\nMST Result:" << endl;
        cout << "Total weight: " << mst_weight << endl;
        cout << "MST edges: ";
        for (const auto& [w, u, v] : mst_edges) {
            cout << "(" << u << "," << v << "," << w << ") ";
        }
        cout << endl;
        
        // Dijkstra from source
        int source;
        cout << "\nMasukkan source vertex untuk shortest path: ";
        cin >> source;
        
        cout << "\n=== SHORTEST PATHS (Dijkstra) ===" << endl;
        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        dist[source] = 0;
        pq.push({0, source});
        
        cout << "Step | Current | Distance | Updates" << endl;
        cout << "-----|---------|----------|--------" << endl;
        
        step = 1;
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            
            if (d > dist[u]) continue;
            
            cout << setw(4) << step++ << " | " << setw(7) << u 
                 << " | " << setw(8) << d << " | ";
            
            bool updated = false;
            for (const auto& [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                    
                    if (updated) cout << ", ";
                    cout << v << "(" << dist[v] << ")";
                    updated = true;
                }
            }
            
            if (!updated) cout << "None";
            cout << endl;
        }
        
        cout << "\nShortest paths from " << source << ":" << endl;
        cout << "Target | Distance | Path" << endl;
        cout << "-------|----------|-----" << endl;
        
        for (int i = 0; i < n; i++) {
            cout << setw(6) << i << " | ";
            if (dist[i] == INT_MAX) {
                cout << setw(8) << "INF" << " | No path" << endl;
            } else {
                cout << setw(8) << dist[i] << " | ";
                
                // Reconstruct path
                vector<int> path;
                int curr = i;
                while (curr != -1) {
                    path.push_back(curr);
                    curr = parent[curr];
                }
                reverse(path.begin(), path.end());
                
                for (int j = 0; j < path.size(); j++) {
                    cout << path[j];
                    if (j < path.size() - 1) cout << "->";
                }
                cout << endl;
            }
        }
    }
    
    // Problem 5: Dynamic Programming with Optimization
    void advancedDPProblem() {
        cout << "\n=== ADVANCED DYNAMIC PROGRAMMING ===" << endl;
        cout << "Matrix Chain Multiplication with optimal parenthesization" << endl;
        
        int n;
        cout << "Masukkan jumlah matrix: ";
        cin >> n;
        
        vector<int> dimensions(n + 1);
        cout << "Masukkan dimensions (n+1 values for n matrices):" << endl;
        cout << "Matrix i has dimensions [i-1] x [i]" << endl;
        for (int i = 0; i <= n; i++) {
            cin >> dimensions[i];
        }
        
        cout << "\nMatrix dimensions:" << endl;
        for (int i = 0; i < n; i++) {
            cout << "M" << i << ": " << dimensions[i] << "x" << dimensions[i+1] << endl;
        }
        
        // DP table for minimum multiplications
        vector<vector<long long>> dp(n, vector<long long>(n, 0));
        vector<vector<int>> split(n, vector<int>(n, 0));
        
        cout << "\n=== DP TABLE CONSTRUCTION ===" << endl;
        
        // Fill for different chain lengths
        for (int length = 2; length <= n; length++) {
            cout << "\nChain length " << length << ":" << endl;
            cout << "Range    | k | Cost Calculation           | Min Cost | Split" << endl;
            cout << "---------|---|----------------------------|----------|-------" << endl;
            
            for (int i = 0; i <= n - length; i++) {
                int j = i + length - 1;
                dp[i][j] = LLONG_MAX;
                
                for (int k = i; k < j; k++) {
                    long long cost = dp[i][k] + dp[k+1][j] + 
                                    (long long)dimensions[i] * dimensions[k+1] * dimensions[j+1];
                    
                    cout << "M" << i << "..M" << j << "   | " << k << " | ";
                    cout << dp[i][k] << "+" << dp[k+1][j] << "+" 
                         << dimensions[i] << "*" << dimensions[k+1] << "*" << dimensions[j+1];
                    cout << "=" << cost;
                    
                    if (cost < dp[i][j]) {
                        dp[i][j] = cost;
                        split[i][j] = k;
                        cout << " | " << setw(8) << cost << " | " << setw(5) << k << " *" << endl;
                    } else {
                        cout << " | " << setw(8) << dp[i][j] << " | " << setw(5) << split[i][j] << endl;
                    }
                }
            }
        }
        
        cout << "\n=== RESULTS ===" << endl;
        cout << "Minimum scalar multiplications: " << dp[0][n-1] << endl;
        
        // Print optimal parenthesization
        function<string(int, int)> getParentheses = [&](int i, int j) -> string {
            if (i == j) return "M" + to_string(i);
            return "(" + getParentheses(i, split[i][j]) + " × " + 
                   getParentheses(split[i][j] + 1, j) + ")";
        };
        
        cout << "Optimal parenthesization: " << getParentheses(0, n-1) << endl;
        
        // Show DP table
        cout << "\nFinal DP table:" << endl;
        cout << "   ";
        for (int j = 0; j < n; j++) {
            cout << setw(8) << ("M" + to_string(j));
        }
        cout << endl;
        
        for (int i = 0; i < n; i++) {
            cout << "M" << i << " ";
            for (int j = 0; j < n; j++) {
                if (i <= j) {
                    cout << setw(8) << dp[i][j];
                } else {
                    cout << setw(8) << "-";
                }
            }
            cout << endl;
        }
    }
    
    // Problem 6: Comprehensive Algorithm Integration
    void comprehensiveAlgorithmShowcase() {
        cout << "\n=== COMPREHENSIVE ALGORITHM SHOWCASE ===" << endl;
        cout << "Demonstrating multiple advanced algorithms together" << endl;
        
        // Sample data setup
        cout << "\nSetting up sample problem..." << endl;
        
        // 1. Graph connectivity with Union-Find
        cout << "\n1. NETWORK ANALYSIS:" << endl;
        UnionFind network(6);
        vector<pair<int, int>> connections = {{0,1}, {1,2}, {3,4}, {2,3}};
        
        for (auto [u, v] : connections) {
            network.unite(u, v);
            cout << "Connected " << u << "-" << v << ", Components: " << network.components << endl;
        }
        
        // 2. Range operations with Segment Tree
        cout << "\n2. RANGE OPERATIONS:" << endl;
        vector<int> data = {1, 3, 5, 7, 9, 11};
        SegmentTree segtree(data);
        
        cout << "Initial sum [0,5]: " << segtree.query(0, 5) << endl;
        segtree.update(1, 3, 5); // Add 5 to range [1,3]
        cout << "After update [1,3] +5: " << segtree.query(0, 5) << endl;
        
        // 3. String operations with Trie
        cout << "\n3. STRING OPERATIONS:" << endl;
        Trie dictionary;
        vector<string> words = {"algorithm", "data", "structure", "dynamic", "programming"};
        
        for (const string& word : words) {
            dictionary.insert(word);
        }
        
        cout << "Words with prefix 'alg': " << dictionary.countPrefix("alg") << endl;
        cout << "Words with prefix 'pro': " << dictionary.countPrefix("pro") << endl;
        
        // 4. Performance analysis
        cout << "\n4. ALGORITHM COMPLEXITY ANALYSIS:" << endl;
        
        auto start_time = chrono::high_resolution_clock::now();
        
        // Simulate some operations
        for (int i = 0; i < 1000; i++) {
            segtree.query(0, 3);
            dictionary.search("algorithm");
            network.connected(0, 4);
        }
        
        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
        
        cout << "1000 mixed operations completed in " << duration.count() << " μs" << endl;
        
        cout << "\nComplexity Summary:" << endl;
        cout << "Union-Find: O(α(n)) per operation (nearly constant)" << endl;
        cout << "Segment Tree: O(log n) per query/update" << endl;
        cout << "Trie: O(L) per operation (L = string length)" << endl;
        
        cout << "\n5. MEMORY USAGE ESTIMATION:" << endl;
        cout << "Union-Find (n=" << network.parent.size() << "): " << network.parent.size() * 3 * sizeof(int) << " bytes" << endl;
        cout << "Segment Tree (n=" << data.size() << "): " << data.size() * 4 * 2 * sizeof(long long) << " bytes" << endl;
        cout << "Trie: ~" << words.size() * 20 << " bytes (estimated)" << endl;
        
        cout << "\nShowcase complete! All advanced algorithms working together." << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    AdvancedProblemSolver solver;
    
    int choice;
    while (true) {
        cout << "\n=== ADVANCED PROBLEM SOLVER ===" << endl;
        cout << "1. Network Connectivity (Union-Find)" << endl;
        cout << "2. Range Query & Update (Segment Tree)" << endl;
        cout << "3. String Dictionary (Trie)" << endl;
        cout << "4. Advanced Graph Algorithms" << endl;
        cout << "5. Advanced Dynamic Programming" << endl;
        cout << "6. Comprehensive Algorithm Showcase" << endl;
        cout << "7. Algorithm Performance Analysis" << endl;
        cout << "8. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                solver.networkConnectivityProblem();
                break;
                
            case 2:
                solver.rangeQueryUpdateProblem();
                break;
                
            case 3:
                solver.stringDictionaryProblem();
                break;
                
            case 4:
                solver.advancedGraphProblem();
                break;
                
            case 5:
                solver.advancedDPProblem();
                break;
                
            case 6:
                solver.comprehensiveAlgorithmShowcase();
                break;
                
            case 7: {
                cout << "\n=== ALGORITHM PERFORMANCE ANALYSIS ===" << endl;
                
                vector<int> sizes = {100, 1000, 10000, 100000};
                
                cout << "Performance comparison across different data sizes:" << endl;
                cout << "Size     | Union-Find | Segment Tree | Trie (avg)" << endl;
                cout << "---------|------------|--------------|------------" << endl;
                
                for (int n : sizes) {
                    // Union-Find timing
                    AdvancedProblemSolver::UnionFind uf(n);
                    auto start = chrono::high_resolution_clock::now();
                    for (int i = 0; i < n/2; i++) {
                        uf.unite(i, (i + n/4) % n);
                    }
                    auto end = chrono::high_resolution_clock::now();
                    auto uf_time = chrono::duration_cast<chrono::microseconds>(end - start);
                    
                    // Segment Tree timing
                    vector<int> arr(n, 1);
                    AdvancedProblemSolver::SegmentTree st(arr);
                    start = chrono::high_resolution_clock::now();
                    for (int i = 0; i < 100; i++) {
                        st.query(0, n/2);
                        st.update(0, n/4, 1);
                    }
                    end = chrono::high_resolution_clock::now();
                    auto st_time = chrono::duration_cast<chrono::microseconds>(end - start);
                    
                    // Trie timing (simplified)
                    AdvancedProblemSolver::Trie trie;
                    start = chrono::high_resolution_clock::now();
                    for (int i = 0; i < min(n, 1000); i++) {
                        string word = "word" + to_string(i);
                        trie.insert(word);
                        trie.search(word);
                    }
                    end = chrono::high_resolution_clock::now();
                    auto trie_time = chrono::duration_cast<chrono::microseconds>(end - start);
                    
                    cout << setw(8) << n << " | " << setw(10) << uf_time.count() << " | "
                         << setw(12) << st_time.count() << " | " << setw(10) << trie_time.count() << endl;
                }
                
                cout << "\nConclusions:" << endl;
                cout << "1. Union-Find scales very well (nearly constant time)" << endl;
                cout << "2. Segment Tree has consistent O(log n) performance" << endl;
                cout << "3. Trie performance depends on string length and alphabet size" << endl;
                cout << "4. All algorithms are suitable for competitive programming" << endl;
                break;
            }
            
            case 8:
                cout << "Terima kasih telah menggunakan Advanced Problem Solver!" << endl;
                cout << "\nIni adalah akhir dari perjalanan algoritma lanjut Anda." << endl;
                cout << "Anda telah mempelajari:" << endl;
                cout << "✓ Graph algorithms (BFS, DFS, Dijkstra, MST)" << endl;
                cout << "✓ Dynamic Programming (Knapsack, LCS, optimization)" << endl;
                cout << "✓ Greedy algorithms (activity selection, Huffman coding)" << endl;
                cout << "✓ Number theory (primes, GCD, modular arithmetic)" << endl;
                cout << "✓ Advanced data structures (Union-Find, Segment Tree, Trie)" << endl;
                cout << "✓ String algorithms (KMP, expression evaluation)" << endl;
                cout << "\nSelamat! Anda siap untuk kompetisi OSN! 🏆" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}