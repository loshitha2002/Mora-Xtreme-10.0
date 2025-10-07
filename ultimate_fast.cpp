#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

// Extremely optimized modular arithmetic
inline int add(int a, int b) {
    int c = a + b;
    return c >= MOD ? c - MOD : c;
}

inline int mul(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Ultra-fast matrix multiplication and exponentiation
struct Matrix {
    vector<vector<int>> data;
    int n;
    
    Matrix(int _n) : n(_n) {
        data.resize(n, vector<int>(n, 0));
    }
    
    // Identity matrix constructor
    static Matrix identity(int n) {
        Matrix res(n);
        for (int i = 0; i < n; i++) {
            res.data[i][i] = 1;
        }
        return res;
    }
    
    // Optimized matrix multiplication
    Matrix operator * (const Matrix& other) const {
        Matrix res(n);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) {
                if (data[i][k] == 0) continue; // Skip zero multiplications
                for (int j = 0; j < n; j++) {
                    res.data[i][j] = add(res.data[i][j], mul(data[i][k], other.data[k][j]));
                }
            }
        }
        return res;
    }
};

// Fast matrix power
Matrix power(Matrix base, long long exp) {
    int n = base.n;
    Matrix res = Matrix::identity(n);
    
    while (exp > 0) {
        if (exp & 1) res = res * base;
        base = base * base;
        exp >>= 1;
    }
    
    return res;
}

// Ultra-optimized solution for n=1
int solve_n1(int m) {
    return m;
}

// Ultra-optimized solution for n=2
int solve_n2(int m) {
    long long result = 0;
    for (int i = 0; i < m; i++) {
        result += min(m, m - i);
    }
    return result % MOD;
}

// Ultra-optimized solution for n=3
int solve_n3(int m) {
    int result = 0;
    
    // Direct formula: count valid k values for each (i,j) pair
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m - i; j++) { // Only consider i+j < m
            int max_k = min(m - 1, min(m - j - 1, m - i - 1));
            result = add(result, max_k + 1);
        }
    }
    
    return result;
}

// Solver using fast matrix exponentiation for medium m
int solve_matrix(int n, int m) {
    // Create transition matrix
    Matrix T(m);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) T.data[i][j] = 1;
        }
    }
    
    // Compute T^(n-1)
    Matrix T_power = power(T, n - 1);
    
    // Count valid configurations
    int result = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) {
                result = add(result, T_power.data[i][j]);
            }
        }
    }
    
    return result;
}

// Fast solver for large n and m using DP with prefix sum optimization
int solve_dp(int n, int m) {
    // Initialize dp array with all 1s
    vector<int> dp(m, 1);
    
    // Build sequences
    for (int step = 0; step < n - 2; step++) {
        vector<int> new_dp(m, 0);
        vector<int> prefix_sum(m + 1, 0);
        
        // Calculate prefix sums
        for (int i = 0; i < m; i++) {
            prefix_sum[i + 1] = add(prefix_sum[i], dp[i]);
        }
        
        // Update DP values
        for (int i = 0; i < m; i++) {
            new_dp[i] = prefix_sum[min(m, m - i)];
        }
        
        dp = move(new_dp); // Use move for performance
    }
    
    // Final calculation with circular constraint
    int result = 0;
    
    // Pre-calculate prefix sums for the final calculation
    vector<int> prefix_sum(m + 1, 0);
    for (int i = 0; i < m; i++) {
        prefix_sum[i + 1] = add(prefix_sum[i], dp[i]);
    }
    
    // Use prefix sums for O(m²) instead of O(m³)
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) {
                int max_k = m - j - 1;
                result = add(result, prefix_sum[max_k + 1]);
            }
        }
    }
    
    return result;
}

// Main solver function
int solve(int n, int m) {
    if (n == 1) return solve_n1(m);
    if (n == 2) return solve_n2(m);
    if (n == 3) return solve_n3(m);
    
    // Use matrix exponentiation for small m
    if (m <= 50) return solve_matrix(n, m);
    
    // Use DP with prefix sum optimization for large m
    return solve_dp(n, m);
}

int main() {
    // Fast I/O optimization
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    cout << solve(n, m) << "\n";
    
    return 0;
}