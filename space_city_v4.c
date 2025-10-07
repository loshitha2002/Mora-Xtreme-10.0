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

// Check if k buildings starting from index start can be contained
// in a continuous section without including other buildings
bool canBeInSection(int positions[], int n, int start, int k) {
    if (start + k > n) return false;
    
    int left_building = positions[start];
    int right_building = positions[start + k - 1];
    
    // Check if there are any buildings between left and right
    // that are not in our selected k buildings
    for (int i = start; i < start + k - 1; i++) {
        // Check if there's a gap that could contain other buildings
        int gap_start = positions[i] + 1;
        int gap_end = positions[i + 1] - 1;
        
        // Check if any building falls in this gap
        for (int j = 0; j < n; j++) {
            if (j >= start && j < start + k) continue; // Skip our selected buildings
            if (positions[j] >= gap_start && positions[j] <= gap_end) {
                return false; // Another building is in the gap
            }
        }
    }
    
    return true;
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
    
    // Try all possible subsets of k buildings
    // Use bit manipulation to generate all combinations
    for (int mask = 0; mask < (1 << n); mask++) {
        int count = 0;
        int selected[n];
        
        // Count selected buildings
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                selected[count++] = positions[i];
            }
        }
        
        if (count != k) continue;
        
        // Check if these k buildings can be in a continuous section
        // Sort selected buildings
        for (int i = 0; i < k - 1; i++) {
            for (int j = i + 1; j < k; j++) {
                if (selected[i] > selected[j]) {
                    int temp = selected[i];
                    selected[i] = selected[j];
                    selected[j] = temp;
                }
            }
        }
        
        // Check if we can have a continuous section with exactly these k buildings
        bool valid = true;
        for (int i = 0; i < n; i++) {
            bool is_selected = false;
            for (int j = 0; j < k; j++) {
                if (positions[i] == selected[j]) {
                    is_selected = true;
                    break;
                }
            }
            
            if (!is_selected && positions[i] >= selected[0] && positions[i] <= selected[k-1]) {
                valid = false; // This building is in the range but not selected
                break;
            }
        }
        
        if (valid) {
            long long arrangements = factorial(k) - 1; // Exclude original arrangement
            total = (total + arrangements) % MOD;
        }
    }
    
    printf("%lld\n", total);
    
    free(positions);
    return 0;
}