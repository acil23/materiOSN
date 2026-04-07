#include <bits/stdc++.h>
using namespace std;

void pola1_segitigaAngka(int n) {
    cout << "Pola 1: Segitiga Angka" << endl;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}

void pola2_diamondBintang(int n) {
    cout << "Pola 2: Diamond Bintang" << endl;
    
    // Bagian atas (termasuk tengah)
    for (int i = 1; i <= n; i++) {
        // Spasi di depan
        for (int j = 1; j <= n - i; j++) {
            cout << " ";
        }
        // Bintang
        for (int k = 1; k <= 2 * i - 1; k++) {
            cout << "*";
        }
        cout << endl;
    }
    
    // Bagian bawah
    for (int i = n - 1; i >= 1; i--) {
        // Spasi di depan
        for (int j = 1; j <= n - i; j++) {
            cout << " ";
        }
        // Bintang
        for (int k = 1; k <= 2 * i - 1; k++) {
            cout << "*";
        }
        cout << endl;
    }
}

void pola3_pascalTriangle(int n) {
    cout << "Pola 3: Pascal Triangle" << endl;
    
    for (int i = 0; i < n; i++) {
        // Spasi untuk centering
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        
        // Hitung dan print nilai Pascal
        int val = 1;
        for (int j = 0; j <= i; j++) {
            cout << val << " ";
            val = val * (i - j) / (j + 1);
        }
        cout << endl;
    }
}

void pola4_spiralNumbers(int n) {
    cout << "Pola 4: Spiral Numbers" << endl;
    
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    
    int top = 0, bottom = n - 1, left = 0, right = n - 1;
    int num = 1;
    
    while (top <= bottom && left <= right) {
        // Isi baris atas
        for (int i = left; i <= right; i++) {
            matrix[top][i] = num++;
        }
        top++;
        
        // Isi kolom kanan
        for (int i = top; i <= bottom; i++) {
            matrix[i][right] = num++;
        }
        right--;
        
        // Isi baris bawah
        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                matrix[bottom][i] = num++;
            }
            bottom--;
        }
        
        // Isi kolom kiri
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                matrix[i][left] = num++;
            }
            left++;
        }
    }
    
    // Print matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << setw(3) << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

void pola5_hollowRectangle(int rows, int cols) {
    cout << "Pola 5: Hollow Rectangle (" << rows << "x" << cols << ")" << endl;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                cout << "* ";
            } else {
                cout << "  ";
            }
        }
        cout << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int jenisPola, n;
    
    cout << "=== PATTERN GENERATOR ===" << endl;
    cout << "Pilih pola:" << endl;
    cout << "1. Segitiga Angka" << endl;
    cout << "2. Diamond Bintang" << endl;
    cout << "3. Pascal Triangle" << endl;
    cout << "4. Spiral Numbers" << endl;
    cout << "5. Hollow Rectangle" << endl;
    cout << "Pilihan (1-5): ";
    cin >> jenisPola;
    
    if (jenisPola < 1 || jenisPola > 5) {
        cout << "Pilihan tidak valid!" << endl;
        return 0;
    }
    
    cout << "Masukkan ukuran n: ";
    cin >> n;
    
    if (n <= 0 || n > 20) {
        cout << "Ukuran harus 1-20!" << endl;
        return 0;
    }
    
    cout << endl;
    
    switch (jenisPola) {
        case 1:
            pola1_segitigaAngka(n);
            break;
        case 2:
            pola2_diamondBintang(n);
            break;
        case 3:
            pola3_pascalTriangle(n);
            break;
        case 4:
            pola4_spiralNumbers(n);
            break;
        case 5:
            int cols;
            cout << "Masukkan lebar (cols): ";
            cin >> cols;
            pola5_hollowRectangle(n, cols);
            break;
    }
    
    return 0;
}