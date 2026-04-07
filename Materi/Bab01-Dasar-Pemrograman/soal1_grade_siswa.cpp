#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Input 3 nilai ujian
    int matematika, ipa, bahasa;
    cout << "Masukkan nilai Matematika: ";
    cin >> matematika;
    cout << "Masukkan nilai IPA: ";
    cin >> ipa;
    cout << "Masukkan nilai Bahasa Indonesia: ";
    cin >> bahasa;
    
    // Hitung rata-rata
    double rata = (matematika + ipa + bahasa) / 3.0;
    
    // Tentukan grade
    char grade;
    if (rata >= 90) {
        grade = 'A';
    } else if (rata >= 80) {
        grade = 'B';
    } else if (rata >= 70) {
        grade = 'C';
    } else {
        grade = 'D';
    }
    
    // Output hasil
    cout << fixed << setprecision(2);
    cout << "Rata-rata: " << rata << endl;
    cout << "Grade: " << grade << endl;
    
    return 0;
}