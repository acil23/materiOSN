#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int totalDetik;
    cin >> totalDetik;
    
    // Konversi detik ke jam:menit:detik
    int jam = totalDetik / 3600;        // 1 jam = 3600 detik
    int sisaDetik = totalDetik % 3600;   
    int menit = sisaDetik / 60;         // 1 menit = 60 detik
    int detik = sisaDetik % 60;
    
    // Output dengan format HH:MM:SS (dengan leading zero)
    cout << setfill('0');  // Untuk padding dengan 0
    cout << setw(2) << jam << ":"
         << setw(2) << menit << ":"
         << setw(2) << detik << endl;
    
    return 0;
}