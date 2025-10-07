#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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
    
    // If k = 0, only one configuration (original)
    if (k == 0) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // If k = 1, rearranging 1 building doesn't change anything
    if (k == 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // Count the number of ways to choose k consecutive buildings
    // and the number of ways to arrange them
    
    long long total_configurations = 1; // Original configuration
    
    // For each possible starting position of k consecutive buildings
    for (int start = 0; start <= n - k; start++) {
        // Check if we can select k consecutive buildings starting from 'start'
        // We need exactly k buildings in this section
        
        // Calculate how many ways we can arrange k buildings
        long long arrangements = factorial(k);
        
        // Subtract 1 because the original arrangement is already counted
        total_configurations = (total_configurations + arrangements - 1) % MOD;
    }
    
    printf("%lld\n", total_configurations);
    
    free(positions);
    return 0;
}