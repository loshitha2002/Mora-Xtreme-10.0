#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 998244353
#define MAX_SIZE 1000  // Adjust according to problem constraints

// Fast modular addition
static inline int add_mod(int a, int b) {
    int c = a + b;
    return c >= MOD ? c - MOD : c;
}

// Fast modular multiplication
static inline int mul_mod(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Matrix type for exponentiation
typedef struct {
    int **data;
    int rows, cols;
} Matrix;

// Initialize a new matrix of given dimensions
Matrix new_matrix(int rows, int cols) {
    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        mat.data[i] = (int*)calloc(cols, sizeof(int));
    }
    return mat;
}

// Free matrix memory
void free_matrix(Matrix *mat) {
    for (int i = 0; i < mat->rows; i++) {
        free(mat->data[i]);
    }
    free(mat->data);
}

// Create identity matrix
Matrix identity_matrix(int size) {
    Matrix mat = new_matrix(size, size);
    for (int i = 0; i < size; i++) {
        mat.data[i][i] = 1;
    }
    return mat;
}

// Matrix multiplication
Matrix matrix_multiply(const Matrix *A, const Matrix *B) {
    Matrix C = new_matrix(A->rows, B->cols);
    
    for (int i = 0; i < A->rows; i++) {
        for (int k = 0; k < A->cols; k++) {
            if (A->data[i][k] == 0) continue; // Skip if zero
            
            for (int j = 0; j < B->cols; j++) {
                C.data[i][j] = add_mod(C.data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

// Matrix power
Matrix matrix_power(Matrix *base, long long exp) {
    int size = base->rows;
    Matrix result = identity_matrix(size);
    Matrix temp = new_matrix(size, size);
    
    // Copy base to temp
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            temp.data[i][j] = base->data[i][j];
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

// Calculate min of two integers
static inline int min(int a, int b) {
    return a < b ? a : b;
}

// Main solver function
int solve_starship_power(int n, int m) {
    // Handle base cases
    if (n == 1) return m;
    
    // Handle n=2 case efficiently
    if (n == 2) {
        int result = 0;
        for (int i = 0; i < m; i++) {
            result = add_mod(result, min(m, m - i));
        }
        return result;
    }
    
    // Handle n=3 case efficiently
    if (n == 3) {
        int result = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if (i + j >= m) continue;
                
                // Count valid k's directly
                int max_k = min(m - 1, min(m - j - 1, m - i - 1));
                if (max_k >= 0) {
                    result = add_mod(result, max_k + 1);
                }
            }
        }
        return result;
    }
    
    // For small m, use matrix exponentiation approach
    if (m <= 100) {
        // Create transition matrix
        Matrix T = new_matrix(m, m);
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
        
        // Calculate result with circular constraint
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
    
    // For large m, use dynamic programming with prefix sums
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
            new_dp[i] = prefix_sum[min(m, m - i)];
        }
        
        // Swap dp and new_dp
        int *temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Calculate final result with circular constraint
    int result = 0;
    
    // Pre-calculate another prefix sum
    for (int i = 0; i < m; i++) {
        prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
    }
    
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

int main() {
    int n, m;
    
    // Read input
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Calculate and output result
    printf("%d\n", solve_starship_power(n, m));
    
    return 0;
}