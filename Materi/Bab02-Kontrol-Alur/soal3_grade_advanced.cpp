#include <bits/stdc++.h>
using namespace std;

char hitungGrade(double nilaiAkhir) {
    if (nilaiAkhir >= 85) return 'A';
    else if (nilaiAkhir >= 75) return 'B';
    else if (nilaiAkhir >= 65) return 'C';
    else if (nilaiAkhir >= 60) return 'D';
    else return 'F';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    double tugas, uts, uas;
    cout << "Masukkan nilai Tugas: ";
    cin >> tugas;
    cout << "Masukkan nilai UTS: ";
    cin >> uts;
    cout << "Masukkan nilai UAS: ";
    cin >> uas;
    
    // Hitung nilai akhir dengan bobot
    double nilaiAkhir = (tugas * 0.3) + (uts * 0.3) + (uas * 0.4);
    
    // Cek syarat kelulusan: nilai akhir >= 60 DAN UAS >= 45
    bool lulus = (nilaiAkhir >= 60) && (uas >= 45);
    
    // Tentukan grade
    char grade = hitungGrade(nilaiAkhir);
    
    // Output hasil
    cout << fixed << setprecision(2);
    cout << "\n=== HASIL EVALUASI ===" << endl;
    cout << "Nilai Akhir: " << nilaiAkhir << endl;
    cout << "Grade: " << grade << endl;
    
    if (lulus) {
        cout << "Status: LULUS" << endl;
        cout << "Selamat! Anda berhasil lulus mata kuliah ini." << endl;
    } else {
        cout << "Status: TIDAK LULUS" << endl;
        if (nilaiAkhir < 60) {
            cout << "Alasan: Nilai akhir kurang dari 60" << endl;
        } else if (uas < 45) {
            cout << "Alasan: Nilai UAS kurang dari 45" << endl;
        }
    }
    
    // Bonus: Analisis performa
    cout << "\n=== ANALISIS PERFORMA ===" << endl;
    cout << "Tugas (30%): " << tugas << " → " << tugas * 0.3 << endl;
    cout << "UTS (30%): " << uts << " → " << uts * 0.3 << endl;
    cout << "UAS (40%): " << uas << " → " << uas * 0.4 << endl;
    
    return 0;
}