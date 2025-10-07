from starship_power import solve_starship_power
import time

# Test cases for larger values
large_test_cases = [
    (10, 5),    # Medium case
    (20, 10),   # Larger n
    (5, 50),    # Larger m
    (100, 100), # Large n, m - this tests the optimization for larger m
]

print("Testing larger starship power configurations:")
print("---------------------------------------------")

for n, m in large_test_cases:
    start_time = time.time()
    result = solve_starship_power(n, m)
    end_time = time.time()
    
    print(f"n={n}, m={m}: Result={result}, Time: {end_time - start_time:.4f} seconds")