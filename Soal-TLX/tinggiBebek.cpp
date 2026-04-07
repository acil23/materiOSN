#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Template ADVANCED - dengan optimasi
    
    long long n;
    cin >> n;

    long long a[n];
    
    for(long long i = 0; i < n; i++) {
        cin >> a[i];
    }

    // reverse the array
    reverse(a, a + n);

    // print the reversed array
    for(long long i = 0; i < n; i++) {
        cout << a[i] << "\n";
    }
    
    return 0;
}