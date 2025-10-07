#include <iostream>
#include <vector>
using namespace std;

const int MOD = 998244353;

// Fast modular multiplication
inline int mul(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Fast modular addition
inline int add(int a, int b) {
    int res = a + b;
    if (res >= MOD) res -= MOD;
    return res;
}

// Matrix class for efficient operations
class Matrix {
public:
    vector<vector<int>> mat;
    int n, m;
    
    Matrix(int n, int m) : n(n), m(m) {
        mat.resize(n, vector<int>(m, 0));
    }
    
    // Static identity matrix constructor
    static Matrix identity(int size) {
        Matrix result(size, size);
        for (int i = 0; i < size; i++) {
            result.mat[i][i] = 1;
        }
        return result;
    }
    
    // Matrix multiplication
    Matrix operator*(const Matrix& other) const {
        Matrix result(n, other.m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < other.m; j++) {
                long long sum = 0;
                for (int k = 0; k < m; k++) {
                    sum = (sum + (long long)mat[i][k] * other.mat[k][j]) % MOD;
                }
                result.mat[i][j] = (int)sum;
            }
        }
        return result;
    }
    
    // Fast matrix exponentiation
    static Matrix power(Matrix base, long long exp) {
        Matrix result = Matrix::identity(base.n);
        while (exp > 0) {
            if (exp & 1) {
                result = result * base;
            }
            base = base * base;
            exp >>= 1;
        }
        return result;
    }
};

// Function to solve the starship power problem
int solve_starship_power(int n, int m) {
    // Handle n=1 case separately
    if (n == 1) {
        return m;
    }
    
    // Handle n=2 case separately (optimization)
    if (n == 2) {
        int result = 0;
        for (int i = 0; i < m; i++) {
            result = add(result, min(m, m - i));
        }
        return result;
    }
    
    // Handle n=3 case separately (optimization)
    if (n == 3) {
        int result = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if (i + j < m) {
                    for (int k = 0; k < m; k++) {
                        if (j + k < m && k + i < m) {
                            result++;
                            if (result >= MOD) result -= MOD;
                        }
                    }
                }
            }
        }
        return result;
    }
    
    // For general case, we'll use a transfer matrix approach
    if (m <= 300) {
        // Build transition matrix
        Matrix T(m, m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                T.mat[i][j] = (i + j < m) ? 1 : 0;
            }
        }
        
        // Calculate T^(n-1)
        Matrix T_power = Matrix::power(T, n - 1);
        
        // Count valid configurations with circular constraint
        int result = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if (i + j < m) { // Circular constraint
                    result = add(result, T_power.mat[i][j]);
                }
            }
        }
        
        return result;
    }
    
    // For large m, use dynamic programming with prefix sums
    vector<int> dp(m, 1); // Base case: single starship can have any power
    
    // Build up sequences of increasing length
    for (int step = 0; step < n - 2; step++) { // We handle the circular constraint separately
        vector<int> new_dp(m, 0);
        
        // Prefix sum optimization
        vector<int> prefix_sum(m + 1, 0);
        for (int i = 0; i < m; i++) {
            prefix_sum[i + 1] = add(prefix_sum[i], dp[i]);
        }
        
        // Calculate new state
        for (int i = 0; i < m; i++) {
            // Valid previous states: those j where j + i < m
            // This is the sum of dp[j] for j from 0 to m-i-1
            new_dp[i] = prefix_sum[min(m, m - i)];
        }
        
        dp = new_dp;
    }
    
    // Apply the circular constraint
    int result = 0;
    for (int i = 0; i < m; i++) { // First value
        for (int j = 0; j < m; j++) { // Last value
            if (i + j < m) { // Ensure the circular constraint is met
                // Count valid ways to go from i to j in n-2 steps
                for (int k = 0; k < m; k++) { // Second-to-last value
                    if (k + j < m) { // Last transition is valid
                        result = add(result, dp[k]);
                    }
                }
            }
        }
    }
    
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    cout << solve_starship_power(n, m) << endl;
    
    return 0;
}