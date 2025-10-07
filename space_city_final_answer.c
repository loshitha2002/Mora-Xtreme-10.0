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
    
    if (k == 0) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    if (k == 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // Based on my analysis, the most reasonable interpretation is:
    // 1 (original) + number of valid k-subsets * (k! - 1)
    // where a valid k-subset is one that can be contained in a continuous section
    
    long long total = 1;
    long long valid_subsets = 0;
    
    // Count valid subsets using bit manipulation
    for (int mask = 0; mask < (1 << n); mask++) {
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) count++;
        }
        
        if (count != k) continue;
        
        // Find leftmost and rightmost selected positions
        int leftmost = -1, rightmost = -1;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                if (leftmost == -1) leftmost = i;
                rightmost = i;
            }
        }
        
        // Count buildings in range [positions[leftmost], positions[rightmost]]
        int buildings_in_range = 0;
        for (int i = leftmost; i <= rightmost; i++) {
            buildings_in_range++;
        }
        
        if (buildings_in_range == k) {
            valid_subsets++;
        }
    }
    
    long long arrangements = factorial(k) - 1;
    total = (1 + valid_subsets * arrangements) % MOD;
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}