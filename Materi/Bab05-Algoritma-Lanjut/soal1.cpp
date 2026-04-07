#include <bits/stdc++.h>
using namespace std;

class Graph {
private:
    int vertices;
    vector<vector<int>> adj;
    bool isDirected;
    
public:
    Graph(int v, bool directed = false) : vertices(v), isDirected(directed) {
        adj.resize(v);
    }
    
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        if (!isDirected) {
            adj[v].push_back(u);
        }
    }
    
    // BFS Traversal
    vector<int> bfsTraversal(int start) {
        vector<bool> visited(vertices, false);
        vector<int> result;
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            result.push_back(current);
            
            for (int neighbor : adj[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        
        return result;
    }
    
    // DFS Traversal (Recursive)
    void dfsUtil(int vertex, vector<bool>& visited, vector<int>& result) {
        visited[vertex] = true;
        result.push_back(vertex);
        
        for (int neighbor : adj[vertex]) {
            if (!visited[neighbor]) {
                dfsUtil(neighbor, visited, result);
            }
        }
    }
    
    vector<int> dfsTraversal(int start) {
        vector<bool> visited(vertices, false);
        vector<int> result;
        dfsUtil(start, visited, result);
        return result;
    }
    
    // DFS Iterative
    vector<int> dfsIterative(int start) {
        vector<bool> visited(vertices, false);
        vector<int> result;
        stack<int> s;
        
        s.push(start);
        
        while (!s.empty()) {
            int current = s.top();
            s.pop();
            
            if (!visited[current]) {
                visited[current] = true;
                result.push_back(current);
                
                // Add neighbors in reverse order for correct DFS order
                for (auto it = adj[current].rbegin(); it != adj[current].rend(); it++) {
                    if (!visited[*it]) {
                        s.push(*it);
                    }
                }
            }
        }
        
        return result;
    }
    
    // Shortest Path using BFS (unweighted graph)
    vector<int> shortestPath(int start, int target) {
        vector<bool> visited(vertices, false);
        vector<int> parent(vertices, -1);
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
            
            for (int neighbor : adj[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = current;
                    q.push(neighbor);
                }
            }
        }
        
        return {}; // No path found
    }
    
    // Check if graph is connected
    bool isConnected() {
        vector<int> bfs_result = bfsTraversal(0);
        return bfs_result.size() == vertices;
    }
    
    // Count connected components
    int countConnectedComponents() {
        vector<bool> visited(vertices, false);
        int components = 0;
        
        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                components++;
                vector<int> component = bfsTraversal(i);
                for (int vertex : component) {
                    visited[vertex] = true;
                }
            }
        }
        
        return components;
    }
    
    // Cycle detection in undirected graph
    bool hasCycleUndirected() {
        vector<bool> visited(vertices, false);
        
        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                if (dfsHasCycle(i, -1, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
    
private:
    bool dfsHasCycle(int current, int parent, vector<bool>& visited) {
        visited[current] = true;
        
        for (int neighbor : adj[current]) {
            if (!visited[neighbor]) {
                if (dfsHasCycle(neighbor, current, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                return true; // Back edge found
            }
        }
        return false;
    }
    
public:
    void printGraph() {
        cout << "\nGraph Adjacency List:" << endl;
        for (int i = 0; i < vertices; i++) {
            cout << "Vertex " << i << ": ";
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
            cout << endl;
        }
    }
    
    int getVertices() { return vertices; }
};

void printVector(const vector<int>& vec, const string& title) {
    cout << title << ": ";
    for (int i = 0; i < vec.size(); i++) {
        cout << vec[i];
        if (i < vec.size() - 1) cout << " -> ";
    }
    cout << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int vertices, edges;
    bool directed;
    
    cout << "=== GRAPH EXPLORER ===" << endl;
    cout << "Masukkan jumlah vertices: ";
    cin >> vertices;
    cout << "Masukkan jumlah edges: ";
    cin >> edges;
    cout << "Graph directed? (1/0): ";
    cin >> directed;
    
    Graph g(vertices, directed);
    
    cout << "Masukkan edges (format: u v):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }
    
    g.printGraph();
    
    int choice;
    while (true) {
        cout << "\n=== MENU GRAPH OPERATIONS ===" << endl;
        cout << "1. BFS Traversal" << endl;
        cout << "2. DFS Traversal (Recursive)" << endl;
        cout << "3. DFS Traversal (Iterative)" << endl;
        cout << "4. Shortest Path (BFS)" << endl;
        cout << "5. Check if Connected" << endl;
        cout << "6. Count Connected Components" << endl;
        cout << "7. Cycle Detection" << endl;
        cout << "8. Graph Analysis" << endl;
        cout << "9. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int start;
                cout << "Masukkan starting vertex: ";
                cin >> start;
                
                if (start < 0 || start >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                vector<int> bfs_result = g.bfsTraversal(start);
                printVector(bfs_result, "BFS Traversal");
                cout << "Vertices visited: " << bfs_result.size() << endl;
                break;
            }
            
            case 2: {
                int start;
                cout << "Masukkan starting vertex: ";
                cin >> start;
                
                if (start < 0 || start >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                vector<int> dfs_result = g.dfsTraversal(start);
                printVector(dfs_result, "DFS Traversal (Recursive)");
                cout << "Vertices visited: " << dfs_result.size() << endl;
                break;
            }
            
            case 3: {
                int start;
                cout << "Masukkan starting vertex: ";
                cin >> start;
                
                if (start < 0 || start >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                vector<int> dfs_iterative = g.dfsIterative(start);
                printVector(dfs_iterative, "DFS Traversal (Iterative)");
                cout << "Vertices visited: " << dfs_iterative.size() << endl;
                break;
            }
            
            case 4: {
                int start, target;
                cout << "Masukkan start vertex: ";
                cin >> start;
                cout << "Masukkan target vertex: ";
                cin >> target;
                
                if (start < 0 || start >= vertices || target < 0 || target >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                vector<int> path = g.shortestPath(start, target);
                if (path.empty()) {
                    cout << "No path found from " << start << " to " << target << endl;
                } else {
                    printVector(path, "Shortest Path");
                    cout << "Path length: " << path.size() - 1 << " edges" << endl;
                }
                break;
            }
            
            case 5: {
                bool connected = g.isConnected();
                cout << "Graph is " << (connected ? "CONNECTED" : "NOT CONNECTED") << endl;
                if (!connected) {
                    cout << "Some vertices are unreachable from vertex 0" << endl;
                }
                break;
            }
            
            case 6: {
                int components = g.countConnectedComponents();
                cout << "Number of connected components: " << components << endl;
                if (components == 1) {
                    cout << "Graph is strongly connected!" << endl;
                } else {
                    cout << "Graph has multiple disconnected parts" << endl;
                }
                break;
            }
            
            case 7: {
                if (directed) {
                    cout << "Cycle detection not implemented for directed graphs in this version" << endl;
                } else {
                    bool has_cycle = g.hasCycleUndirected();
                    cout << "Graph " << (has_cycle ? "HAS" : "DOES NOT HAVE") << " cycles" << endl;
                }
                break;
            }
            
            case 8: {
                cout << "\n=== GRAPH ANALYSIS ===" << endl;
                cout << "Vertices: " << vertices << endl;
                cout << "Edges: " << edges << endl;
                cout << "Type: " << (directed ? "Directed" : "Undirected") << endl;
                
                bool connected = g.isConnected();
                int components = g.countConnectedComponents();
                
                cout << "Connected: " << (connected ? "Yes" : "No") << endl;
                cout << "Components: " << components << endl;
                
                if (!directed) {
                    bool has_cycle = g.hasCycleUndirected();
                    cout << "Has cycles: " << (has_cycle ? "Yes" : "No") << endl;
                }
                
                // Graph density
                int max_edges = directed ? vertices * (vertices - 1) : vertices * (vertices - 1) / 2;
                double density = (double)edges / max_edges * 100;
                cout << "Density: " << fixed << setprecision(2) << density << "%" << endl;
                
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