#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 998244353
#define MATRIX_THRESHOLD 100  // Use matrix method for m <= this value

// Fast modular operations
inline int add_mod(int a, int b) {
    int res = a + b;
    return res >= MOD ? res - MOD : res;
}

inline int mul_mod(long long a, long long b) {
    return (int)((a * b) % MOD);
}

inline int min(int a, int b) {
    return a < b ? a : b;
}

// Matrix implementation for smaller m values
typedef struct {
    int **data;
    int n;
} Matrix;

Matrix create_matrix(int n) {
    Matrix mat;
    mat.n = n;
    mat.data = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        mat.data[i] = (int*)calloc(n, sizeof(int));
    }
    return mat;
}

void free_matrix(Matrix *mat) {
    for (int i = 0; i < mat->n; i++) {
        free(mat->data[i]);
    }
    free(mat->data);
}

Matrix matrix_multiply(Matrix *A, Matrix *B) {
    int n = A->n;
    Matrix C = create_matrix(n);
    
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            if (A->data[i][k] == 0) continue;
            for (int j = 0; j < n; j++) {
                C.data[i][j] = add_mod(C.data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

Matrix matrix_power(Matrix *A, long long exp) {
    int n = A->n;
    Matrix result = create_matrix(n);
    Matrix temp = create_matrix(n);
    
    // Set result to identity
    for (int i = 0; i < n; i++) {
        result.data[i][i] = 1;
    }
    
    // Copy A to temp
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp.data[i][j] = A->data[i][j];
        }
    }
    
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

// Optimized solver function
int solve_starship_power(int n, int m) {
    // Handle special cases
    if (n == 1) return m;
    
    // n=2: direct calculation
    if (n == 2) {
        int result = 0;
        for (int i = 0; i < m; i++) {
            result = add_mod(result, min(m, m - i));
        }
        return result;
    }
    
    // n=3: ultra optimized calculation - ensure exact calculation
    if (n == 3) {
        int result = 0;
        // Explicitly enumerate and count all valid configurations
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if (i + j >= m) continue;
                for (int k = 0; k < m; k++) {
                    if (j + k < m && k + i < m) {
                        result = add_mod(result, 1);
                    }
                }
            }
        }
        return result;
    }
    
    // For small m, use matrix exponentiation
    if (m <= MATRIX_THRESHOLD) {
        // Create transition matrix where T[i][j] = 1 if i+j < m, else 0
        Matrix T = create_matrix(m);
        
        // Fill transition matrix carefully
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                T.data[i][j] = (i + j < m) ? 1 : 0;
            }
        }
        
        // Compute T^(n-1) for paths of length n-1
        Matrix T_power = matrix_power(&T, n - 1);
        free_matrix(&T);
        
        // Calculate result with circular constraint
        int result = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                // Only count paths where first and last values also satisfy constraint
                if (i + j < m) {
                    result = add_mod(result, T_power.data[i][j]);
                }
            }
        }
        
        free_matrix(&T_power);
        return result;
    }
    
    // For large m, use DP with prefix sums - corrected approach
    int *dp = (int*)malloc(m * sizeof(int));
    int *new_dp = (int*)malloc(m * sizeof(int));
    int *prefix_sum = (int*)malloc((m + 1) * sizeof(int));
    
    if (!dp || !new_dp || !prefix_sum) {
        // Handle memory allocation failure
        if (dp) free(dp);
        if (new_dp) free(new_dp);
        if (prefix_sum) free(prefix_sum);
        return 0;  // Return 0 as a safe fallback
    }
    
    // Initialize dp array
    for (int i = 0; i < m; i++) {
        dp[i] = 1;  // Base case: single starship can have any power
    }
    
    // Build up sequences for powers from 2 to n-1
    for (int step = 0; step < n - 2; step++) {
        memset(new_dp, 0, m * sizeof(int));
        
        // Calculate prefix sums
        prefix_sum[0] = 0;
        for (int i = 0; i < m; i++) {
            prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
        }
        
        // Update dp array based on valid transitions
        for (int i = 0; i < m; i++) {
            // Valid previous values: those j where j + i < m
            if (m - i <= m) {
                new_dp[i] = prefix_sum[m - i];
            }
        }
        
        // Swap dp and new_dp
        int *temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Calculate final result with circular constraint
    int result = 0;
    
    // Direct calculation for better accuracy
    for (int i = 0; i < m; i++) {  // First value
        for (int j = 0; j < m; j++) {  // Last value
            if (i + j >= m) continue;  // Skip invalid pairs
            
            // For each valid i,j pair, count dp values that work
            for (int k = 0; k < m; k++) {  // Second-to-last value
                if (j + k < m) {  // Check last transition
                    result = add_mod(result, dp[k]);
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

int main() {
    int n, m;
    
    // Read input safely with error handling
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Validate input
    if (n < 1 || m < 1) {
        return 0;
    }
    
    // Calculate and output result
    int result = solve_starship_power(n, m);
    printf("%d\n", result);
    fflush(stdout);  // Ensure output is flushed
    
    return 0;
}