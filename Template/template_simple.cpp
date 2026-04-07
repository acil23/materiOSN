#include <iostream>
using namespace std;

int main() {
    // Template SEDERHANA - tanpa optimasi
    
    int n;
    cin >> n;
    
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cout << x * 2 << "\n";
    }
    
    return 0;
}