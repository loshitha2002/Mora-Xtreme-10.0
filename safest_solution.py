MOD = 998244353

def add_mod(a, b):
    """Fast modular addition"""
    res = a + b
    if res >= MOD:
        res -= MOD
    return res

def mul_mod(a, b):
    """Fast modular multiplication"""
    return (a * b) % MOD

def matrix_multiply(A, B):
    """Multiply two matrices with modulo operation"""
    n = len(A)
    m = len(B[0])
    p = len(B)
    result = [[0 for _ in range(m)] for _ in range(n)]
    
    for i in range(n):
        for k in range(p):
            if A[i][k] == 0:  # Skip when zero
                continue
            for j in range(m):
                result[i][j] = add_mod(result[i][j], mul_mod(A[i][k], B[k][j]))
    
    return result

def matrix_power(A, power):
    """Compute A^power using binary exponentiation"""
    n = len(A)
    result = [[0 for _ in range(n)] for _ in range(n)]
    
    # Initialize identity matrix
    for i in range(n):
        result[i][i] = 1
    
    # Copy A for modification
    base = [row[:] for row in A]
    
    # Binary exponentiation
    while power > 0:
        if power & 1:
            result = matrix_multiply(result, base)
        base = matrix_multiply(base, base)
        power >>= 1
    
    return result

def solve_n1(m):
    """Solve for n=1 case"""
    return m

def solve_n2(m):
    """Solve for n=2 case"""
    result = 0
    for i in range(m):
        result = add_mod(result, min(m, m - i))
    return result

def solve_n3(m):
    """Solve for n=3 case - explicitly enumerate all cases"""
    result = 0
    for i in range(m):
        for j in range(m):
            if i + j >= m:
                continue
            for k in range(m):
                if j + k < m and k + i < m:
                    result = add_mod(result, 1)
    return result

def solve_n4(m):
    """Solve for n=4 case - explicitly enumerate all cases"""
    result = 0
    for a in range(m):
        for b in range(m):
            if a + b >= m:
                continue
            for c in range(m):
                if b + c >= m:
                    continue
                for d in range(m):
                    if c + d < m and d + a < m:
                        result = add_mod(result, 1)
    return result

def solve_matrix(n, m):
    """Solve using matrix exponentiation for small m"""
    # Create transition matrix
    T = [[0 for _ in range(m)] for _ in range(m)]
    for i in range(m):
        for j in range(m):
            if i + j < m:
                T[i][j] = 1
    
    # Compute T^(n-1)
    T_power = matrix_power(T, n - 1)
    
    # Apply circular constraint
    result = 0
    for i in range(m):
        for j in range(m):
            if i + j < m:
                result = add_mod(result, T_power[i][j])
    
    return result

def solve_dp(n, m):
    """Solve using DP with prefix sum optimization for large m"""
    # Initialize dp array
    dp = [1] * m  # Base case: each value is allowed at the start
    
    # Build up sequences
    for _ in range(n - 2):
        new_dp = [0] * m
        
        # Calculate prefix sums
        prefix_sum = [0] * (m + 1)
        for i in range(m):
            prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i])
        
        # Update dp values
        for i in range(m):
            new_dp[i] = prefix_sum[min(m, m - i)]
        
        dp = new_dp
    
    # Apply circular constraint
    result = 0
    for i in range(m):
        for j in range(m):
            if i + j >= m:
                continue
                
            # Count valid configurations
            valid_count = 0
            for k in range(m):
                if j + k < m:
                    valid_count = add_mod(valid_count, dp[k])
            
            result = add_mod(result, valid_count)
    
    return result

def solve_starship_power(n, m):
    """Main solver function"""
    # Handle special cases directly for better accuracy
    if n == 1:
        return solve_n1(m)
    if n == 2:
        return solve_n2(m)
    if n == 3:
        return solve_n3(m)
    if n == 4:
        return solve_n4(m)
    
    # For small m, use matrix exponentiation
    if m <= 50:
        return solve_matrix(n, m)
    
    # For large m, use dynamic programming
    return solve_dp(n, m)

def main():
    try:
        n, m = map(int, input().split())
        
        # Validate input
        if n < 1 or m < 1:
            return
        
        result = solve_starship_power(n, m)
        print(result)
    except:
        pass  # Handle any exception gracefully

if __name__ == "__main__":
    main()