# ElGamal Encryption and Decryption
import random

def encrypt(p, g, y, msg, k):
    c1 = pow(g, k, p)
    c2 = (msg * pow(y, k, p)) % p
    return c1, c2

def decrypt(p, x, c1, c2):
    s = pow(c1, p - 1 - x, p)
    return (c2 * s) % p

# Key Generation
p = 467
g = 2
x = 153                    # Private key
y = pow(g, x, p)           # Public key

print(f"Public Key:  (p={p}, g={g}, y={y})")
print(f"Private Key: x={x}\n")

# Example 1
m1 = 100
k1 = random.randint(2, p - 2)
c1, c2 = encrypt(p, g, y, m1, k1)
d1 = decrypt(p, x, c1, c2)
print(f"--- Example 1 ---")
print(f"Message: {m1} | Cipher: ({c1}, {c2}) | Decrypted: {d1}")

# Example 2
m2 = 250
k2 = random.randint(2, p - 2)
c1, c2 = encrypt(p, g, y, m2, k2)
d2 = decrypt(p, x, c1, c2)
print(f"\n--- Example 2 ---")
print(f"Message: {m2} | Cipher: ({c1}, {c2}) | Decrypted: {d2}")