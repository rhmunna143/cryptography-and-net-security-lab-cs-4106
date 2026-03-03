# RSA Algorithm - e calculated automatically
import math

# Step 1: Choose two primes
p = 61
q = 53

# Step 2: Compute n and phi(n)
n = p * q
phi = (p - 1) * (q - 1)

# Step 3: Find e automatically
e = 2
while e < phi:
    if math.gcd(e, phi) == 1:
        break
    e += 1

# Step 4: Compute private key d
d = pow(e, -1, phi)

print(f"Public Key:  (e={e}, n={n})")
print(f"Private Key: (d={d}, n={n})")

# Step 5: Encrypt
msg = 42
cipher = pow(msg, e, n)
print(f"\nOriginal:  {msg}")
print(f"Encrypted: {cipher}")

# Step 6: Decrypt
plain = pow(cipher, d, n)
print(f"Decrypted: {plain}")