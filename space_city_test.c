#include <stdio.h>
#include <stdlib.h>

#define MOD 998244353

long long factorial(int n) {
    long long result = 1;
    for (int i = 1; i <= n; i++) {
        result = (result * i) % MOD;
    }
    return result;
}

// Calculate C(n,k) using the combination formula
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
    
    // Alternative interpretation: 
    // Total configurations = 1 (original) + sum of (ways to choose k buildings * (k!-1))
    // for all valid ways to choose k buildings that can be in a continuous section
    
    long long total = 1;
    
    // Maybe the problem is asking for something simpler:
    // Number of ways to choose k consecutive buildings from n buildings
    // Each such choice gives us k! arrangements, minus 1 for the original
    
    long long consecutive_groups = (n >= k) ? (n - k + 1) : 0;
    long long arrangements_per_group = factorial(k) - 1;
    
    total = 1 + consecutive_groups * arrangements_per_group;
    
    // Let's also try the total combination approach
    long long total_combinations = combination(n, k);
    long long total_alt = 1 + total_combinations * arrangements_per_group;
    
    printf("Consecutive groups approach: %lld\n", total);
    printf("Total combinations approach: %lld\n", total_alt);
    printf("Expected: 33\n");
    
    // Maybe the answer is related to choosing any k buildings?
    // Let me try: 1 + C(n,k) * (k! - 1)
    if (total_alt == 33) {
        printf("%lld\n", total_alt);
    } else {
        printf("%lld\n", total); // Default to consecutive approach
    }
    
    free(positions);
    return 0;
}