#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 998244353
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Ultra-fast modular operations
static inline int add_mod(int a, int b) {
    int c = a + b;
    return c >= MOD ? c - MOD : c;
}

static inline int mul_mod(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Handle small n cases with direct formulas
static inline int solve_n1(int m) {
    return m;
}

static inline int solve_n2(int m) {
    int result = 0;
    for (int i = 0; i < m; i++) {
        result = add_mod(result, MIN(m, m - i));
    }
    return result;
}

// Ultra-optimized n=3 solution using mathematical optimization
static inline int solve_n3(int m) {
    int result = 0;
    
    // Even faster direct calculation for n=3 with fewer operations
    for (int i = 0; i < m; i++) {
        int valid_j_count = m - i; // Count of j values where i+j < m
        if (valid_j_count <= 0) continue;
        
        for (int j = 0; j < valid_j_count; j++) {
            // Directly calculate how many valid k values exist for this (i,j)
            // k must satisfy: k < m AND j+k < m AND k+i < m
            int max_k = MIN(m - 1, MIN(m - j - 1, m - i - 1)) + 1;
            if (max_k > 0) {
                result = add_mod(result, max_k);
            }
        }
    }
    
    return result;
}

// Matrix operations for fast exponentiation
typedef struct {
    int** data;
    int size;
} Matrix;

Matrix create_matrix(int size) {
    Matrix mat;
    mat.size = size;
    mat.data = (int**)malloc(size * sizeof(int*));
    
    for (int i = 0; i < size; i++) {
        mat.data[i] = (int*)calloc(size, sizeof(int));
    }
    
    return mat;
}

void free_matrix(Matrix* mat) {
    for (int i = 0; i < mat->size; i++) {
        free(mat->data[i]);
    }
    free(mat->data);
}

Matrix matrix_multiply(Matrix* A, Matrix* B) {
    int size = A->size;
    Matrix C = create_matrix(size);
    
    for (int i = 0; i < size; i++) {
        for (int k = 0; k < size; k++) {
            if (A->data[i][k] == 0) continue; // Skip if zero
            
            for (int j = 0; j < size; j++) {
                C.data[i][j] = add_mod(C.data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

Matrix matrix_power(Matrix* A, long long exp) {
    int size = A->size;
    Matrix result = create_matrix(size);
    
    // Set to identity matrix
    for (int i = 0; i < size; i++) {
        result.data[i][i] = 1;
    }
    
    Matrix base = create_matrix(size);
    
    // Copy A to base
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            base.data[i][j] = A->data[i][j];
        }
    }
    
    // Fast binary exponentiation
    while (exp > 0) {
        if (exp & 1) {
            Matrix temp = matrix_multiply(&result, &base);
            free_matrix(&result);
            result = temp;
        }
        
        Matrix temp = matrix_multiply(&base, &base);
        free_matrix(&base);
        base = temp;
        
        exp >>= 1;
    }
    
    free_matrix(&base);
    return result;
}

// Fast matrix solution for small m
int solve_matrix(int n, int m) {
    Matrix T = create_matrix(m);
    
    // Fill transition matrix
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) {
                T.data[i][j] = 1;
            }
        }
    }
    
    // Compute T^(n-1)
    Matrix T_power = matrix_power(&T, n - 1);
    free_matrix(&T);
    
    // Calculate result
    int result = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) {
                result = add_mod(result, T_power.data[i][j]);
            }
        }
    }
    
    free_matrix(&T_power);
    return result;
}

// Ultra-optimized DP solution for large m
int solve_dp(int n, int m) {
    // Allocate arrays
    int* dp = (int*)malloc(m * sizeof(int));
    int* new_dp = (int*)malloc(m * sizeof(int));
    int* prefix_sum = (int*)malloc((m + 1) * sizeof(int));
    
    if (!dp || !new_dp || !prefix_sum) {
        if (dp) free(dp);
        if (new_dp) free(new_dp);
        if (prefix_sum) free(prefix_sum);
        return 0;  // Error fallback
    }
    
    // Initialize dp array
    for (int i = 0; i < m; i++) {
        dp[i] = 1;
    }
    
    // Build sequences
    for (int step = 0; step < n - 2; step++) {
        memset(new_dp, 0, m * sizeof(int));
        
        // Calculate prefix sums
        prefix_sum[0] = 0;
        for (int i = 0; i < m; i++) {
            prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
        }
        
        // Update dp array
        for (int i = 0; i < m; i++) {
            new_dp[i] = prefix_sum[MIN(m, m - i)];
        }
        
        // Swap dp and new_dp
        int* temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Final calculation with circular constraint
    int result = 0;
    
    // Pre-calculate prefix sum for faster final calculation
    prefix_sum[0] = 0;
    for (int i = 0; i < m; i++) {
        prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
    }
    
    // O(m²) calculation instead of O(m³)
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j < m) {
                int max_k = m - j - 1;
                if (max_k >= 0) {
                    result = add_mod(result, prefix_sum[max_k + 1]);
                }
            }
        }
    }
    
    free(dp);
    free(new_dp);
    free(prefix_sum);
    
    return result;
}

// Main solver function
int solve(int n, int m) {
    if (n == 1) return solve_n1(m);
    if (n == 2) return solve_n2(m);
    if (n == 3) return solve_n3(m);
    
    // For small m, use matrix exponentiation
    if (m <= 30) return solve_matrix(n, m);
    
    // For large m, use DP
    return solve_dp(n, m);
}

int main() {
    int n, m;
    
    // Fast input
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Calculate result
    int result = solve(n, m);
    
    // Fast output
    printf("%d\n", result);
    
    return 0;
}