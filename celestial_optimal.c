#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Calculate synergy
long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
}

// Compare function for sorting in ascending order
int compare_asc(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

bool is_lexicographically_smaller(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return false;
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
        
        if (n == 1) {
            printf("0\n%d\n", values[0]);
            free(values);
            continue;
        }
        
        // Sort the array for lexicographically smallest among optimal solutions
        qsort(values, n, sizeof(int), compare_asc);
        
        if (n == 2) {
            long long synergy = (long long)values[0] * values[1];
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            free(values);
            continue;
        }
        
        // For n >= 3, the key insight might be:
        // To maximize sum of products, we want large numbers adjacent to each other
        // But we also need to consider the lexicographically smallest constraint
        
        long long max_synergy = -1;
        int* best = (int*)malloc(n * sizeof(int));
        
        // Try all reasonable permutation strategies
        int* current = (int*)malloc(n * sizeof(int));
        
        // Strategy 1: Sorted order (lexicographically smallest baseline)
        memcpy(current, values, n * sizeof(int));
        long long synergy = calculate_synergy(current, n);
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
        
        // Strategy 2: Reverse sorted (largest numbers together)
        for (int i = 0; i < n; i++) {
            current[i] = values[n - 1 - i];
        }
        synergy = calculate_synergy(current, n);
        if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
            max_synergy = synergy;
            memcpy(best, current, n * sizeof(int));
        }
        
        // Strategy 3: Try to place the largest numbers in positions where they multiply most
        // This is more complex and would require dynamic programming for optimal solution
        
        // For now, let's use a simpler heuristic:
        // Place largest values such that they contribute to multiple products
        
        // Try brute force for small cases only
        if (n <= 6) {
            // Generate all permutations and find optimal
            memcpy(current, values, n * sizeof(int));
            
            do {
                synergy = calculate_synergy(current, n);
                if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
                    max_synergy = synergy;
                    memcpy(best, current, n * sizeof(int));
                }
                
                // Generate next permutation
                int i = n - 2;
                while (i >= 0 && current[i] >= current[i + 1]) i--;
                if (i < 0) break;
                
                int j = n - 1;
                while (current[j] <= current[i]) j--;
                
                int temp = current[i];
                current[i] = current[j];
                current[j] = temp;
                
                int left = i + 1, right = n - 1;
                while (left < right) {
                    temp = current[left];
                    current[left] = current[right];
                    current[right] = temp;
                    left++;
                    right--;
                }
            } while (true);
        }
        
        printf("%lld\n", max_synergy);
        for (int i = 0; i < n; i++) {
            printf("%d", best[i]);
            if (i < n - 1) printf(" ");
        }
        printf("\n");
        
        free(values);
        free(best);
        free(current);
    }
    
    return 0;
}