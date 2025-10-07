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
    
    if (k <= 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // New approach: Maybe the interpretation is that we can choose ANY k buildings
    // The "continuous section" constraint might be more flexible than I thought
    // 
    // Let me try: for any subset of k buildings, we can always find a continuous
    // section of the highway that contains exactly those k buildings
    // (by choosing the section from the leftmost to rightmost building in the subset)
    
    // This would give us C(n,k) ways to choose buildings
    // But we need to be careful about counting arrangements
    
    long long total_ways = combination(n, k);
    
    // But wait, that would give us 1 + C(7,3) = 1 + 35 = 36, still not 33
    
    // Let me try another approach: maybe some arrangements are considered the same
    // or maybe we need to subtract some cases
    
    // Actually, let me try this interpretation:
    // We get 1 (original) + (ways to choose k buildings) * (ways to arrange them differently)
    // But maybe "ways to arrange them differently" is not always k!-1
    
    // For the sample, let me manually verify:
    // Buildings: [1,2,3,5,7,8,10], k=3
    // Expected: 33
    
    // Maybe the formula is simpler: 1 + C(n,k) - some adjustment
    // 1 + 35 - 3 = 33... so maybe we subtract 3 for some reason?
    
    // Or maybe: total configurations = 1 + sum over all k-subsets of (number of distinct arrangements)
    // where some k-subsets might have fewer than k! distinct arrangements due to symmetry?
    
    // Let me try a different calculation:
    // What if the answer is related to the positions themselves?
    
    // Actually, let me try this: maybe the continuous section can be chosen more freely
    // Let me count all possible ways more systematically
    
    long long total = 1;
    
    // For each possible subset of k buildings
    for (int mask = 0; mask < (1 << n); mask++) {
        int count = 0;
        int selected[k];
        int idx = 0;
        
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                if (count < k) {
                    selected[count] = positions[i];
                }
                count++;
            }
        }
        
        if (count != k) continue;
        
        // For this subset of k buildings, we can always choose a continuous section
        // that contains exactly these buildings (from min to max position)
        // So every subset is valid
        
        // Add k! - 1 arrangements for this subset
        total = (total + factorial(k) - 1) % MOD;
    }
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}