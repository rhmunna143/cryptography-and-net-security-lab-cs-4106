# Digital Signature Algorithm (DSA)
import random
import hashlib

def sign(p, q, g, x, msg, k):
    h = int(hashlib.sha1(msg.encode()).hexdigest(), 16) % q
    r = pow(g, k, p) % q
    s = (pow(k, -1, q) * (h + x * r)) % q
    return r, s

def verify(p, q, g, y, msg, r, s):
    h = int(hashlib.sha1(msg.encode()).hexdigest(), 16) % q
    w = pow(s, -1, q)
    u1 = (h * w) % q
    u2 = (r * w) % q
    v = ((pow(g, u1, p) * pow(y, u2, p)) % p) % q
    return v == r

# Parameters
p = 467
q = 233
g = 4
x = 99
y = pow(g, x, p)

msg = "Hello"
k = random.randint(2, q - 1)

r, s = sign(p, q, g, x, msg, k)
valid = verify(p, q, g, y, msg, r, s)

print(f"Message:      {msg}")
print(f"Signature:    (r={r}, s={s})")
print(f"Verification: {'Valid' if valid else 'Invalid'}")