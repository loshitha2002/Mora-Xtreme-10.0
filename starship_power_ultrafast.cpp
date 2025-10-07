#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

// Fast modular operations
inline int add(int a, int b) {
    int res = a + b;
    if (res >= MOD) res -= MOD;
    return res;
}

inline int mul(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Optimized matrix class
struct Matrix {
    vector<vector<int>> data;
    int rows, cols;

    // Constructor for a matrix of given size
    Matrix(int r, int c) : rows(r), cols(c), data(r, vector<int>(c, 0)) {}

    // Identity matrix constructor
    static Matrix identity(int n) {
        Matrix res(n, n);
        for (int i = 0; i < n; ++i) {
            res.data[i][i] = 1;
        }
        return res;
    }

    // Matrix multiplication
    Matrix operator * (const Matrix& other) const {
        Matrix res(rows, other.cols);
        for (int i = 0; i < rows; ++i) {
            for (int k = 0; k < cols; ++k) {
                if (data[i][k] == 0) continue; // Skip zero elements
                for (int j = 0; j < other.cols; ++j) {
                    res.data[i][j] = add(res.data[i][j], mul(data[i][k], other.data[k][j]));
                }
            }
        }
        return res;
    }
};

// Fast matrix exponentiation
Matrix power(Matrix base, long long exp) {
    Matrix res = Matrix::identity(base.rows);
    while (exp > 0) {
        if (exp & 1) res = res * base;
        base = base * base;
        exp >>= 1;
    }
    return res;
}

// Main solver function
int solve(int n, int m) {
    // Handle n=1 case
    if (n == 1) return m;
    
    // Handle n=2 case (direct calculation)
    if (n == 2) {
        int result = 0;
        for (int i = 0; i < m; ++i) {
            result = add(result, min(m, m - i));
        }
        return result;
    }
    
    // Handle n=3 case (direct calculation)
    if (n == 3) {
        int result = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                if (i + j >= m) continue;
                for (int k = 0; k < m; ++k) {
                    if (j + k < m && k + i < m) {
                        result = add(result, 1);
                    }
                }
            }
        }
        return result;
    }
    
    // Small m: use transition matrix approach
    if (m <= 100) {
        // Create transition matrix (only allocate non-zeros)
        Matrix T(m, m);
        for (int i = 0; i < m; ++i) {
            for (int j = 0; i + j < m; ++j) {
                T.data[i][j] = 1;
            }
        }
        
        // Compute T^(n-1)
        Matrix T_power = power(T, n - 1);
        
        // Sum up with circular constraint
        int result = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; i + j < m; ++j) {
                result = add(result, T_power.data[i][j]);
            }
        }
        return result;
    }
    
    // Large m: use DP with prefix sums
    vector<int> dp(m, 1); // Initialize all elements to 1
    
    // Build up sequences
    for (int step = 0; step < n - 2; ++step) {
        vector<int> new_dp(m, 0);
        vector<int> prefix_sum(m + 1, 0);
        
        // Compute prefix sums
        for (int i = 0; i < m; ++i) {
            prefix_sum[i + 1] = add(prefix_sum[i], dp[i]);
        }
        
        // Update DP array
        for (int i = 0; i < m; ++i) {
            new_dp[i] = prefix_sum[min(m, m - i)];
        }
        
        dp = move(new_dp); // Use move for efficiency
    }
    
    // Apply circular constraint efficiently
    int result = 0;
    
    // Pre-compute a prefix sum for the dp array to speed up the final calculation
    vector<int> dp_prefix(m + 1, 0);
    for (int i = 0; i < m; ++i) {
        dp_prefix[i + 1] = add(dp_prefix[i], dp[i]);
    }
    
    for (int i = 0; i < m; ++i) {
        int max_j = m - i - 1;
        if (max_j < 0) continue;
        
        // For each j where i+j < m, we want to sum dp[k] for all k where k+j < m
        // This can be calculated as prefix_sum[m] - prefix_sum[j]
        for (int j = 0; j <= max_j; ++j) {
            int max_k = m - j - 1;
            if (max_k < 0) continue;
            
            // Add the sum of dp values for valid k using prefix sum
            int sum_dp_k = dp_prefix[max_k + 1];
            result = add(result, sum_dp_k);
        }
    }
    
    return result;
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    cout << solve(n, m) << endl;
    
    return 0;
}