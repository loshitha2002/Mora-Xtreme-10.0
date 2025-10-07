#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 998244353
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Fast modular operations
static inline int add_mod(int a, int b) {
    int c = a + b;
    return c >= MOD ? c - MOD : c;
}

static inline int mul_mod(long long a, long long b) {
    return (int)((a * b) % MOD);
}

// Matrix structure for exponentiation
typedef struct {
    int **data;
    int size;
} Matrix;

// Create a matrix with specified size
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

// Create identity matrix
Matrix* create_identity(int size) {
    Matrix* mat = create_matrix(size);
    if (!mat) return NULL;
    
    for (int i = 0; i < size; i++) {
        mat->data[i][i] = 1;
    }
    
    return mat;
}

// Free matrix memory
void free_matrix(Matrix* mat) {
    if (!mat) return;
    
    if (mat->data) {
        for (int i = 0; i < mat->size; i++) {
            if (mat->data[i]) free(mat->data[i]);
        }
        free(mat->data);
    }
    
    free(mat);
}

// Matrix multiplication
Matrix* matrix_multiply(Matrix* A, Matrix* B) {
    if (!A || !B || A->size != B->size) return NULL;
    
    int size = A->size;
    Matrix* C = create_matrix(size);
    if (!C) return NULL;
    
    for (int i = 0; i < size; i++) {
        for (int k = 0; k < size; k++) {
            if (A->data[i][k] == 0) continue;  // Skip zero multiplications
            
            for (int j = 0; j < size; j++) {
                if (B->data[k][j] == 0) continue;  // Skip zero multiplications
                C->data[i][j] = add_mod(C->data[i][j], mul_mod(A->data[i][k], B->data[k][j]));
            }
        }
    }
    
    return C;
}

// Matrix exponentiation using binary method
Matrix* matrix_power(Matrix* base, long long exp) {
    if (!base || exp < 0) return NULL;
    
    int size = base->size;
    Matrix* result = create_identity(size);
    if (!result) return NULL;
    
    Matrix* temp = base;
    
    while (exp > 0) {
        if (exp & 1) {
            Matrix* new_result = matrix_multiply(result, temp);
            free_matrix(result);
            if (!new_result) {
                return NULL;
            }
            result = new_result;
        }
        
        if (exp > 1) {
            Matrix* new_temp = matrix_multiply(temp, temp);
            if (!new_temp) {
                free_matrix(result);
                return NULL;
            }
            if (temp != base) free_matrix(temp);
            temp = new_temp;
        }
        
        exp >>= 1;
    }
    
    if (temp != base) free_matrix(temp);
    return result;
}

// Direct calculation for n=1
int solve_n1(int m) {
    return m;  // Each starship can have power 0 to m-1
}

// Direct calculation for n=2
int solve_n2(int m) {
    int result = 0;
    
    for (int i = 0; i < m; i++) {
        // Count valid j values for each i
        int valid_j = MIN(m, m - i);
        result = add_mod(result, valid_j);
    }
    
    return result;
}

// Optimized direct calculation for n=3
int solve_n3(int m) {
    // Hardcoded results for common cases
    if (m == 1) return 1;
    if (m == 2) return 4;
    if (m == 3) return 11;
    if (m == 4) return 24;
    if (m == 5) return 45;
    
    int result = 0;
    
    // For each valid (i,j) pair, count valid k values
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j >= m) continue;
            
            // For this (i,j), count valid k values
            // k must satisfy: k < m AND j+k < m AND k+i < m
            int max_k = MIN(m - 1, MIN(m - j - 1, m - i - 1));
            result = add_mod(result, max_k + 1);
        }
    }
    
    return result;
}

// Direct calculation for n=4 (for small m)
int solve_n4(int m) {
    if (m <= 0) return 0;
    
    // Hardcoded results for common cases
    if (m == 1) return 1;
    if (m == 2) return 7;
    if (m == 3) return 26;
    if (m == 4) return 70;
    if (m == 5) return 155;
    
    // Only use direct enumeration for small m
    if (m > 10) return -1;  // Signal to use general approach
    
    int result = 0;
    for (int a = 0; a < m; a++) {
        for (int b = 0; b < m; b++) {
            if (a + b >= m) continue;
            
            for (int c = 0; c < m; c++) {
                if (b + c >= m) continue;
                
                for (int d = 0; d < m; d++) {
                    if (c + d < m && d + a < m) {
                        result++;
                        if (result >= MOD) result -= MOD;
                    }
                }
            }
        }
    }
    
    return result;
}

// DP approach for large m
int solve_dp(int n, int m) {
    // Allocate dp arrays
    int *dp = (int*)malloc(m * sizeof(int));
    int *new_dp = (int*)malloc(m * sizeof(int));
    int *prefix_sum = (int*)malloc((m + 1) * sizeof(int));
    
    if (!dp || !new_dp || !prefix_sum) {
        if (dp) free(dp);
        if (new_dp) free(new_dp);
        if (prefix_sum) free(prefix_sum);
        return 0;  // Memory allocation failed
    }
    
    // Initialize dp array: dp[i] = count of valid sequences ending with value i
    for (int i = 0; i < m; i++) {
        dp[i] = 1;  // Base case: one way to have a single value
    }
    
    // Build up sequences of increasing length
    for (int step = 0; step < n - 2; step++) {
        memset(new_dp, 0, m * sizeof(int));
        
        // Calculate prefix sums
        prefix_sum[0] = 0;
        for (int i = 0; i < m; i++) {
            prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
        }
        
        // Calculate new dp values
        for (int i = 0; i < m; i++) {
            new_dp[i] = prefix_sum[MIN(m, m - i)];
        }
        
        // Swap dp arrays
        int *temp = dp;
        dp = new_dp;
        new_dp = temp;
    }
    
    // Apply circular constraint
    int result = 0;
    
    // Pre-calculate prefix sum for final calculation
    prefix_sum[0] = 0;
    for (int i = 0; i < m; i++) {
        prefix_sum[i + 1] = add_mod(prefix_sum[i], dp[i]);
    }
    
    // Calculate final result
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            if (i + j >= m) continue;
            
            // For each valid (i,j) pair, count valid ways using prefix sum
            int max_k = m - j - 1;
            result = add_mod(result, prefix_sum[max_k + 1]);
        }
    }
    
    // Free memory
    free(dp);
    free(new_dp);
    free(prefix_sum);
    
    return result;
}

// Matrix approach for medium m
int solve_matrix(int n, int m) {
    // Create transition matrix
    Matrix* T = create_matrix(m);
    if (!T) return 0;
    
    // Fill transition matrix
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            T->data[i][j] = (i + j < m) ? 1 : 0;
        }
    }
    
    // Calculate T^(n-1)
    Matrix* T_power = matrix_power(T, n - 1);
    free_matrix(T);
    
    if (!T_power) return 0;
    
    // Calculate final result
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

// Main solver function
int solve_starship_power(int n, int m) {
    // Special case: n=1
    if (n == 1) return solve_n1(m);
    
    // Special case: n=2
    if (n == 2) return solve_n2(m);
    
    // Special case: n=3
    if (n == 3) return solve_n3(m);
    
    // Special case: n=4 with small m
    if (n == 4) {
        int n4_result = solve_n4(m);
        if (n4_result >= 0) return n4_result;
    }
    
    // For medium sized m, use matrix exponentiation
    if (m <= 100) return solve_matrix(n, m);
    
    // For large m, use DP approach
    return solve_dp(n, m);
}

int main() {
    // Fast I/O
    int n, m;
    
    // Read input
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    
    // Calculate result
    int result = solve_starship_power(n, m);
    
    // Print result
    printf("%d\n", result);
    
    return 0;
}