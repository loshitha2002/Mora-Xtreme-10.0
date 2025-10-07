import sys

MOD = 998244353

def solve_starship_power_n2(n, m):
    """Special case for n=2: Direct calculation"""
    result = 0
    for i in range(m):
        result = (result + min(m, m - i)) % MOD
    return result

def solve_starship_power_n3(n, m):
    """Special case for n=3: Direct calculation with circular constraint"""
    result = 0
    for i in range(m):
        for j in range(m):
            if i + j < m:
                # Count valid values for third starship efficiently
                valid_k_count = 0
                for k in range(m):
                    if j + k < m and k + i < m:
                        valid_k_count += 1
                result = (result + valid_k_count) % MOD
    return result

def matrix_multiply(A, B):
    """Fast matrix multiplication with modular arithmetic"""
    n, m, p = len(A), len(B[0]), len(B)
    result = [[0] * m for _ in range(n)]
    
    for i in range(n):
        for k in range(p):
            if A[i][k] == 0:  # Skip calculations when the element is zero
                continue
            for j in range(m):
                result[i][j] = (result[i][j] + A[i][k] * B[k][j]) % MOD
    
    return result

def matrix_power(A, power):
    """Fast matrix exponentiation"""
    n = len(A)
    result = [[0] * n for _ in range(n)]
    
    # Initialize to identity matrix
    for i in range(n):
        result[i][i] = 1
    
    # Binary exponentiation
    base = [row[:] for row in A]  # Copy A
    while power > 0:
        if power & 1:
            result = matrix_multiply(result, base)
        base = matrix_multiply(base, base)
        power >>= 1
    
    return result

def solve_starship_power(n, m):
    """
    Calculate the number of valid power level configurations for n starships.
    Each starship i has power a[i] (a non-negative integer).
    Adjacent starships (including first-last) must have power sum < m.
    """
    # For n=1, any power level is valid
    if n == 1:
        return m
    
    # For n=2, use optimized direct calculation
    if n == 2:
        return solve_starship_power_n2(n, m)
    
    # For n=3, use optimized direct calculation
    if n == 3:
        return solve_starship_power_n3(n, m)
    
    # For general case with small m, use matrix approach
    if m <= 100:
        # Create transition matrix efficiently
        T = [[0] * m for _ in range(m)]
        for i in range(m):
            for j in range(m - i):  # Only iterate where i + j < m
                T[i][j] = 1
        
        # Use binary exponentiation for T^(n-1)
        T_power = matrix_power(T, n - 1)
        
        # Apply circular constraint efficiently
        result = 0
        for i in range(m):
            for j in range(m - i):  # Only iterate where i + j < m
                result = (result + T_power[i][j]) % MOD
        
        return result
    
    # For large m, use optimized DP with prefix sums
    dp = [1] * m  # Base case
    
    # Build up sequences of increasing length
    for _ in range(n - 2):
        new_dp = [0] * m
        
        # Calculate prefix sums efficiently
        prefix_sum = [0] * (m + 1)
        for i in range(m):
            prefix_sum[i + 1] = (prefix_sum[i] + dp[i]) % MOD
        
        # Calculate new states
        for i in range(m):
            new_dp[i] = prefix_sum[min(m, m - i)]
        
        dp = new_dp
    
    # Apply the circular constraint efficiently
    result = 0
    for i in range(m):
        # Pre-compute valid last values for each first value
        max_valid_j = m - i - 1
        if max_valid_j < 0:
            continue
            
        # For each valid last value, count paths
        valid_sum = 0
        for j in range(max_valid_j + 1):
            # Only consider valid second-to-last values
            max_valid_k = m - j - 1
            if max_valid_k < 0:
                continue
                
            # Add the sum of dp values for valid k
            valid_sum = (valid_sum + (prefix_sum[max_valid_k + 1] if max_valid_k >= 0 else 0)) % MOD
        
        result = (result + valid_sum) % MOD
    
    return result

# Fast input/output
def main():
    # For fast input
    input = sys.stdin.readline
    
    # Parse input
    try:
        n, m = map(int, input().split())
        # Compute and print result
        print(solve_starship_power(n, m))
    except:
        pass  # Handle any exceptions gracefully

if __name__ == "__main__":
    main()