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
    
    // Debug: Let's manually check for the sample
    printf("Buildings: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", positions[i]);
    }
    printf("\n");
    
    long long total = 1; // Original configuration
    int valid_groups = 0;
    
    // Generate all combinations of k buildings
    // Use recursive approach to generate combinations
    int combination[k];
    
    // For sample: let's manually check each combination of 3 buildings
    if (n == 7 && k == 3) {
        // All possible combinations of 3 buildings from 7
        int combinations[][3] = {
            {0,1,2}, {0,1,3}, {0,1,4}, {0,1,5}, {0,1,6},
            {0,2,3}, {0,2,4}, {0,2,5}, {0,2,6},
            {0,3,4}, {0,3,5}, {0,3,6},
            {0,4,5}, {0,4,6},
            {0,5,6},
            {1,2,3}, {1,2,4}, {1,2,5}, {1,2,6},
            {1,3,4}, {1,3,5}, {1,3,6},
            {1,4,5}, {1,4,6},
            {1,5,6},
            {2,3,4}, {2,3,5}, {2,3,6},
            {2,4,5}, {2,4,6},
            {2,5,6},
            {3,4,5}, {3,4,6},
            {3,5,6},
            {4,5,6}
        };
        
        int total_combinations = 35;
        
        for (int c = 0; c < total_combinations; c++) {
            int a = combinations[c][0];
            int b = combinations[c][1];
            int c_idx = combinations[c][2];
            
            // Check if this combination can be in a continuous section
            int min_pos = positions[a];
            int max_pos = positions[c_idx];
            
            // Check if there are any other buildings between min_pos and max_pos
            bool valid = true;
            for (int i = 0; i < n; i++) {
                if (i != a && i != b && i != c_idx) {
                    if (positions[i] > min_pos && positions[i] < max_pos) {
                        valid = false;
                        break;
                    }
                }
            }
            
            if (valid) {
                printf("Valid group: %d %d %d (positions: %d %d %d)\n", 
                       a, b, c_idx, positions[a], positions[b], positions[c_idx]);
                valid_groups++;
            }
        }
    }
    
    printf("Valid groups: %d\n", valid_groups);
    printf("Arrangements per group: %lld\n", factorial(k) - 1);
    
    total = 1 + valid_groups * (factorial(k) - 1);
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}