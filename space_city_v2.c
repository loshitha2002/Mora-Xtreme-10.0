#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MOD 998244353

// Function to calculate factorial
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
    
    // If k = 0 or k = 1, only original configuration
    if (k <= 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    long long total = 1; // Count original configuration
    
    // For each possible way to choose exactly k buildings
    // We need to count how many different continuous sections 
    // can contain exactly k specific buildings
    
    // Iterate through all possible combinations of k buildings
    for (int i = 0; i <= n - k; i++) {
        // For buildings from position i to i+k-1
        int left_pos = positions[i];      // leftmost building position
        int right_pos = positions[i + k - 1]; // rightmost building position
        
        // The continuous section must start at or before left_pos
        // and end at or after right_pos
        // But it also cannot include any other buildings
        
        int section_start = (i > 0) ? positions[i - 1] + 1 : 1;
        int section_end = (i + k < n) ? positions[i + k] - 1 : L;
        
        // Make sure the section includes our k buildings
        section_start = (section_start > left_pos) ? left_pos : section_start;
        section_end = (section_end < right_pos) ? right_pos : section_end;
        
        // Count ways to arrange k buildings (excluding original)
        long long arrangements = factorial(k) - 1;
        total = (total + arrangements) % MOD;
    }
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}