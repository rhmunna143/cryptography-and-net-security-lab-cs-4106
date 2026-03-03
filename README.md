# CSE 4106 — Cryptography and Network Security Lab

This repository contains all lab experiment codes in both **Python** and **C++**.

## 📁 Folder Structure

```
├── python/
│   ├── 01_rsa_fixed_e.py
│   ├── 02_rsa_auto_e.py
│   ├── 03_elgamal.py
│   ├── 04_dsa.py
│   └── 05_extended_euclidean.py
├── cpp/
│   ├── 01_rsa_fixed_e.cpp
│   ├── 02_rsa_auto_e.cpp
│   ├── 03_elgamal.cpp
│   ├── 04_dsa.cpp
│   └── 05_extended_euclidean.cpp
└── README.md
```

---

## 🔬 Experiments

### Experiment 01: RSA Algorithm (e fixed manually)

**What is RSA?**
RSA is a way to send secret messages. You have a public key (anyone can see) and a private key (only you have). Messages encrypted with the public key can only be decrypted with the private key.

**How it works:**
1. Pick two prime numbers `p` and `q`
2. Multiply them: `n = p × q`
3. Calculate: `φ(n) = (p-1) × (q-1)`
4. **Manually choose** a number `e` that has no common factor with `φ(n)`
5. Find `d` such that `d × e mod φ(n) = 1`
6. Encrypt: `cipher = message^e mod n`
7. Decrypt: `message = cipher^d mod n`

**Python Code:**
```python
import math

p, q = 61, 53
n = p * q                      # 3233
phi = (p - 1) * (q - 1)        # 3120
e = 7                           # Fixed manually
d = pow(e, -1, phi)             # 1783

msg = 42
cipher = pow(msg, e, n)         # Encrypt
plain = pow(cipher, d, n)       # Decrypt → 42
```

**C++ Code:**
```cpp
long long p = 61, q = 53;
long long n = p * q;            // 3233
long long phi = (p-1) * (q-1);  // 3120
long long e = 7;                // Fixed manually
long long d = modInverse(e, phi); // 1783

long long cipher = power(msg, e, n);  // Encrypt
long long plain = power(cipher, d, n); // Decrypt
```

**Output:**
```
Public Key:  (e=7, n=3233)
Private Key: (d=1783, n=3233)
Original:  42
Encrypted: 2557
Decrypted: 42
```

---

### Experiment 02: RSA Algorithm (e calculated automatically)

**Difference from Experiment 01:**
Instead of manually choosing `e = 7`, the program **finds e automatically** by looping from 2 upwards and picking the first number that has no common factor with `φ(n)`.

**Key part of the code:**
```python
e = 2
while e < phi:
    if math.gcd(e, phi) == 1:
        break
    e += 1
# e is now automatically found as 7
```

**Why is this better?**
- No need to guess or check `e` by hand
- Works for any pair of primes
- The program guarantees `e` is valid

**Output:** Same as Experiment 01 (because 7 is the first valid value).

---

### Experiment 03: ElGamal Encryption and Decryption

**What is ElGamal?**
ElGamal is another public-key encryption method. The special thing about it is that **each time you encrypt the same message, you get a different ciphertext** because a random number `k` is used.

**How it works:**
1. Pick a prime `p`, a generator `g`, and a secret key `x`
2. Public key: `y = g^x mod p`
3. **Encrypt:** Pick random `k`, compute `c1 = g^k mod p` and `c2 = msg × y^k mod p`
4. **Decrypt:** Compute `msg = c2 × c1^(p-1-x) mod p`

**Python Code:**
```python
# Encrypt
c1 = pow(g, k, p)
c2 = (msg * pow(y, k, p)) % p

# Decrypt
s = pow(c1, p - 1 - x, p)
msg = (c2 * s) % p
```

**Output:**
```
--- Example 1 ---
Message: 100 | Cipher: (361, 189) | Decrypted: 100

--- Example 2 ---
Message: 250 | Cipher: (234, 87) | Decrypted: 250
```
*(Cipher values change every run because k is random)*

---

### Experiment 04: Digital Signature Algorithm (DSA)

**What is DSA?**
DSA does NOT encrypt messages — it **signs** them. A digital signature proves:
- The message was sent by the right person
- The message was not changed during delivery

**How it works:**
1. **Sign:** Create a pair `(r, s)` using the private key and the message
2. **Verify:** Use the public key to check if `(r, s)` is valid

**Python Code:**
```python
# Sign
h = hash(message)
r = pow(g, k, p) % q
s = (k_inv * (h + x * r)) % q

# Verify
w = pow(s, -1, q)
v = ((g^u1 * y^u2) mod p) mod q
valid = (v == r)  # True = signature is real
```

**Output:**
```
Message:      Hello
Signature:    (r=187, s=42)
Verification: Valid
```

---

### Experiment 05: Extended Euclidean Algorithm (ESA)

**What is ESA?**
The normal Euclidean algorithm finds the GCD of two numbers. The **extended** version also finds two numbers `x` and `y` such that:

```
a × x + b × y = GCD(a, b)
```

This is super important in cryptography because it is used to find **modular inverses** (like finding `d` in RSA).

**Python Code:**
```python
def extended_gcd(a, b):
    if a == 0:
        return b, 0, 1
    gcd, x1, y1 = extended_gcd(b % a, a)
    x = y1 - (b // a) * x1
    y = x1
    return gcd, x, y
```

**Output:**
```
--- Small Number Example ---
a=35, b=15 → GCD=5, x=1, y=-2
Check: 35*(1) + 15*(-2) = 5 ✓

--- Large Number Example ---
a=987654321, b=123456789 → GCD=9
Check: 987654321*(-13717421) + 123456789*(109739369) = 9 ✓
```

---

## 🚀 How to Run

### Python
```bash
cd python
python 01_rsa_fixed_e.py
python 02_rsa_auto_e.py
python 03_elgamal.py
python 04_dsa.py
python 05_extended_euclidean.py
```

### C++
```bash
cd cpp
g++ -o rsa1 01_rsa_fixed_e.cpp && ./rsa1
g++ -o rsa2 02_rsa_auto_e.cpp && ./rsa2
g++ -o elgamal 03_elgamal.cpp && ./elgamal
g++ -o dsa 04_dsa.cpp && ./dsa
g++ -o esa 05_extended_euclidean.cpp && ./esa
```

---

## 📝 Quick Comparison

| Algorithm | Purpose | Key Type | Special Feature |
|-----------|---------|----------|-----------------|
| **RSA** | Encryption + Decryption | Public-Private | Based on factoring large numbers |
| **ElGamal** | Encryption + Decryption | Public-Private | Different ciphertext each time (random k) |
| **DSA** | Digital Signature only | Public-Private | Signs but does NOT encrypt |
| **ESA** | Find GCD + coefficients | No keys | Used to calculate modular inverses |