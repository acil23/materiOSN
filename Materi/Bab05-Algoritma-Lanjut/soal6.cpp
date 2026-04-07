#include <bits/stdc++.h>
using namespace std;

// Prime Generator implementing various number theory algorithms
class PrimeGenerator {
private:
    vector<bool> is_prime;
    vector<int> primes;
    vector<int> spf; // Smallest Prime Factor
    
public:
    // Problem 1: Sieve of Eratosthenes
    void sieveOfEratosthenes(int n) {
        cout << "\n=== SIEVE OF ERATOSTHENES ===" << endl;
        cout << "Finding all primes up to " << n << endl;
        
        is_prime.assign(n + 1, true);
        is_prime[0] = is_prime[1] = false;
        
        cout << "\nSieving process:" << endl;
        cout << "Step | Prime | Marking multiples" << endl;
        cout << "-----|-------|------------------" << endl;
        
        int step = 1;
        for (int i = 2; i * i <= n; i++) {
            if (is_prime[i]) {
                cout << setw(4) << step++ << " | " << setw(5) << i << " | ";
                
                vector<int> marked;
                for (int j = i * i; j <= n; j += i) {
                    if (is_prime[j]) {
                        is_prime[j] = false;
                        marked.push_back(j);
                        if (marked.size() <= 10) {
                            cout << j << " ";
                        }
                    }
                }
                if (marked.size() > 10) {
                    cout << "... (+" << marked.size() - 10 << " more)";
                }
                cout << endl;
            }
        }
        
        // Collect primes
        primes.clear();
        for (int i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.push_back(i);
            }
        }
        
        cout << "\nPrimes found: " << primes.size() << endl;
        cout << "First 20 primes: ";
        for (int i = 0; i < min(20, (int)primes.size()); i++) {
            cout << primes[i] << " ";
        }
        if (primes.size() > 20) {
            cout << "...";
        }
        cout << endl;
    }
    
    // Problem 2: Segmented Sieve (for large ranges)
    vector<int> segmentedSieve(long long left, long long right) {
        cout << "\n=== SEGMENTED SIEVE ===" << endl;
        cout << "Finding primes in range [" << left << ", " << right << "]" << endl;
        
        // First find primes up to sqrt(right)
        int limit = sqrt(right) + 1;
        sieveOfEratosthenes(limit);
        
        cout << "\nUsing " << primes.size() << " base primes for segmentation" << endl;
        
        // Create boolean array for the segment
        vector<bool> segment_prime(right - left + 1, true);
        
        cout << "\nSegmented sieving process:" << endl;
        cout << "Prime | Start | Multiples marked" << endl;
        cout << "------|-------|------------------" << endl;
        
        for (int prime : primes) {
            // Find the first multiple of prime in [left, right]
            long long start = max((long long)prime * prime, (left + prime - 1) / prime * prime);
            
            cout << setw(5) << prime << " | " << setw(5) << start << " | ";
            
            vector<long long> marked;
            for (long long j = start; j <= right; j += prime) {
                segment_prime[j - left] = false;
                marked.push_back(j);
                if (marked.size() <= 8) {
                    cout << j << " ";
                }
            }
            if (marked.size() > 8) {
                cout << "... (+" << marked.size() - 8 << " more)";
            }
            cout << endl;
        }
        
        // Collect primes in segment
        vector<int> segment_primes;
        for (long long i = left; i <= right; i++) {
            if (i < 2) continue;
            if (segment_prime[i - left]) {
                segment_primes.push_back(i);
            }
        }
        
        return segment_primes;
    }
    
    // Problem 3: Miller-Rabin Primality Test
    long long modularExponentiation(long long base, long long exp, long long mod) {
        long long result = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) {
                result = (__int128)result * base % mod;
            }
            base = (__int128)base * base % mod;
            exp >>= 1;
        }
        return result;
    }
    
    bool millerRabinTest(long long n, long long a) {
        if (n <= 1) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        
        // Write n-1 as d * 2^r
        long long d = n - 1;
        int r = 0;
        while (d % 2 == 0) {
            d /= 2;
            r++;
        }
        
        cout << "  Testing with witness a=" << a << endl;
        cout << "  n-1 = " << d << " * 2^" << r << endl;
        
        // Compute a^d mod n
        long long x = modularExponentiation(a, d, n);
        cout << "  a^d mod n = " << x << endl;
        
        if (x == 1 || x == n - 1) {
            cout << "  -> PASS (x == 1 or x == n-1)" << endl;
            return true;
        }
        
        // Square x repeatedly
        for (int i = 0; i < r - 1; i++) {
            x = (__int128)x * x % n;
            cout << "  x^2 mod n = " << x << endl;
            
            if (x == n - 1) {
                cout << "  -> PASS (x == n-1)" << endl;
                return true;
            }
        }
        
        cout << "  -> FAIL (composite)" << endl;
        return false;
    }
    
    bool isProbablePrime(long long n) {
        cout << "\n=== MILLER-RABIN PRIMALITY TEST ===" << endl;
        cout << "Testing n = " << n << endl;
        
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0) return false;
        
        // Test with multiple witnesses for better accuracy
        vector<long long> witnesses = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        
        for (long long a : witnesses) {
            if (a >= n) break;
            
            if (!millerRabinTest(n, a)) {
                cout << "\nResult: COMPOSITE (witness " << a << " proves it)" << endl;
                return false;
            }
        }
        
        cout << "\nResult: PROBABLY PRIME (passed all tests)" << endl;
        return true;
    }
    
    // Problem 4: Prime factorization with trial division and Pollard's rho
    vector<pair<long long, int>> primeFactorization(long long n) {
        cout << "\n=== PRIME FACTORIZATION ===" << endl;
        cout << "Factoring n = " << n << endl;
        
        vector<pair<long long, int>> factors;
        long long original_n = n;
        
        cout << "\nTrial division process:" << endl;
        cout << "Step | Factor | Power | Remaining" << endl;
        cout << "-----|--------|-------|----------" << endl;
        
        int step = 1;
        
        // Handle factor of 2
        if (n % 2 == 0) {
            int count = 0;
            while (n % 2 == 0) {
                n /= 2;
                count++;
            }
            factors.push_back({2, count});
            cout << setw(4) << step++ << " | " << setw(6) << 2 
                 << " | " << setw(5) << count 
                 << " | " << setw(9) << n << endl;
        }
        
        // Handle odd factors
        for (long long i = 3; i * i <= n; i += 2) {
            if (n % i == 0) {
                int count = 0;
                while (n % i == 0) {
                    n /= i;
                    count++;
                }
                factors.push_back({i, count});
                cout << setw(4) << step++ << " | " << setw(6) << i 
                     << " | " << setw(5) << count 
                     << " | " << setw(9) << n << endl;
            }
        }
        
        // If n is still > 1, then it's a prime
        if (n > 1) {
            factors.push_back({n, 1});
            cout << setw(4) << step++ << " | " << setw(6) << n 
                 << " | " << setw(5) << 1 
                 << " | " << setw(9) << 1 << endl;
        }
        
        // Verify factorization
        long long verification = 1;
        cout << "\nFactorization: " << original_n << " = ";
        for (int i = 0; i < factors.size(); i++) {
            if (i > 0) cout << " × ";
            cout << factors[i].first;
            if (factors[i].second > 1) {
                cout << "^" << factors[i].second;
            }
            verification *= pow(factors[i].first, factors[i].second);
        }
        cout << endl;
        
        cout << "Verification: " << verification << (verification == original_n ? " ✓" : " ✗") << endl;
        
        return factors;
    }
    
    // Problem 5: Extended Euclidean Algorithm
    struct ExtGCDResult {
        long long gcd;
        long long x, y;
    };
    
    ExtGCDResult extendedGCD(long long a, long long b) {
        cout << "\n=== EXTENDED EUCLIDEAN ALGORITHM ===" << endl;
        cout << "Finding gcd(" << a << ", " << b << ") and coefficients x, y" << endl;
        cout << "Such that " << a << "x + " << b << "y = gcd(" << a << ", " << b << ")" << endl;
        
        cout << "\nStep | a     | b     | q | r     | x  | y" << endl;
        cout << "-----|-------|-------|---|-------|----|---------" << endl;
        
        vector<long long> remainders = {a, b};
        vector<long long> x_coeffs = {1, 0};
        vector<long long> y_coeffs = {0, 1};
        
        int step = 1;
        while (remainders.back() != 0) {
            long long curr_a = remainders[remainders.size() - 2];
            long long curr_b = remainders[remainders.size() - 1];
            
            long long q = curr_a / curr_b;
            long long r = curr_a % curr_b;
            
            long long new_x = x_coeffs[x_coeffs.size() - 2] - q * x_coeffs[x_coeffs.size() - 1];
            long long new_y = y_coeffs[y_coeffs.size() - 2] - q * y_coeffs[y_coeffs.size() - 1];
            
            cout << setw(4) << step++ << " | " << setw(5) << curr_a 
                 << " | " << setw(5) << curr_b 
                 << " | " << setw(1) << q 
                 << " | " << setw(5) << r
                 << " | " << setw(2) << new_x
                 << " | " << setw(7) << new_y << endl;
            
            remainders.push_back(r);
            x_coeffs.push_back(new_x);
            y_coeffs.push_back(new_y);
        }
        
        long long gcd = remainders[remainders.size() - 2];
        long long x = x_coeffs[x_coeffs.size() - 2];
        long long y = y_coeffs[y_coeffs.size() - 2];
        
        cout << "\nResult: gcd(" << a << ", " << b << ") = " << gcd << endl;
        cout << "Coefficients: x = " << x << ", y = " << y << endl;
        cout << "Verification: " << a << "×(" << x << ") + " << b << "×(" << y << ") = " 
             << a * x + b * y << endl;
        
        return {gcd, x, y};
    }
    
    // Problem 6: Modular arithmetic operations
    long long modularInverse(long long a, long long m) {
        cout << "\n=== MODULAR INVERSE ===" << endl;
        cout << "Finding inverse of " << a << " modulo " << m << endl;
        
        auto result = extendedGCD(a, m);
        
        if (result.gcd != 1) {
            cout << "Inverse doesn't exist (gcd != 1)" << endl;
            return -1;
        }
        
        long long inverse = ((result.x % m) + m) % m;
        cout << "Modular inverse: " << inverse << endl;
        cout << "Verification: " << a << " × " << inverse << " ≡ " 
             << (a * inverse) % m << " (mod " << m << ")" << endl;
        
        return inverse;
    }
    
    // Problem 7: Chinese Remainder Theorem
    long long chineseRemainderTheorem(vector<long long>& remainders, vector<long long>& moduli) {
        cout << "\n=== CHINESE REMAINDER THEOREM ===" << endl;
        cout << "Solving system of congruences:" << endl;
        
        for (int i = 0; i < remainders.size(); i++) {
            cout << "x ≡ " << remainders[i] << " (mod " << moduli[i] << ")" << endl;
        }
        
        long long n = remainders.size();
        long long M = 1;
        for (long long mod : moduli) {
            M *= mod;
        }
        
        cout << "\nTotal modulus M = " << M << endl;
        cout << "\nStep | Mi    | yi | xi | Mi×yi×xi" << endl;
        cout << "-----|-------|----|----|----------" << endl;
        
        long long result = 0;
        for (int i = 0; i < n; i++) {
            long long Mi = M / moduli[i];
            long long yi = modularInverse(Mi, moduli[i]);
            long long xi = remainders[i];
            
            if (yi == -1) {
                cout << "No solution exists!" << endl;
                return -1;
            }
            
            long long term = Mi * yi * xi;
            result += term;
            
            cout << setw(4) << i+1 << " | " << setw(5) << Mi 
                 << " | " << setw(2) << yi 
                 << " | " << setw(2) << xi 
                 << " | " << setw(8) << term << endl;
        }
        
        result %= M;
        if (result < 0) result += M;
        
        cout << "\nSolution: x ≡ " << result << " (mod " << M << ")" << endl;
        
        // Verify solution
        cout << "\nVerification:" << endl;
        for (int i = 0; i < n; i++) {
            cout << result << " ≡ " << result % moduli[i] 
                 << " (mod " << moduli[i] << ") ";
            cout << (result % moduli[i] == remainders[i] ? "✓" : "✗") << endl;
        }
        
        return result;
    }
    
    // Problem 8: Euler's totient function
    long long eulerTotient(long long n) {
        cout << "\n=== EULER'S TOTIENT FUNCTION ===" << endl;
        cout << "Computing φ(" << n << ") - count of integers ≤ " << n << " that are coprime to " << n << endl;
        
        auto factors = primeFactorization(n);
        
        long long result = n;
        cout << "\nUsing formula: φ(n) = n × ∏(1 - 1/p) for all prime factors p" << endl;
        cout << "Step | Factor | Current φ(n)" << endl;
        cout << "-----|--------|-------------" << endl;
        
        cout << setw(4) << 0 << " | " << setw(6) << "start" << " | " << setw(11) << result << endl;
        
        int step = 1;
        for (const auto& factor : factors) {
            long long p = factor.first;
            result = result / p * (p - 1);
            cout << setw(4) << step++ << " | " << setw(6) << p 
                 << " | " << setw(11) << result << endl;
        }
        
        cout << "\nResult: φ(" << n << ") = " << result << endl;
        
        // Verify for small numbers
        if (n <= 20) {
            int count = 0;
            cout << "Verification (numbers coprime to " << n << "): ";
            for (int i = 1; i <= n; i++) {
                if (std::__gcd((long long)i, n) == 1) {
                    cout << i << " ";
                    count++;
                }
            }
            cout << endl;
            cout << "Count: " << count << (count == result ? " ✓" : " ✗") << endl;
        }
        
        return result;
    }
};

void printPrimeStatistics(const vector<int>& primes, int limit) {
    cout << "\n=== PRIME STATISTICS ===" << endl;
    cout << "Range: 1 to " << limit << endl;
    cout << "Total primes: " << primes.size() << endl;
    
    if (limit > 0) {
        double density = (double)primes.size() / limit * 100;
        cout << "Prime density: " << fixed << setprecision(2) << density << "%" << endl;
        
        // Prime number theorem approximation
        double pnt_estimate = limit / log(limit);
        cout << "Prime Number Theorem estimate: " << (int)pnt_estimate << endl;
        cout << "Actual vs estimate ratio: " << primes.size() / pnt_estimate << endl;
    }
    
    if (primes.size() >= 2) {
        cout << "Largest prime gap in range: ";
        int max_gap = 0;
        int gap_start = 0;
        for (int i = 1; i < primes.size(); i++) {
            int gap = primes[i] - primes[i-1];
            if (gap > max_gap) {
                max_gap = gap;
                gap_start = primes[i-1];
            }
        }
        cout << max_gap << " (between " << gap_start << " and " << gap_start + max_gap << ")" << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    PrimeGenerator generator;
    
    int choice;
    while (true) {
        cout << "\n=== PRIME GENERATOR (NUMBER THEORY) ===" << endl;
        cout << "1. Sieve of Eratosthenes" << endl;
        cout << "2. Segmented Sieve (large ranges)" << endl;
        cout << "3. Miller-Rabin Primality Test" << endl;
        cout << "4. Prime Factorization" << endl;
        cout << "5. Extended Euclidean Algorithm" << endl;
        cout << "6. Modular Inverse" << endl;
        cout << "7. Chinese Remainder Theorem" << endl;
        cout << "8. Euler's Totient Function" << endl;
        cout << "9. Number Theory Demo" << endl;
        cout << "10. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int n;
                cout << "Masukkan batas atas: ";
                cin >> n;
                
                if (n < 2) {
                    cout << "Tidak ada bilangan prima < 2" << endl;
                    break;
                }
                
                auto start_time = chrono::high_resolution_clock::now();
                generator.sieveOfEratosthenes(n);
                auto end_time = chrono::high_resolution_clock::now();
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Execution time: " << duration.count() << " microseconds" << endl;
                cout << "Time complexity: O(n log log n)" << endl;
                cout << "Space complexity: O(n)" << endl;
                break;
            }
            
            case 2: {
                long long left, right;
                cout << "Masukkan range [left, right]: ";
                cin >> left >> right;
                
                if (left > right) {
                    cout << "Range tidak valid!" << endl;
                    break;
                }
                
                vector<int> segment_primes = generator.segmentedSieve(left, right);
                
                cout << "\nPrimes in range [" << left << ", " << right << "]: " << segment_primes.size() << endl;
                cout << "Primes: ";
                for (int i = 0; i < min(20, (int)segment_primes.size()); i++) {
                    cout << segment_primes[i] << " ";
                }
                if (segment_primes.size() > 20) {
                    cout << "... (+" << segment_primes.size() - 20 << " more)";
                }
                cout << endl;
                break;
            }
            
            case 3: {
                long long n;
                cout << "Masukkan angka untuk ditest: ";
                cin >> n;
                
                bool is_prime = generator.isProbablePrime(n);
                
                cout << "\nConclusion: " << n << " is " 
                     << (is_prime ? "PROBABLY PRIME" : "COMPOSITE") << endl;
                
                if (is_prime && n > 2) {
                    cout << "Note: This is a probabilistic test. For certainty with large numbers," << endl;
                    cout << "multiple witnesses are used to minimize false positives." << endl;
                }
                break;
            }
            
            case 4: {
                long long n;
                cout << "Masukkan angka untuk difaktorkan: ";
                cin >> n;
                
                if (n <= 1) {
                    cout << "Faktorisasi hanya untuk n > 1" << endl;
                    break;
                }
                
                auto start_time = chrono::high_resolution_clock::now();
                vector<pair<long long, int>> factors = generator.primeFactorization(n);
                auto end_time = chrono::high_resolution_clock::now();
                
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "Factorization time: " << duration.count() << " microseconds" << endl;
                
                // Calculate number of divisors
                long long num_divisors = 1;
                for (const auto& factor : factors) {
                    num_divisors *= (factor.second + 1);
                }
                cout << "Number of divisors: " << num_divisors << endl;
                break;
            }
            
            case 5: {
                long long a, b;
                cout << "Masukkan dua bilangan a dan b: ";
                cin >> a >> b;
                
                generator.extendedGCD(a, b);
                break;
            }
            
            case 6: {
                long long a, m;
                cout << "Masukkan a dan m untuk mencari inverse a modulo m: ";
                cin >> a >> m;
                
                if (m <= 0) {
                    cout << "Modulus harus positif!" << endl;
                    break;
                }
                
                long long inverse = generator.modularInverse(a, m);
                
                if (inverse != -1) {
                    cout << "\nAplikasi: Untuk pembagian modular" << endl;
                    cout << "Contoh: (x / " << a << ") mod " << m << " = (x × " << inverse << ") mod " << m << endl;
                }
                break;
            }
            
            case 7: {
                int n;
                cout << "Masukkan jumlah kongruensi: ";
                cin >> n;
                
                vector<long long> remainders(n), moduli(n);
                cout << "Masukkan sistem kongruensi (remainder modulus):" << endl;
                for (int i = 0; i < n; i++) {
                    cout << "Kongruensi " << i+1 << ": ";
                    cin >> remainders[i] >> moduli[i];
                }
                
                // Check if moduli are pairwise coprime
                bool coprime = true;
                for (int i = 0; i < n && coprime; i++) {
                    for (int j = i + 1; j < n && coprime; j++) {
                        if (__gcd(moduli[i], moduli[j]) != 1) {
                            coprime = false;
                        }
                    }
                }
                
                if (!coprime) {
                    cout << "Moduli are not pairwise coprime! CRT may not apply." << endl;
                } else {
                    long long solution = generator.chineseRemainderTheorem(remainders, moduli);
                }
                break;
            }
            
            case 8: {
                long long n;
                cout << "Masukkan n untuk menghitung φ(n): ";
                cin >> n;
                
                if (n <= 0) {
                    cout << "n harus positif!" << endl;
                    break;
                }
                
                long long totient = generator.eulerTotient(n);
                
                cout << "\nAplikasi Euler's Totient:" << endl;
                cout << "1. RSA Encryption: φ(n) digunakan untuk menghitung kunci" << endl;
                cout << "2. Euler's theorem: a^φ(n) ≡ 1 (mod n) jika gcd(a,n) = 1" << endl;
                cout << "3. Menghitung jumlah generator dalam group multiplicative" << endl;
                break;
            }
            
            case 9: {
                cout << "\n=== NUMBER THEORY DEMO ===" << endl;
                
                // Demo with a sample number
                long long demo_n = 60;
                cout << "Demonstrating with n = " << demo_n << endl;
                
                // Prime factorization
                auto factors = generator.primeFactorization(demo_n);
                
                // Euler's totient
                long long totient = generator.eulerTotient(demo_n);
                
                // Find a number coprime to demo_n for demonstration
                long long a = 7; // 7 is coprime to 60
                if (__gcd(a, demo_n) == 1) {
                    cout << "\nDemonstrating Euler's theorem:" << endl;
                    cout << "Since gcd(" << a << ", " << demo_n << ") = 1" << endl;
                    
                    long long result = generator.modularExponentiation(a, totient, demo_n);
                    cout << a << "^φ(" << demo_n << ") = " << a << "^" << totient 
                         << " ≡ " << result << " (mod " << demo_n << ")" << endl;
                    
                    if (result == 1) {
                        cout << "Euler's theorem verified! ✓" << endl;
                    }
                }
                
                // Demonstrate modular inverse
                long long inverse = generator.modularInverse(a, demo_n);
                
                cout << "\nNumber Theory Applications:" << endl;
                cout << "1. Cryptography (RSA, ElGamal, etc.)" << endl;
                cout << "2. Hash functions and pseudorandom generators" << endl;
                cout << "3. Error-correcting codes" << endl;
                cout << "4. Competitive programming problems" << endl;
                break;
            }
            
            case 10:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}