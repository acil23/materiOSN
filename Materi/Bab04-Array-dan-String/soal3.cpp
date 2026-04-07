#include <bits/stdc++.h>
using namespace std;

// Fungsi untuk menampilkan matriks
void displayMatrix(int matrix[][100], int rows, int cols, const string& title) {
    cout << "\n" << title << ":" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(6) << matrix[i][j];
        }
        cout << endl;
    }
}

// Fungsi untuk menghitung sum diagonal utama
int primaryDiagonalSum(int matrix[][100], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += matrix[i][i];
    }
    return sum;
}

// Fungsi untuk menghitung sum diagonal sekunder
int secondaryDiagonalSum(int matrix[][100], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += matrix[i][n - 1 - i];
    }
    return sum;
}

// Fungsi untuk menghitung sum di atas diagonal utama
int abovePrimaryDiagonalSum(int matrix[][100], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

// Fungsi untuk menghitung sum di bawah diagonal utama
int belowPrimaryDiagonalSum(int matrix[][100], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

// Fungsi untuk transpose matriks
void transposeMatrix(int matrix[][100], int transposed[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

// Fungsi untuk rotasi matriks 90 derajat searah jarum jam
void rotateMatrix90(int matrix[][100], int rotated[][100], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            rotated[j][n - 1 - i] = matrix[i][j];
        }
    }
}

// Fungsi untuk spiral traversal
void spiralTraversal(int matrix[][100], int rows, int cols) {
    cout << "\nSpiral Traversal: ";
    int top = 0, bottom = rows - 1;
    int left = 0, right = cols - 1;
    
    while (top <= bottom && left <= right) {
        // Traverse right
        for (int i = left; i <= right; i++) {
            cout << matrix[top][i] << " ";
        }
        top++;
        
        // Traverse down
        for (int i = top; i <= bottom; i++) {
            cout << matrix[i][right] << " ";
        }
        right--;
        
        // Traverse left
        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                cout << matrix[bottom][i] << " ";
            }
            bottom--;
        }
        
        // Traverse up
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                cout << matrix[i][left] << " ";
            }
            left++;
        }
    }
    cout << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int rows, cols;
    cout << "=== MATRIX DIAGONAL PROCESSOR ===" << endl;
    cout << "Masukkan dimensi matriks (rows cols): ";
    cin >> rows >> cols;
    
    int matrix[100][100];
    
    cout << "Masukkan elemen matriks:" << endl;
    for (int i = 0; i < rows; i++) {
        cout << "Baris " << i + 1 << ": ";
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }
    
    // Tampilkan matriks asli
    displayMatrix(matrix, rows, cols, "Matriks Original");
    
    // Menu operasi
    int choice;
    while (true) {
        cout << "\nOperasi yang tersedia:" << endl;
        cout << "1. Analisis diagonal (khusus matriks persegi)" << endl;
        cout << "2. Transpose matriks" << endl;
        cout << "3. Rotasi 90° (khusus matriks persegi)" << endl;
        cout << "4. Spiral traversal" << endl;
        cout << "5. Statistik matriks" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                if (rows != cols) {
                    cout << "Error: Analisis diagonal hanya untuk matriks persegi!" << endl;
                    break;
                }
                
                int primary_sum = primaryDiagonalSum(matrix, rows);
                int secondary_sum = secondaryDiagonalSum(matrix, rows);
                int above_primary = abovePrimaryDiagonalSum(matrix, rows);
                int below_primary = belowPrimaryDiagonalSum(matrix, rows);
                
                cout << "\n=== ANALISIS DIAGONAL ===" << endl;
                cout << "Sum diagonal utama: " << primary_sum << endl;
                cout << "Sum diagonal sekunder: " << secondary_sum << endl;
                cout << "Sum di atas diagonal utama: " << above_primary << endl;
                cout << "Sum di bawah diagonal utama: " << below_primary << endl;
                
                // Tampilkan elemen diagonal
                cout << "\nElemen diagonal utama: ";
                for (int i = 0; i < rows; i++) {
                    cout << matrix[i][i] << " ";
                }
                cout << endl;
                
                cout << "Elemen diagonal sekunder: ";
                for (int i = 0; i < rows; i++) {
                    cout << matrix[i][rows - 1 - i] << " ";
                }
                cout << endl;
                break;
            }
            
            case 2: {
                int transposed[100][100];
                transposeMatrix(matrix, transposed, rows, cols);
                displayMatrix(transposed, cols, rows, "Matriks Transpose");
                break;
            }
            
            case 3: {
                if (rows != cols) {
                    cout << "Error: Rotasi hanya untuk matriks persegi!" << endl;
                    break;
                }
                
                int rotated[100][100];
                rotateMatrix90(matrix, rotated, rows);
                displayMatrix(rotated, rows, cols, "Matriks setelah Rotasi 90°");
                break;
            }
            
            case 4: {
                spiralTraversal(matrix, rows, cols);
                break;
            }
            
            case 5: {
                int sum = 0, min_val = matrix[0][0], max_val = matrix[0][0];
                int min_row = 0, min_col = 0, max_row = 0, max_col = 0;
                
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        sum += matrix[i][j];
                        
                        if (matrix[i][j] < min_val) {
                            min_val = matrix[i][j];
                            min_row = i;
                            min_col = j;
                        }
                        
                        if (matrix[i][j] > max_val) {
                            max_val = matrix[i][j];
                            max_row = i;
                            max_col = j;
                        }
                    }
                }
                
                double average = (double)sum / (rows * cols);
                
                cout << "\n=== STATISTIK MATRIKS ===" << endl;
                cout << "Dimensi: " << rows << " x " << cols << endl;
                cout << "Total elemen: " << rows * cols << endl;
                cout << "Sum semua elemen: " << sum << endl;
                cout << "Rata-rata: " << fixed << setprecision(2) << average << endl;
                cout << "Nilai minimum: " << min_val << " pada posisi (" << min_row << ", " << min_col << ")" << endl;
                cout << "Nilai maksimum: " << max_val << " pada posisi (" << max_row << ", " << max_col << ")" << endl;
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