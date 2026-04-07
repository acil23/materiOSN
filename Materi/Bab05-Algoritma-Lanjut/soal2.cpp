#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int destination, weight;
    Edge(int dest, int w) : destination(dest), weight(w) {}
};

class WeightedGraph {
private:
    int vertices;
    vector<vector<Edge>> adj;
    
public:
    WeightedGraph(int v) : vertices(v) {
        adj.resize(v);
    }
    
    void addEdge(int u, int v, int weight) {
        adj[u].push_back(Edge(v, weight));
        // For undirected graph, uncomment the line below:
        // adj[v].push_back(Edge(u, weight));
    }
    
    // Dijkstra's Algorithm
    pair<vector<int>, vector<int>> dijkstra(int source) {
        vector<int> distance(vertices, INT_MAX);
        vector<int> parent(vertices, -1);
        
        // Priority queue: {distance, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        distance[source] = 0;
        pq.push({0, source});
        
        cout << "\nDijkstra's Algorithm Progress:" << endl;
        cout << "Step | Current | Distance | Updates" << endl;
        cout << "-----|---------|----------|--------" << endl;
        
        int step = 1;
        while (!pq.empty()) {
            int current_dist = pq.top().first;
            int current_vertex = pq.top().second;
            pq.pop();
            
            // Skip if we've already found a better path
            if (current_dist > distance[current_vertex]) continue;
            
            cout << setw(4) << step++ << " | " << setw(7) << current_vertex 
                 << " | " << setw(8) << current_dist << " | ";
            
            bool updated = false;
            // Explore neighbors
            for (const Edge& edge : adj[current_vertex]) {
                int neighbor = edge.destination;
                int weight = edge.weight;
                int new_distance = distance[current_vertex] + weight;
                
                if (new_distance < distance[neighbor]) {
                    distance[neighbor] = new_distance;
                    parent[neighbor] = current_vertex;
                    pq.push({new_distance, neighbor});
                    
                    if (updated) cout << ", ";
                    cout << neighbor << "(" << new_distance << ")";
                    updated = true;
                }
            }
            
            if (!updated) cout << "None";
            cout << endl;
        }
        
        return {distance, parent};
    }
    
    // Reconstruct path from source to target
    vector<int> reconstructPath(const vector<int>& parent, int source, int target) {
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
    
    // Floyd-Warshall Algorithm (All pairs shortest path)
    vector<vector<int>> floydWarshall() {
        vector<vector<int>> dist(vertices, vector<int>(vertices, INT_MAX));
        
        // Initialize distances
        for (int i = 0; i < vertices; i++) {
            dist[i][i] = 0;
        }
        
        // Add edges
        for (int u = 0; u < vertices; u++) {
            for (const Edge& edge : adj[u]) {
                dist[u][edge.destination] = edge.weight;
            }
        }
        
        // Floyd-Warshall main algorithm
        cout << "\nFloyd-Warshall Algorithm Progress:" << endl;
        for (int k = 0; k < vertices; k++) {
            cout << "Via vertex " << k << ":" << endl;
            
            for (int i = 0; i < vertices; i++) {
                for (int j = 0; j < vertices; j++) {
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX &&
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
            
            // Print current distance matrix
            printMatrix(dist, "Distance Matrix");
            cout << endl;
        }
        
        return dist;
    }
    
    // Bellman-Ford Algorithm (handles negative weights)
    pair<vector<int>, bool> bellmanFord(int source) {
        vector<int> distance(vertices, INT_MAX);
        distance[source] = 0;
        
        // Relax edges V-1 times
        for (int i = 0; i < vertices - 1; i++) {
            cout << "Iteration " << i + 1 << ":" << endl;
            bool updated = false;
            
            for (int u = 0; u < vertices; u++) {
                if (distance[u] == INT_MAX) continue;
                
                for (const Edge& edge : adj[u]) {
                    int v = edge.destination;
                    int weight = edge.weight;
                    
                    if (distance[u] + weight < distance[v]) {
                        distance[v] = distance[u] + weight;
                        cout << "  Updated distance[" << v << "] = " << distance[v] << endl;
                        updated = true;
                    }
                }
            }
            
            if (!updated) {
                cout << "  No updates - algorithm converged early" << endl;
                break;
            }
        }
        
        // Check for negative cycles
        for (int u = 0; u < vertices; u++) {
            if (distance[u] == INT_MAX) continue;
            
            for (const Edge& edge : adj[u]) {
                int v = edge.destination;
                int weight = edge.weight;
                
                if (distance[u] + weight < distance[v]) {
                    cout << "Negative cycle detected!" << endl;
                    return {distance, false};
                }
            }
        }
        
        return {distance, true};
    }
    
    void printMatrix(const vector<vector<int>>& matrix, const string& title) {
        cout << title << ":" << endl;
        cout << "     ";
        for (int j = 0; j < vertices; j++) {
            cout << setw(5) << j;
        }
        cout << endl;
        
        for (int i = 0; i < vertices; i++) {
            cout << setw(3) << i << ": ";
            for (int j = 0; j < vertices; j++) {
                if (matrix[i][j] == INT_MAX) {
                    cout << setw(5) << "∞";
                } else {
                    cout << setw(5) << matrix[i][j];
                }
            }
            cout << endl;
        }
    }
    
    void printGraph() {
        cout << "\nWeighted Graph Adjacency List:" << endl;
        for (int i = 0; i < vertices; i++) {
            cout << "Vertex " << i << ": ";
            for (const Edge& edge : adj[i]) {
                cout << "(" << edge.destination << "," << edge.weight << ") ";
            }
            cout << endl;
        }
    }
    
    int getVertices() { return vertices; }
};

void printPath(const vector<int>& path, int total_distance) {
    if (path.empty()) {
        cout << "No path exists!" << endl;
        return;
    }
    
    cout << "Path: ";
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << " (Total distance: " << total_distance << ")" << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int vertices, edges;
    
    cout << "=== DYNAMIC PATH OPTIMIZER ===" << endl;
    cout << "Masukkan jumlah vertices: ";
    cin >> vertices;
    cout << "Masukkan jumlah edges: ";
    cin >> edges;
    
    WeightedGraph g(vertices);
    
    cout << "Masukkan edges (format: u v weight):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v, weight;
        cin >> u >> v >> weight;
        g.addEdge(u, v, weight);
    }
    
    g.printGraph();
    
    int choice;
    while (true) {
        cout << "\n=== MENU SHORTEST PATH ALGORITHMS ===" << endl;
        cout << "1. Dijkstra's Algorithm (single source)" << endl;
        cout << "2. Floyd-Warshall Algorithm (all pairs)" << endl;
        cout << "3. Bellman-Ford Algorithm (handles negative weights)" << endl;
        cout << "4. Find specific shortest path" << endl;
        cout << "5. Compare algorithm performance" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int source;
                cout << "Masukkan source vertex: ";
                cin >> source;
                
                if (source < 0 || source >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                auto start_time = chrono::high_resolution_clock::now();
                auto [distances, parents] = g.dijkstra(source);
                auto end_time = chrono::high_resolution_clock::now();
                
                cout << "\n=== DIJKSTRA RESULTS ===" << endl;
                cout << "Source vertex: " << source << endl;
                cout << "Shortest distances to all vertices:" << endl;
                
                for (int i = 0; i < vertices; i++) {
                    cout << "To vertex " << i << ": ";
                    if (distances[i] == INT_MAX) {
                        cout << "UNREACHABLE" << endl;
                    } else {
                        cout << distances[i] << endl;
                        // Show path
                        vector<int> path = g.reconstructPath(parents, source, i);
                        cout << "  Path: ";
                        for (int j = 0; j < path.size(); j++) {
                            cout << path[j];
                            if (j < path.size() - 1) cout << " -> ";
                        }
                        cout << endl;
                    }
                }
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Execution time: " << duration.count() << " microseconds" << endl;
                break;
            }
            
            case 2: {
                cout << "\nRunning Floyd-Warshall Algorithm..." << endl;
                auto start_time = chrono::high_resolution_clock::now();
                vector<vector<int>> all_distances = g.floydWarshall();
                auto end_time = chrono::high_resolution_clock::now();
                
                cout << "\n=== FLOYD-WARSHALL FINAL RESULTS ===" << endl;
                g.printMatrix(all_distances, "All Pairs Shortest Distances");
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Execution time: " << duration.count() << " microseconds" << endl;
                break;
            }
            
            case 3: {
                int source;
                cout << "Masukkan source vertex: ";
                cin >> source;
                
                if (source < 0 || source >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                cout << "\nRunning Bellman-Ford Algorithm..." << endl;
                auto start_time = chrono::high_resolution_clock::now();
                auto [distances, no_negative_cycle] = g.bellmanFord(source);
                auto end_time = chrono::high_resolution_clock::now();
                
                cout << "\n=== BELLMAN-FORD RESULTS ===" << endl;
                if (no_negative_cycle) {
                    cout << "No negative cycles detected!" << endl;
                    cout << "Shortest distances from vertex " << source << ":" << endl;
                    for (int i = 0; i < vertices; i++) {
                        cout << "To vertex " << i << ": ";
                        if (distances[i] == INT_MAX) {
                            cout << "UNREACHABLE" << endl;
                        } else {
                            cout << distances[i] << endl;
                        }
                    }
                } else {
                    cout << "NEGATIVE CYCLE DETECTED! No solution exists." << endl;
                }
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Execution time: " << duration.count() << " microseconds" << endl;
                break;
            }
            
            case 4: {
                int source, target;
                cout << "Masukkan source vertex: ";
                cin >> source;
                cout << "Masukkan target vertex: ";
                cin >> target;
                
                if (source < 0 || source >= vertices || target < 0 || target >= vertices) {
                    cout << "Invalid vertex!" << endl;
                    break;
                }
                
                // Use Dijkstra for specific path
                auto [distances, parents] = g.dijkstra(source);
                
                cout << "\n=== SPECIFIC PATH RESULT ===" << endl;
                if (distances[target] == INT_MAX) {
                    cout << "No path from " << source << " to " << target << endl;
                } else {
                    vector<int> path = g.reconstructPath(parents, source, target);
                    printPath(path, distances[target]);
                }
                break;
            }
            
            case 5: {
                cout << "\n=== ALGORITHM PERFORMANCE COMPARISON ===" << endl;
                
                // Test Dijkstra
                auto start_time = chrono::high_resolution_clock::now();
                auto [distances, parents] = g.dijkstra(0);
                auto end_time = chrono::high_resolution_clock::now();
                auto dijkstra_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                // Test Floyd-Warshall
                start_time = chrono::high_resolution_clock::now();
                vector<vector<int>> all_distances = g.floydWarshall();
                end_time = chrono::high_resolution_clock::now();
                auto floyd_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                // Test Bellman-Ford
                start_time = chrono::high_resolution_clock::now();
                auto [bf_distances, no_cycle] = g.bellmanFord(0);
                end_time = chrono::high_resolution_clock::now();
                auto bellman_time = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                
                cout << "Performance Results (from vertex 0):" << endl;
                cout << "Dijkstra:      " << dijkstra_time.count() << " μs (single-source, no negative weights)" << endl;
                cout << "Floyd-Warshall: " << floyd_time.count() << " μs (all-pairs, any weights)" << endl;
                cout << "Bellman-Ford:  " << bellman_time.count() << " μs (single-source, handles negative)" << endl;
                
                cout << "\nTime Complexity:" << endl;
                cout << "Dijkstra:      O((V + E) log V) with binary heap" << endl;
                cout << "Floyd-Warshall: O(V³)" << endl;
                cout << "Bellman-Ford:  O(VE)" << endl;
                
                cout << "\nRecommendations:" << endl;
                cout << "- Use Dijkstra for single-source, non-negative weights" << endl;
                cout << "- Use Floyd-Warshall for all-pairs shortest paths" << endl;
                cout << "- Use Bellman-Ford when negative weights are possible" << endl;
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