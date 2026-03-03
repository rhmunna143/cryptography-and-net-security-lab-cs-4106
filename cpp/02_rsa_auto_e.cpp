// RSA Algorithm - e calculated automatically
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

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

long long modInverse(long long e, long long phi) {
    long long t = 0, newt = 1, r = phi, newr = e;
    while (newr != 0) {
        long long q = r / newr;
        t = t - q * newt; swap(t, newt);
        r = r - q * newr; swap(r, newr);
    }
    return (t % phi + phi) % phi;
}

int main() {
    long long p = 61, q = 53;
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Find e automatically
    long long e = 2;
    while (e < phi) {
        if (gcd(e, phi) == 1) break;
        e++;
    }

    long long d = modInverse(e, phi);

    cout << "Public Key:  (e=" << e << ", n=" << n << ")" << endl;
    cout << "Private Key: (d=" << d << ", n=" << n << ")" << endl;

    long long msg = 42;
    long long cipher = power(msg, e, n);
    long long plain = power(cipher, d, n);

    cout << "\nOriginal:  " << msg << endl;
    cout << "Encrypted: " << cipher << endl;
    cout << "Decrypted: " << plain << endl;
    return 0;
}