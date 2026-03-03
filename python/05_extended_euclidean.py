# Extended Euclidean Algorithm (ESA)

def extended_gcd(a, b):
    if a == 0:
        return b, 0, 1
    gcd, x1, y1 = extended_gcd(b % a, a)
    x = y1 - (b // a) * x1
    y = x1
    return gcd, x, y

# Small Number Example
print("--- Small Number Example ---")
a, b = 35, 15
gcd, x, y = extended_gcd(a, b)
print(f"a={a}, b={b}")
print(f"GCD={gcd}, x={x}, y={y}")
print(f"Check: {a}*({x}) + {b}*({y}) = {a*x + b*y}")

# Large Number Example
print("\n--- Large Number Example ---")
a, b = 987654321, 123456789
gcd, x, y = extended_gcd(a, b)
print(f"a={a}, b={b}")
print(f"GCD={gcd}, x={x}, y={y}")
print(f"Check: {a}*({x}) + {b}*({y}) = {a*x + b*y}")