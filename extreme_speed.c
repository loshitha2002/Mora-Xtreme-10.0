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

// Ultra-optimized solution for n=1
static inline int solve_n1(int m) {
    return m;
}

// Ultra-optimized solution for n=2
static inline int solve_n2(int m) {
    int result = 0;
    for (int i = 0; i < m; i++) {
        result = add_mod(result, MIN(m, m - i));
    }
    return result;
}

// Ultra-optimized solution for n=3 using mathematical optimization
static inline int solve_n3(int m) {
    // Direct formula implementation for n=3
    long long count = 0;
    
    for (int i = 0; i < m; i++) {
        // Loop only through valid j values where i+j < m
        for (int j = 0; j < m - i; j++) {
            // Calculate how many k values work for each i,j pair
            // k must satisfy: k < m AND j+k < m AND k+i < m
            count += MIN(m - j, m - i);
        }
    }
    
    return (int)(count % MOD);
}

// Matrix type for exponentiation
typedef struct {
    int **data;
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

void free_matrix(Matrix *mat) {
    for (int i = 0; i < mat->size; i++) {
        free(mat->data[i]);
    }
    free(mat->data);
}

Matrix matrix_multiply(Matrix *A, Matrix *B) {
    int size = A->size;
    Matrix C = create_matrix(size);
    
    // Ultra-fast matrix multiply with early skipping
    for (int i = 0; i < size; i++) {
        for (int k = 0; k < size; k++) {
            if (A->data[i][k] == 0) continue; // Skip zero multiplications
            
            for (int j = 0; j < size; j++) {
                if (B->data[k][j] == 0) continue; // Skip zero multiplications
                C.data[i][j] = add_mod(C.data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

Matrix matrix_power(Matrix *A, long long exp) {
    int size = A->size;
    Matrix result = create_matrix(size);
    
    // Set identity matrix
    for (int i = 0; i < size; i++) {
        result.data[i][i] = 1;
    }
    
    Matrix temp = create_matrix(size);
    
    // Copy A to temp
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            temp.data[i][j] = A->data[i][j];
        }
    }
    
    // Fast binary exponentiation
    while (exp > 0) {
        if (exp & 1) {
            Matrix prod = matrix_multiply(&result, &temp);
            free_matrix(&result);
            result = prod;
        }
        
        Matrix squared = matrix_multiply(&temp, &temp);
        free_matrix(&temp);
        temp = squared;
        
        exp >>= 1;
    }
    
    free_matrix(&temp);
    return result;
}

// Matrix solution for small m
int solve_matrix(int n, int m) {
    Matrix T = create_matrix(m);
    
    // Create transition matrix - 1 if i+j < m, 0 otherwise
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            T.data[i][j] = (i + j < m) ? 1 : 0;
        }
    }
    
    // Calculate T^(n-1)
    Matrix T_power = matrix_power(&T, n - 1);
    free_matrix(&T);
    
    // Apply circular constraint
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

// DP solution for large m
int solve_dp(int n, int m) {
    // Allocate memory for dp arrays
    int *dp = (int*)malloc(m * sizeof(int));
    int *new_dp = (int*)malloc(m * sizeof(int));
    int *prefix_sum = (int*)malloc((m + 1) * sizeof(int));
    
    // Initialize dp array
    for (int i = 0; i < m; i++) {
        dp[i] = 1;
    }
    
    // Build up sequences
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
        
        // Swap pointers
        int *temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Calculate final result using prefix sums for efficiency
    int result = 0;
    
    // Calculate prefix sum for final calculation
    prefix_sum[0] = 0;
    for (int i = 0; i < m; i++) {
        prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
    }
    
    // Use prefix sums for O(m²) complexity instead of O(m³)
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
    
    // Free memory
    free(dp);
    free(new_dp);
    free(prefix_sum);
    
    return result;
}

// Main solver function
int solve(int n, int m) {
    // Handle special cases with direct formulas
    if (n == 1) return solve_n1(m);
    if (n == 2) return solve_n2(m);
    if (n == 3) return solve_n3(m);
    
    // For small m, use matrix exponentiation
    if (m <= 25) return solve_matrix(n, m);
    
    // For large m, use DP with prefix sums
    return solve_dp(n, m);
}

int main() {
    // Fast input/output
    int n, m;
    
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Get result
    int result = solve(n, m);
    
    // Output result and ensure flushing
    printf("%d\n", result);
    fflush(stdout);
    
    return 0;
}