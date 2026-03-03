# RSA Algorithm - e fixed manually
import math

# Step 1: Choose two primes
p = 61
q = 53

# Step 2: Compute n and phi(n)
n = p * q
phi = (p - 1) * (q - 1)

# Step 3: Fix e manually
e = 7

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