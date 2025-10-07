#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
}

bool is_lexicographically_smaller(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return false;
}

// Optimized approach: try key patterns that tend to maximize synergy
void solve_case(int values[], int n) {
    if (n == 1) {
        printf("0\n%d\n", values[0]);
        return;
    }
    
    if (n == 2) {
        long long synergy = (long long)values[0] * values[1];
        if (values[0] <= values[1]) {
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
        } else {
            printf("%lld\n%d %d\n", synergy, values[1], values[0]);
        }
        return;
    }
    
    // Sort the values
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (values[j] > values[j + 1]) {
                int temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
    
    long long max_synergy = -1;
    int* best = (int*)malloc(n * sizeof(int));
    int* current = (int*)malloc(n * sizeof(int));
    
    // Strategy 1: Descending order (high values together)
    for (int i = 0; i < n; i++) {
        current[i] = values[n - 1 - i];
    }
    long long synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 2: Ascending order
    memcpy(current, values, n * sizeof(int));
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 3: Alternating high-low pattern
    int left = 0, right = n - 1;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            current[i] = values[right--];
        } else {
            current[i] = values[left++];
        }
    }
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 4: Reverse alternating pattern
    left = 0; right = n - 1;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            current[i] = values[left++];
        } else {
            current[i] = values[right--];
        }
    }
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 5: Place largest in middle to maximize products
    if (n >= 3) {
        memset(current, 0, n * sizeof(int));
        current[n/2] = values[n-1]; // largest in middle
        
        int pos = 0;
        for (int i = 0; i < n - 1; i++) {
            if (pos == n/2) pos++;
            current[pos++] = values[i];
        }
        
        synergy = calculate_synergy(current, n);
        if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
            max_synergy = synergy;
            memcpy(best, current, n * sizeof(int));
        }
    }
    
    // For small n, try brute force if feasible
    if (n <= 8) {
        // Generate all permutations for small cases
        memcpy(current, values, n * sizeof(int));
        
        // Simple permutation generation using recursive approach
        // This is a simplified version - for contest we'd need full implementation
        do {
            synergy = calculate_synergy(current, n);
            if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
                max_synergy = synergy;
                memcpy(best, current, n * sizeof(int));
            }
            
            // Next permutation logic (simplified)
            int i = n - 2;
            while (i >= 0 && current[i] >= current[i + 1]) i--;
            if (i < 0) break;
            
            int j = n - 1;
            while (current[j] <= current[i]) j--;
            
            int temp = current[i];
            current[i] = current[j];
            current[j] = temp;
            
            int left_idx = i + 1, right_idx = n - 1;
            while (left_idx < right_idx) {
                temp = current[left_idx];
                current[left_idx] = current[right_idx];
                current[right_idx] = temp;
                left_idx++;
                right_idx--;
            }
        } while (true);
    }
    
    printf("%lld\n", max_synergy);
    for (int i = 0; i < n; i++) {
        printf("%d", best[i]);
        if (i < n - 1) printf(" ");
    }
    printf("\n");
    
    free(best);
    free(current);
}

int main() {
    int t;
    scanf("%d", &t);
    
    while (t--) {
        int n;
        scanf("%d", &n);
        
        int* values = (int*)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            scanf("%d", &values[i]);
        }
        
        solve_case(values, n);
        
        free(values);
    }
    
    return 0;
}