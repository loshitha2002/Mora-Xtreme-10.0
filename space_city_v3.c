#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MOD 998244353

long long factorial(int n) {
    long long result = 1;
    for (int i = 1; i <= n; i++) {
        result = (result * i) % MOD;
    }
    return result;
}

// Function to calculate combinations C(n,k)
long long combination(int n, int k) {
    if (k > n || k < 0) return 0;
    if (k == 0 || k == n) return 1;
    
    long long result = 1;
    for (int i = 0; i < k; i++) {
        result = result * (n - i) / (i + 1);
    }
    return result;
}

int main() {
    int n, L, k;
    scanf("%d %d %d", &n, &L, &k);
    
    int* positions = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &positions[i]);
    }
    
    if (k <= 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // Key insight: We need to count all possible ways to:
    // 1. Choose exactly k buildings from n buildings: C(n,k)
    // 2. For each choice, arrange them in k! ways
    // 3. But we need to ensure they can fit in a continuous section
    
    long long total = 1; // Original configuration
    
    // For each subset of exactly k buildings
    long long ways_to_choose = combination(n, k);
    long long ways_to_arrange = factorial(k);
    
    // But we need to be more careful - not all subsets can be rearranged
    // Only those that can fit in a valid continuous section
    
    // Let's enumerate all possible continuous sections and count
    // the arrangements possible in each
    
    for (int i = 0; i <= n - k; i++) {
        // Consider k consecutive buildings starting from index i
        // These k buildings can definitely be rearranged in a section
        long long arrangements = factorial(k) - 1; // Exclude original
        total = (total + arrangements) % MOD;
    }
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}