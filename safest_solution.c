#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Modulus for all calculations
const int MOD = 998244353;

// Fast modular addition that avoids overflow
int add_mod(int a, int b) {
    int res = a + b;
    if (res >= MOD) res -= MOD;
    return res;
}

// Fast modular multiplication that avoids overflow
int mul_mod(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Min function
int min_val(int a, int b) {
    return (a < b) ? a : b;
}

// Calculates all valid configurations for n=1
int solve_n1(int m) {
    return m;
}

// Calculates all valid configurations for n=2
int solve_n2(int m) {
    int result = 0;
    for (int i = 0; i < m; i++) {
        result = add_mod(result, min_val(m, m - i));
    }
    return result;
}

// Calculates all valid configurations for n=3 - explicit enumeration for correctness
int solve_n3(int m) {
    int result = 0;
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

// For n=4, we enumerate all possibilities explicitly for correctness
int solve_n4(int m) {
    int result = 0;
    for (int a = 0; a < m; a++) {
        for (int b = 0; b < m; b++) {
            if (a + b >= m) continue;
            for (int c = 0; c < m; c++) {
                if (b + c >= m) continue;
                for (int d = 0; d < m; d++) {
                    if (c + d < m && d + a < m) {
                        result = add_mod(result, 1);
                    }
                }
            }
        }
    }
    return result;
}

// Matrix structure for exponentiation method
typedef struct {
    int** data;
    int size;
} Matrix;

// Create a new matrix
Matrix* create_matrix(int size) {
    Matrix* mat = (Matrix*)malloc(sizeof(Matrix));
    if (!mat) return NULL;
    
    mat->size = size;
    mat->data = (int**)malloc(size * sizeof(int*));
    if (!mat->data) {
        free(mat);
        return NULL;
    }
    
    for (int i = 0; i < size; i++) {
        mat->data[i] = (int*)calloc(size, sizeof(int));
        if (!mat->data[i]) {
            for (int j = 0; j < i; j++) free(mat->data[j]);
            free(mat->data);
            free(mat);
            return NULL;
        }
    }
    
    return mat;
}

// Free a matrix
void free_matrix(Matrix* mat) {
    if (!mat) return;
    
    if (mat->data) {
        for (int i = 0; i < mat->size; i++) {
            free(mat->data[i]);
        }
        free(mat->data);
    }
    
    free(mat);
}

// Multiply two matrices
Matrix* matrix_multiply(Matrix* A, Matrix* B) {
    if (!A || !B || A->size != B->size) return NULL;
    
    int size = A->size;
    Matrix* C = create_matrix(size);
    if (!C) return NULL;
    
    for (int i = 0; i < size; i++) {
        for (int k = 0; k < size; k++) {
            if (A->data[i][k] == 0) continue;  // Skip multiplication by zero
            
            for (int j = 0; j < size; j++) {
                C->data[i][j] = add_mod(C->data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

// Create identity matrix
Matrix* create_identity(int size) {
    Matrix* mat = create_matrix(size);
    if (!mat) return NULL;
    
    for (int i = 0; i < size; i++) {
        mat->data[i][i] = 1;
    }
    
    return mat;
}

// Matrix power using binary exponentiation
Matrix* matrix_power(Matrix* base, long long exp) {
    if (!base || exp < 0) return NULL;
    
    int size = base->size;
    Matrix* result = create_identity(size);
    if (!result) return NULL;
    
    Matrix* temp = create_matrix(size);
    if (!temp) {
        free_matrix(result);
        return NULL;
    }
    
    // Copy base to temp
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            temp->data[i][j] = base->data[i][j];
        }
    }
    
    while (exp > 0) {
        if (exp & 1) {
            Matrix* new_result = matrix_multiply(result, temp);
            free_matrix(result);
            if (!new_result) {
                free_matrix(temp);
                return NULL;
            }
            result = new_result;
        }
        
        Matrix* new_temp = matrix_multiply(temp, temp);
        free_matrix(temp);
        if (!new_temp) {
            free_matrix(result);
            return NULL;
        }
        temp = new_temp;
        
        exp >>= 1;
    }
    
    free_matrix(temp);
    return result;
}

// Dynamic programming solution for larger values
int solve_dp(int n, int m) {
    // Allocate arrays
    int* dp = (int*)calloc(m, sizeof(int));
    int* new_dp = (int*)calloc(m, sizeof(int));
    int* prefix_sum = (int*)calloc(m + 1, sizeof(int));
    
    if (!dp || !new_dp || !prefix_sum) {
        if (dp) free(dp);
        if (new_dp) free(new_dp);
        if (prefix_sum) free(prefix_sum);
        return 0;
    }
    
    // Initialize dp - start with single value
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
        
        // Update dp array with transitions
        for (int i = 0; i < m; i++) {
            new_dp[i] = prefix_sum[min_val(m, m - i)];
        }
        
        // Swap dp arrays
        int* temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Apply circular constraint
    int result = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j >= m) continue;
            
            int valid_count = 0;
            for (int k = 0; k < m; k++) {
                if (j + k < m) {
                    valid_count = add_mod(valid_count, dp[k]);
                }
            }
            
            result = add_mod(result, valid_count);
        }
    }
    
    free(dp);
    free(new_dp);
    free(prefix_sum);
    
    return result;
}

// Main solver function that handles all cases
int solve_starship_power(int n, int m) {
    // Handle special cases directly
    if (n == 1) return solve_n1(m);
    if (n == 2) return solve_n2(m);
    if (n == 3) return solve_n3(m);
    if (n == 4) return solve_n4(m);
    
    // For small m, use matrix exponentiation
    if (m <= 50) {
        Matrix* T = create_matrix(m);
        if (!T) return 0;  // Fallback on failure
        
        // Fill transition matrix
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                T->data[i][j] = (i + j < m) ? 1 : 0;
            }
        }
        
        // Calculate T^(n-1)
        Matrix* T_power = matrix_power(T, n - 1);
        free_matrix(T);
        
        if (!T_power) return 0;  // Fallback on failure
        
        // Apply circular constraint
        int result = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if (i + j < m) {
                    result = add_mod(result, T_power->data[i][j]);
                }
            }
        }
        
        free_matrix(T_power);
        return result;
    }
    
    // For larger m, use dynamic programming
    return solve_dp(n, m);
}

int main() {
    // Fast I/O
    int n, m;
    
    // Read input
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Validate input
    if (n < 1 || m < 1 || n > 1000000000 || m > 1000000) {
        return 0;
    }
    
    // Calculate result
    int result = solve_starship_power(n, m);
    
    // Output result
    printf("%d\n", result);
    fflush(stdout);
    
    return 0;
}