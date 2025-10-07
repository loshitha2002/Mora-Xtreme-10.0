#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

int compare_asc(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int compare_desc(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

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

bool next_permutation(int arr[], int n) {
    int i = n - 2;
    while (i >= 0 && arr[i] >= arr[i + 1]) i--;
    if (i < 0) return false;
    
    int j = n - 1;
    while (arr[j] <= arr[i]) j--;
    
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
    
    int left = i + 1, right = n - 1;
    while (left < right) {
        temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }
    return true;
}

// Optimized heuristic for larger arrays
void solve_large(int values[], int n) {
    long long max_synergy = -1;
    int* best = (int*)malloc(n * sizeof(int));
    int* current = (int*)malloc(n * sizeof(int));
    
    // Strategy 1: Sort ascending (lexicographically smallest baseline)
    qsort(values, n, sizeof(int), compare_asc);
    memcpy(current, values, n * sizeof(int));
    long long synergy = calculate_synergy(current, n);
    max_synergy = synergy;
    memcpy(best, current, n * sizeof(int));
    
    // Strategy 2: Sort descending (maximize products)
    qsort(values, n, sizeof(int), compare_desc);
    memcpy(current, values, n * sizeof(int));
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 3: Intelligent placement - largest values in positions where they contribute most
    // Sort ascending first
    qsort(values, n, sizeof(int), compare_asc);
    
    // Try placing largest values in middle positions
    memset(current, 0, n * sizeof(int));
    
    // Fill from largest to smallest, prioritizing middle positions
    bool* used = (bool*)calloc(n, sizeof(bool));
    int* sorted_desc = (int*)malloc(n * sizeof(int));
    memcpy(sorted_desc, values, n * sizeof(int));
    qsort(sorted_desc, n, sizeof(int), compare_desc);
    
    // Place largest value in center, then expand outward
    int center = n / 2;
    current[center] = sorted_desc[0];
    
    int left = center - 1;
    int right = center + 1;
    
    for (int i = 1; i < n; i++) {
        if (left >= 0 && (right >= n || i % 2 == 1)) {
            current[left--] = sorted_desc[i];
        } else if (right < n) {
            current[right++] = sorted_desc[i];
        }
    }
    
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    // Strategy 4: Alternating pattern
    qsort(values, n, sizeof(int), compare_asc);
    int left_idx = 0, right_idx = n - 1;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            current[i] = values[right_idx--];
        } else {
            current[i] = values[left_idx++];
        }
    }
    
    synergy = calculate_synergy(current, n);
    if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
    }
    
    printf("%lld\n", max_synergy);
    for (int i = 0; i < n; i++) {
        printf("%d", best[i]);
        if (i < n - 1) printf(" ");
    }
    printf("\n");
    
    free(best);
    free(current);
    free(used);
    free(sorted_desc);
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
        
        if (n == 2) {
            qsort(values, n, sizeof(int), compare_asc);
            long long synergy = (long long)values[0] * values[1];
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            free(values);
            continue;
        }
        
        // Use brute force for small arrays, heuristics for large ones
        if (n <= 8) {
            // Brute force for small cases
            qsort(values, n, sizeof(int), compare_asc);
            
            long long max_synergy = calculate_synergy(values, n);
            int* best = (int*)malloc(n * sizeof(int));
            memcpy(best, values, n * sizeof(int));
            
            do {
                long long synergy = calculate_synergy(values, n);
                if (synergy > max_synergy || 
                    (synergy == max_synergy && is_lexicographically_smaller(values, best, n))) {
                    max_synergy = synergy;
                    memcpy(best, values, n * sizeof(int));
                }
            } while (next_permutation(values, n));
            
            printf("%lld\n", max_synergy);
            for (int i = 0; i < n; i++) {
                printf("%d", best[i]);
                if (i < n - 1) printf(" ");
            }
            printf("\n");
            
            free(best);
        } else {
            // Use heuristics for larger cases
            solve_large(values, n);
        }
        
        free(values);
    }
    
    return 0;
}