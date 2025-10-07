from starship_power import solve_starship_power

def bruteforce_solve(n, m):
    """
    Brute force solution for small values of n and m
    """
    def is_valid_configuration(config, m):
        n = len(config)
        for i in range(n):
            if config[i] + config[(i+1) % n] >= m:
                return False
        return True
    
    def generate_all_configurations(n, m, current=None, idx=0):
        if current is None:
            current = [0] * n
        
        if idx == n:
            return [current.copy()] if is_valid_configuration(current, m) else []
        
        result = []
        for power in range(m):
            current[idx] = power
            result.extend(generate_all_configurations(n, m, current, idx+1))
        return result
    
    valid_configs = generate_all_configurations(n, m)
    return len(valid_configs)

# Test cases
test_cases = [
    (2, 2), # Simple case
    (2, 3), # n=2, m=3
    (3, 2), # n=3, m=2
    (3, 3), # Important test case, should be 11
    (4, 2), # Another case
]

print("Testing starship power configurations:")
print("-------------------------------------")

for n, m in test_cases:
    brute_force_result = bruteforce_solve(n, m)
    algorithm_result = solve_starship_power(n, m)
    
    status = "✓ PASS" if brute_force_result == algorithm_result else "✗ FAIL"
    print(f"n={n}, m={m}: Brute force={brute_force_result}, Algorithm={algorithm_result} - {status}")

print("\nTest summary:")
all_passed = all(bruteforce_solve(n, m) == solve_starship_power(n, m) for n, m in test_cases)
print("All tests passed!" if all_passed else "Some tests failed.")