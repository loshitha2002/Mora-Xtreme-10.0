MOD = 998244353

def matrix_multiply(A, B):
    """Multiply two matrices with modulo operation"""
    n = len(A)
    m = len(B[0])
    p = len(B)
    result = [[0 for _ in range(m)] for _ in range(n)]
    
    for i in range(n):
        for j in range(m):
            for k in range(p):
                result[i][j] = (result[i][j] + A[i][k] * B[k][j]) % MOD
    
    return result

def matrix_power(A, power):
    """Compute A^power using binary exponentiation"""
    n = len(A)
    result = [[0 for _ in range(n)] for _ in range(n)]
    
    # Initialize to identity matrix
    for i in range(n):
        result[i][i] = 1
    
    # Binary exponentiation
    while power > 0:
        if power % 2 == 1:
            result = matrix_multiply(result, A)
        A = matrix_multiply(A, A)
        power //= 2
    
    return result

def solve_starship_power(n, m):
    """
    Calculate the number of valid power level configurations for n starships.
    Each starship i has power a[i] (a non-negative integer).
    Adjacent starships (including first-last) must have power sum < m.
    """
    # For n=2, we can calculate directly
    if n == 2:
        # For each possible value of first starship, count valid values for second
        result = 0
        for i in range(m):
            # Second starship can have power 0 to min(m-1, m-1-i)
            result = (result + min(m, m - i)) % MOD
        return result
    
    # For n=3, direct calculation with proper circular constraint
    if n == 3:
        result = 0
        for i in range(m):  # First starship
            for j in range(m):  # Second starship
                if i + j < m:
                    for k in range(m):  # Third starship
                        if j + k < m and k + i < m:  # Check both adjacencies
                            result = (result + 1) % MOD
        return result
    
    # For general case, we'll use a transfer matrix approach
    
    # Create a transfer matrix where T[i][j] = 1 if i + j < m else 0
    # This represents valid transitions from power i to power j
    
    # To handle potentially large m, we'll use a more efficient approach
    if m <= 300:  # Direct matrix calculation for small m
        T = [[1 if i + j < m else 0 for j in range(m)] for i in range(m)]
        
        # We need to connect the circle, so we'll compute T^(n-1)
        # and then apply the circular constraint
        T_power = matrix_power(T, n-1)
        
        # Count valid configurations with circular constraint
        result = 0
        for i in range(m):
            for j in range(m):
                if i + j < m:  # Circular constraint
                    result = (result + T_power[i][j]) % MOD
        
        return result
    
    # For larger m, use a dynamic programming approach with optimizations
    
    # dp[i] = count of valid sequences ending with value i
    dp = [1] * m  # Base case: single starship can have any power
    
    # Build up sequences of increasing length
    for _ in range(n - 2):  # We handle the circular constraint separately
        new_dp = [0] * m
        
        # Optimization: use prefix sums to calculate transitions efficiently
        prefix_sum = [0] * (m + 1)
        for i in range(m):
            prefix_sum[i + 1] = (prefix_sum[i] + dp[i]) % MOD
        
        # Calculate new state
        for i in range(m):
            # Valid previous states: those j where j + i < m
            # This is the sum of dp[j] for j from 0 to m-i-1
            new_dp[i] = prefix_sum[min(m, m - i)]
        
        dp = new_dp
    
    # Apply the circular constraint
    result = 0
    for i in range(m):  # First value
        for j in range(m):  # Last value
            if i + j < m:  # Ensure the circular constraint is met
                # Add valid ways to go from i to j in n-2 steps
                valid_ways = 0
                for k in range(m):  # Second-to-last value
                    if k + j < m:  # Last transition is valid
                        valid_ways = (valid_ways + dp[k]) % MOD
                
                result = (result + valid_ways) % MOD
    
    return result

def main():
    try:
        n, m = map(int, input().split())
        result = solve_starship_power(n, m)
        print(result)
    except EOFError:
        # Handle EOF error gracefully
        pass

if __name__ == "__main__":
    main()