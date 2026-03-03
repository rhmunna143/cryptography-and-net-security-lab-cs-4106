// Digital Signature Algorithm (DSA) - Simplified
#include <bits/stdc++.h>
using namespace std;

long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) result = result * base % mod;
        base = base * base % mod;
        exp /= 2;
    }
    return result;
}

long long modInverse(long long a, long long m) {
    long long t = 0, newt = 1, r = m, newr = a;
    while (newr != 0) {
        long long q = r / newr;
        t = t - q * newt; swap(t, newt);
        r = r - q * newr; swap(r, newr);
    }
    return (t % m + m) % m;
}

// Simple hash: sum of ASCII values mod q
long long simpleHash(string msg, long long q) {
    long long h = 0;
    for (char c : msg) h = (h * 31 + c) % q;
    return h;
}

int main() {
    srand(time(0));
    long long p = 467, q = 233, g = 4;
    long long x = 99;                      // Private key
    long long y = power(g, x, p);          // Public key

    string msg = "Hello";
    long long h = simpleHash(msg, q);
    long long k = rand() % (q - 2) + 2;

    // Sign
    long long r = power(g, k, p) % q;
    long long s = (modInverse(k, q) * (h + x * r)) % q;

    cout << "Message:   " << msg << endl;
    cout << "Signature: (r=" << r << ", s=" << s << ")" << endl;

    // Verify
    long long w = modInverse(s, q);
    long long u1 = (h * w) % q;
    long long u2 = (r * w) % q;
    long long v = ((power(g, u1, p) * power(y, u2, p)) % p) % q;

    cout << "Verified:  " << (v == r ? "Valid" : "Invalid") << endl;
    return 0;
}