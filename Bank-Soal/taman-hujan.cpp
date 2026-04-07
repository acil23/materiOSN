#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <iomanip>

using namespace std;

// Structure untuk menyimpan informasi edge/jalan
struct Edge {
    int to;        // wahana tujuan
    int time;      // waktu tempuh (Hr)
    int weather;   // tipe cuaca (Zi: 1=tidak hujan, 2=selalu bisa)
};

// Structure untuk Dijkstra state
struct State {
    int wahana;    // wahana saat ini
    int time;      // total waktu tempuh
    bool raining;  // status cuaca (true = hujan, false = tidak hujan)
    
    // Comparator untuk priority queue (min-heap berdasarkan time)
    bool operator>(const State& other) const {
        return time > other.time;
    }
};

class TamanHujanSolver {
private:
    int N, M;  // jumlah wahana dan jalan
    vector<vector<Edge>> graph;  // adjacency list
    
    // Weather patterns untuk setiap prakiran cuaca
    vector<vector<bool>> weather_patterns;
    vector<int> pattern_lengths;
    
public:
    void input() {
        cout << "=== INPUT TAMAN HUJAN PROBLEM ===" << endl;
        
        // Input N dan M
        cout << "Masukkan N (wahana) dan M (jalan): ";
        cin >> N >> M;
        
        graph.resize(N + 1);  // index 1-based
        
        cout << "\nMasukkan " << M << " jalan (Ui Vi Wi Zi):" << endl;
        cout << "Ui Vi = wahana awal->tujuan, Wi = waktu, Zi = tipe cuaca" << endl;
        
        for (int i = 0; i < M; i++) {
            int u, v, w, z;
            cin >> u >> v >> w >> z;
            
            // Bidirectional edge (jalan 2 arah)
            graph[u].push_back({v, w, z});
            graph[v].push_back({u, w, z});
            
            cout << "Jalan " << i+1 << ": " << u << " <-> " << v 
                 << ", waktu=" << w << ", cuaca=" << z << endl;
        }
        
        // Input weather patterns
        cout << "\nMasukkan jumlah prakiran cuaca: ";
        int num_patterns;
        cin >> num_patterns;
        
        weather_patterns.resize(num_patterns);
        pattern_lengths.resize(num_patterns);
        
        for (int i = 0; i < num_patterns; i++) {
            cout << "\nPrakiran cuaca " << i+1 << ":" << endl;
            cout << "Masukkan T" << i+1 << " (panjang pola): ";
            cin >> pattern_lengths[i];
            
            cout << "Masukkan pola cuaca (" << pattern_lengths[i] << " detik):" << endl;
            cout << "1=hujan, 0=tidak hujan: ";
            
            weather_patterns[i].resize(pattern_lengths[i]);
            for (int j = 0; j < pattern_lengths[i]; j++) {
                int weather;
                cin >> weather;
                weather_patterns[i][j] = (weather == 1);  // true = hujan
            }
            
            // Show pattern
            cout << "Pola: ";
            for (int j = 0; j < pattern_lengths[i]; j++) {
                cout << (weather_patterns[i][j] ? "🌧️" : "☀️") << " ";
            }
            cout << endl;
        }
    }
    
    bool canTravel(int edge_type, bool currently_raining) {
        /*
        Edge types:
        1 = Bisa dilalui hanya ketika TIDAK hujan
        2 = Selalu bisa dilalui (terpas dari hujan)
        */
        
        if (edge_type == 2) {
            return true;  // Selalu bisa lewat
        } else if (edge_type == 1) {
            return !currently_raining;  // Hanya bisa lewat kalau tidak hujan
        }
        
        return false;
    }
    
    bool isRaining(int time_point, int pattern_id) {
        if (pattern_id >= weather_patterns.size()) return false;
        
        int pattern_len = pattern_lengths[pattern_id];
        int time_in_cycle = time_point % pattern_len;
        
        return weather_patterns[pattern_id][time_in_cycle];
    }
    
    int dijkstra(int pattern_id) {
        cout << "\n=== DIJKSTRA ALGORITHM EXECUTION ===" << endl;
        cout << "Menggunakan prakiran cuaca " << pattern_id + 1 << endl;
        
        // dist[wahana][time_mod] = minimum time to reach wahana at time%cycle
        int cycle_len = pattern_lengths[pattern_id];
        vector<vector<int>> dist(N + 1, vector<int>(cycle_len, INT_MAX));
        
        priority_queue<State, vector<State>, greater<State>> pq;
        
        // Starting state: wahana 1, waktu 0
        pq.push({1, 0, isRaining(0, pattern_id)});
        dist[1][0] = 0;
        
        cout << "Start: Wahana 1, waktu 0, cuaca " 
             << (isRaining(0, pattern_id) ? "🌧️" : "☀️") << endl;
        
        while (!pq.empty()) {
            State current = pq.top();
            pq.pop();
            
            int curr_wahana = current.wahana;
            int curr_time = current.time;
            bool curr_raining = current.raining;
            
            // Skip jika sudah ada jalur yang lebih baik
            int time_mod = curr_time % cycle_len;
            if (curr_time > dist[curr_wahana][time_mod]) {
                continue;
            }
            
            cout << "Processing: Wahana " << curr_wahana 
                 << ", waktu " << curr_time 
                 << ", cuaca " << (curr_raining ? "🌧️" : "☀️") << endl;
            
            // Jika sampai di wahana N, return hasilnya
            if (curr_wahana == N) {
                cout << "🎯 REACHED TARGET! Waktu total: " << curr_time << endl;
                return curr_time;
            }
            
            // Explore semua jalan dari wahana saat ini
            for (const Edge& edge : graph[curr_wahana]) {
                int next_wahana = edge.to;
                int travel_time = edge.time;
                int edge_type = edge.weather;
                
                // Cek apakah bisa lewat jalan ini dengan cuaca saat ini
                if (!canTravel(edge_type, curr_raining)) {
                    cout << "  ❌ Tidak bisa lewat ke wahana " << next_wahana 
                         << " (tipe jalan " << edge_type << ", hujan=" << curr_raining << ")" << endl;
                    continue;
                }
                
                int new_time = curr_time + travel_time;
                int new_time_mod = new_time % cycle_len;
                bool new_raining = isRaining(new_time, pattern_id);
                
                // Update jika menemukan jalur yang lebih baik
                if (new_time < dist[next_wahana][new_time_mod]) {
                    dist[next_wahana][new_time_mod] = new_time;
                    pq.push({next_wahana, new_time, new_raining});
                    
                    cout << "  ✅ Update: Wahana " << next_wahana 
                         << ", waktu baru " << new_time
                         << ", cuaca baru " << (new_raining ? "🌧️" : "☀️") << endl;
                }
            }
        }
        
        cout << "❌ TIDAK ADA JALUR KE WAHANA " << N << endl;
        return -1;  // Tidak ada jalur
    }
    
    void solve() {
        cout << "\n=== SOLVING TAMAN HUJAN ===" << endl;
        
        for (int i = 0; i < weather_patterns.size(); i++) {
            cout << "\n--- Prakiran Cuaca " << i + 1 << " ---" << endl;
            
            int result = dijkstra(i);
            
            if (result == -1) {
                cout << "Hasil: -1 (tidak ada jalur)" << endl;
            } else {
                cout << "Hasil: " << result << " detik" << endl;
            }
        }
    }
    
    void demonstrateAlgorithm() {
        cout << "\n=== PENJELASAN ALGORITMA ===" << endl;
        cout << "1. 🎯 Problem: Modified Shortest Path dengan kondisi cuaca" << endl;
        cout << "2. 🧠 Algoritma: Dijkstra dengan state expansion" << endl;
        cout << "3. 📊 State: (wahana, waktu % cycle_length)" << endl;
        cout << "4. 🔄 Transisi: Cek apakah jalan bisa dilalui sesuai cuaca" << endl;
        cout << "5. ⚡ Kompleksitas: O((N + M) * cycle_length * log(states))" << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "🌧️ TAMAN HUJAN PROBLEM SOLVER 🌧️" << endl;
    cout << "=================================" << endl;
    
    TamanHujanSolver solver;
    
    solver.demonstrateAlgorithm();
    solver.input();
    solver.solve();
    
    return 0;
}