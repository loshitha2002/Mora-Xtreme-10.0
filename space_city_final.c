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
    
    long long total = 1; // Original configuration
    
    // Key insight: For any subset of k buildings, we can potentially
    // choose a continuous section that contains exactly those k buildings
    // We need to count all such valid subsets
    
    // Use bit manipulation to iterate through all subsets of size k
    for (int mask = 0; mask < (1 << n); mask++) {
        // Count bits set in mask
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) count++;
        }
        
        if (count != k) continue;
        
        // Extract the selected buildings
        int selected_indices[k];
        int idx = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                selected_indices[idx++] = i;
            }
        }
        
        // Check if we can find a continuous section containing exactly these k buildings
        int leftmost = positions[selected_indices[0]];
        int rightmost = positions[selected_indices[k-1]];
        
        // Count how many buildings from our original array fall in range [leftmost, rightmost]
        int buildings_in_range = 0;
        for (int i = 0; i < n; i++) {
            if (positions[i] >= leftmost && positions[i] <= rightmost) {
                buildings_in_range++;
            }
        }
        
        // If exactly k buildings are in this range, then we can choose 
        // a continuous section [leftmost, rightmost] that contains exactly these k buildings
        if (buildings_in_range == k) {
            // Add the number of distinct arrangements (excluding original)
            long long arrangements = factorial(k) - 1;
            total = (total + arrangements) % MOD;
        }
    }
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}