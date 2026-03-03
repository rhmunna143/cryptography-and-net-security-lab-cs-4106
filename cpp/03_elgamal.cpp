// ElGamal Encryption and Decryption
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

pair<long long, long long> encrypt(long long p, long long g, long long y, long long msg, long long k) {
    long long c1 = power(g, k, p);
    long long c2 = (msg * power(y, k, p)) % p;
    return {c1, c2};
}

long long decrypt(long long p, long long x, long long c1, long long c2) {
    long long s = power(c1, p - 1 - x, p);
    return (c2 * s) % p;
}

int main() {
    srand(time(0));
    long long p = 467, g = 2, x = 153;
    long long y = power(g, x, p);

    cout << "Public Key:  (p=" << p << ", g=" << g << ", y=" << y << ")" << endl;
    cout << "Private Key: x=" << x << endl;

    // Example 1
    long long m1 = 100, k1 = rand() % (p - 3) + 2;
    auto [c1a, c2a] = encrypt(p, g, y, m1, k1);
    long long d1 = decrypt(p, x, c1a, c2a);
    cout << "\n--- Example 1 ---" << endl;
    cout << "Message: " << m1 << " | Cipher: (" << c1a << ", " << c2a << ") | Decrypted: " << d1 << endl;

    // Example 2
    long long m2 = 250, k2 = rand() % (p - 3) + 2;
    auto [c1b, c2b] = encrypt(p, g, y, m2, k2);
    long long d2 = decrypt(p, x, c1b, c2b);
    cout << "\n--- Example 2 ---" << endl;
    cout << "Message: " << m2 << " | Cipher: (" << c1b << ", " << c2b << ") | Decrypted: " << d2 << endl;

    return 0;
}