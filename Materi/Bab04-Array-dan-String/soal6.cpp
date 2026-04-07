#include <bits/stdc++.h>
using namespace std;

// Struktur untuk menyimpan koordinat
struct Point {
    int row, col;
    Point(int r = 0, int c = 0) : row(r), col(c) {}
    
    // Operator comparison untuk priority queue
    bool operator<(const Point& other) const {
        if (row != other.row) return row < other.row;
        return col < other.col;
    }
};

// Arah pergerakan: atas, bawah, kiri, kanan
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
string direction_names[] = {"UP", "DOWN", "LEFT", "RIGHT"};

// Cek apakah koordinat valid
bool isValid(int row, int col, int rows, int cols) {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

// Tampilkan matriks dengan path yang ditemukan
void displayMatrixWithPath(int matrix[][50], int rows, int cols, const vector<Point>& path) {
    // Buat matriks sementara untuk menandai path
    bool is_path[50][50] = {false};
    for (const Point& p : path) {
        is_path[p.row][p.col] = true;
    }
    
    cout << "\nMatriks dengan path (path ditandai dengan *):" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (is_path[i][j]) {
                cout << setw(4) << "*" << matrix[i][j];
            } else {
                cout << setw(5) << matrix[i][j];
            }
        }
        cout << endl;
    }
}

// BFS untuk mencari shortest path
vector<Point> findShortestPath(int matrix[][50], int rows, int cols, 
                              Point start, Point end, bool avoid_obstacles = false, int obstacle_val = 0) {
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<Point>> parent(rows, vector<Point>(cols, Point(-1, -1)));
    queue<Point> q;
    
    q.push(start);
    visited[start.row][start.col] = true;
    
    while (!q.empty()) {
        Point current = q.front();
        q.pop();
        
        if (current.row == end.row && current.col == end.col) {
            // Reconstruct path
            vector<Point> path;
            Point p = end;
            
            while (!(p.row == start.row && p.col == start.col)) {
                path.push_back(p);
                p = parent[p.row][p.col];
            }
            path.push_back(start);
            
            reverse(path.begin(), path.end());
            return path;
        }
        
        // Explore neighbors
        for (int dir = 0; dir < 4; dir++) {
            int new_row = current.row + dr[dir];
            int new_col = current.col + dc[dir];
            
            if (isValid(new_row, new_col, rows, cols) && 
                !visited[new_row][new_col] &&
                (!avoid_obstacles || matrix[new_row][new_col] != obstacle_val)) {
                
                visited[new_row][new_col] = true;
                parent[new_row][new_col] = current;
                q.push(Point(new_row, new_col));
            }
        }
    }
    
    return vector<Point>(); // Path not found
}

// DFS untuk mencari semua path (dibatasi depth untuk efficiency)
void findAllPathsDFS(int matrix[][50], int rows, int cols, Point current, Point end,
                    vector<Point>& current_path, vector<vector<Point>>& all_paths,
                    vector<vector<bool>>& visited, int max_depth, bool avoid_obstacles = false, int obstacle_val = 0) {
    
    if (current_path.size() > max_depth) return; // Batasi depth
    
    if (current.row == end.row && current.col == end.col) {
        all_paths.push_back(current_path);
        return;
    }
    
    for (int dir = 0; dir < 4; dir++) {
        int new_row = current.row + dr[dir];
        int new_col = current.col + dc[dir];
        
        if (isValid(new_row, new_col, rows, cols) && 
            !visited[new_row][new_col] &&
            (!avoid_obstacles || matrix[new_row][new_col] != obstacle_val)) {
            
            visited[new_row][new_col] = true;
            current_path.push_back(Point(new_row, new_col));
            
            findAllPathsDFS(matrix, rows, cols, Point(new_row, new_col), end,
                           current_path, all_paths, visited, max_depth, avoid_obstacles, obstacle_val);
            
            // Backtrack
            current_path.pop_back();
            visited[new_row][new_col] = false;
        }
    }
}

// Cari path dengan cost minimum (weighted path)
int findMinCostPath(int matrix[][50], int rows, int cols, Point start, Point end) {
    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
    priority_queue<pair<int, Point>, vector<pair<int, Point>>, greater<pair<int, Point>>> pq;
    
    dist[start.row][start.col] = matrix[start.row][start.col];
    pq.push({matrix[start.row][start.col], start});
    
    while (!pq.empty()) {
        int current_dist = pq.top().first;
        Point current = pq.top().second;
        pq.pop();
        
        if (current.row == end.row && current.col == end.col) {
            return current_dist;
        }
        
        if (current_dist > dist[current.row][current.col]) continue;
        
        for (int dir = 0; dir < 4; dir++) {
            int new_row = current.row + dr[dir];
            int new_col = current.col + dc[dir];
            
            if (isValid(new_row, new_col, rows, cols)) {
                int new_dist = current_dist + matrix[new_row][new_col];
                
                if (new_dist < dist[new_row][new_col]) {
                    dist[new_row][new_col] = new_dist;
                    pq.push({new_dist, Point(new_row, new_col)});
                }
            }
        }
    }
    
    return -1; // No path found
}

// Cari area terbesar dengan nilai sama (flood fill)
int floodFillArea(int matrix[][50], int rows, int cols, int start_row, int start_col, 
                  vector<vector<bool>>& visited) {
    if (visited[start_row][start_col]) return 0;
    
    int target_value = matrix[start_row][start_col];
    queue<Point> q;
    q.push(Point(start_row, start_col));
    visited[start_row][start_col] = true;
    
    int area = 0;
    
    while (!q.empty()) {
        Point current = q.front();
        q.pop();
        area++;
        
        for (int dir = 0; dir < 4; dir++) {
            int new_row = current.row + dr[dir];
            int new_col = current.col + dc[dir];
            
            if (isValid(new_row, new_col, rows, cols) && 
                !visited[new_row][new_col] && 
                matrix[new_row][new_col] == target_value) {
                
                visited[new_row][new_col] = true;
                q.push(Point(new_row, new_col));
            }
        }
    }
    
    return area;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int rows, cols;
    int matrix[50][50];
    
    cout << "=== 2D ARRAY PATH FINDER ===" << endl;
    cout << "Masukkan dimensi matriks (rows cols): ";
    cin >> rows >> cols;
    
    cout << "Masukkan elemen matriks:" << endl;
    for (int i = 0; i < rows; i++) {
        cout << "Baris " << i + 1 << ": ";
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }
    
    // Tampilkan matriks
    cout << "\nMatriks:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(5) << matrix[i][j];
        }
        cout << endl;
    }
    
    int choice;
    while (true) {
        cout << "\n=== MENU PATH FINDING ===" << endl;
        cout << "1. Shortest Path (BFS)" << endl;
        cout << "2. All Possible Paths (DFS - limited)" << endl;
        cout << "3. Minimum Cost Path (Dijkstra)" << endl;
        cout << "4. Path dengan obstacle avoidance" << endl;
        cout << "5. Flood Fill - cari area terbesar" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int start_row, start_col, end_row, end_col;
                cout << "Masukkan koordinat start (row col): ";
                cin >> start_row >> start_col;
                cout << "Masukkan koordinat end (row col): ";
                cin >> end_row >> end_col;
                
                // Validasi koordinat
                if (!isValid(start_row, start_col, rows, cols) || 
                    !isValid(end_row, end_col, rows, cols)) {
                    cout << "Koordinat tidak valid!" << endl;
                    break;
                }
                
                Point start(start_row, start_col);
                Point end(end_row, end_col);
                
                vector<Point> path = findShortestPath(matrix, rows, cols, start, end);
                
                if (path.empty()) {
                    cout << "Path tidak ditemukan!" << endl;
                } else {
                    cout << "Shortest path ditemukan (panjang: " << path.size() << " langkah)" << endl;
                    cout << "Path: ";
                    for (int i = 0; i < path.size(); i++) {
                        cout << "(" << path[i].row << "," << path[i].col << ")";
                        if (i < path.size() - 1) cout << " -> ";
                    }
                    cout << endl;
                    
                    displayMatrixWithPath(matrix, rows, cols, path);
                }
                break;
            }
            
            case 2: {
                int start_row, start_col, end_row, end_col;
                cout << "Masukkan koordinat start (row col): ";
                cin >> start_row >> start_col;
                cout << "Masukkan koordinat end (row col): ";
                cin >> end_row >> end_col;
                
                if (!isValid(start_row, start_col, rows, cols) || 
                    !isValid(end_row, end_col, rows, cols)) {
                    cout << "Koordinat tidak valid!" << endl;
                    break;
                }
                
                Point start(start_row, start_col);
                Point end(end_row, end_col);
                
                vector<vector<Point>> all_paths;
                vector<Point> current_path = {start};
                vector<vector<bool>> visited(rows, vector<bool>(cols, false));
                visited[start_row][start_col] = true;
                
                int max_depth = min(20, rows * cols); // Batasi untuk efisiensi
                findAllPathsDFS(matrix, rows, cols, start, end, current_path, 
                               all_paths, visited, max_depth);
                
                if (all_paths.empty()) {
                    cout << "Tidak ada path yang ditemukan!" << endl;
                } else {
                    cout << "Ditemukan " << all_paths.size() << " path(s):" << endl;
                    
                    for (int i = 0; i < min(5, (int)all_paths.size()); i++) {
                        cout << "Path " << i + 1 << " (panjang: " << all_paths[i].size() << "): ";
                        for (int j = 0; j < all_paths[i].size(); j++) {
                            cout << "(" << all_paths[i][j].row << "," << all_paths[i][j].col << ")";
                            if (j < all_paths[i].size() - 1) cout << " -> ";
                        }
                        cout << endl;
                    }
                    
                    if (all_paths.size() > 5) {
                        cout << "... dan " << all_paths.size() - 5 << " path lainnya" << endl;
                    }
                }
                break;
            }
            
            case 3: {
                int start_row, start_col, end_row, end_col;
                cout << "Masukkan koordinat start (row col): ";
                cin >> start_row >> start_col;
                cout << "Masukkan koordinat end (row col): ";
                cin >> end_row >> end_col;
                
                if (!isValid(start_row, start_col, rows, cols) || 
                    !isValid(end_row, end_col, rows, cols)) {
                    cout << "Koordinat tidak valid!" << endl;
                    break;
                }
                
                Point start(start_row, start_col);
                Point end(end_row, end_col);
                
                int min_cost = findMinCostPath(matrix, rows, cols, start, end);
                
                if (min_cost == -1) {
                    cout << "Path tidak ditemukan!" << endl;
                } else {
                    cout << "Minimum cost path dari (" << start_row << "," << start_col 
                         << ") ke (" << end_row << "," << end_col << ")" << endl;
                    cout << "Total cost: " << min_cost << endl;
                }
                break;
            }
            
            case 4: {
                int obstacle_val;
                cout << "Masukkan nilai yang dianggap obstacle: ";
                cin >> obstacle_val;
                
                int start_row, start_col, end_row, end_col;
                cout << "Masukkan koordinat start (row col): ";
                cin >> start_row >> start_col;
                cout << "Masukkan koordinat end (row col): ";
                cin >> end_row >> end_col;
                
                if (!isValid(start_row, start_col, rows, cols) || 
                    !isValid(end_row, end_col, rows, cols)) {
                    cout << "Koordinat tidak valid!" << endl;
                    break;
                }
                
                Point start(start_row, start_col);
                Point end(end_row, end_col);
                
                vector<Point> path = findShortestPath(matrix, rows, cols, start, end, true, obstacle_val);
                
                if (path.empty()) {
                    cout << "Path tidak ditemukan (mungkin terblokir obstacle)!" << endl;
                } else {
                    cout << "Path dengan obstacle avoidance ditemukan!" << endl;
                    cout << "Panjang path: " << path.size() << " langkah" << endl;
                    cout << "Obstacle value: " << obstacle_val << endl;
                    
                    displayMatrixWithPath(matrix, rows, cols, path);
                }
                break;
            }
            
            case 5: {
                vector<vector<bool>> visited(rows, vector<bool>(cols, false));
                map<int, int> value_areas;
                
                cout << "\n=== FLOOD FILL ANALYSIS ===" << endl;
                
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        if (!visited[i][j]) {
                            int area = floodFillArea(matrix, rows, cols, i, j, visited);
                            int value = matrix[i][j];
                            value_areas[value] = max(value_areas[value], area);
                        }
                    }
                }
                
                cout << "Area terbesar untuk setiap nilai:" << endl;
                int largest_area = 0;
                int largest_value = 0;
                
                for (auto& pair : value_areas) {
                    cout << "Nilai " << pair.first << ": area maksimal = " << pair.second << endl;
                    if (pair.second > largest_area) {
                        largest_area = pair.second;
                        largest_value = pair.first;
                    }
                }
                
                cout << "\nArea terbesar di seluruh matriks:" << endl;
                cout << "Nilai: " << largest_value << ", Area: " << largest_area << " sel" << endl;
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