#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to calculate synergy of an arrangement
long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
}

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// A utility function to check if this permutation is better
// Returns true if perm is better (higher synergy or lexicographically smaller)
bool is_better_permutation(int perm[], int best[], int n, long long perm_synergy, long long best_synergy) {
    if (perm_synergy > best_synergy) {
        return true;
    } else if (perm_synergy == best_synergy) {
        // Check lexicographically
        for (int i = 0; i < n; i++) {
            if (perm[i] < best[i]) {
                return true;
            } else if (perm[i] > best[i]) {
                return false;
            }
        }
    }
    return false;
}

// Function to generate all permutations and find the best one
void generate_permutations(int arr[], int start, int end, int n, int best_perm[], long long *best_synergy) {
    if (start == end) {
        // Calculate synergy for this permutation
        long long synergy = calculate_synergy(arr, n);
        
        // Update best permutation if this one is better
        if (is_better_permutation(arr, best_perm, n, synergy, *best_synergy)) {
            *best_synergy = synergy;
            for (int i = 0; i < n; i++) {
                best_perm[i] = arr[i];
            }
        }
        return;
    }
    
    for (int i = start; i <= end; i++) {
        // Swap to create a new permutation
        swap(&arr[start], &arr[i]);
        
        // Recursively generate all permutations
        generate_permutations(arr, start + 1, end, n, best_perm, best_synergy);
        
        // Backtrack
        swap(&arr[start], &arr[i]);
    }
}

// Compare function for sorting
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void solve(int n, int values[]) {
    // Handle special cases
    if (n == 1) {
        printf("0\n%d\n", values[0]);
        return;
    }
    
    // For n=2, return sorted order
    if (n == 2) {
        long long synergy = (long long)values[0] * values[1];
        if (values[0] <= values[1]) {
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
        } else {
            printf("%lld\n%d %d\n", synergy, values[1], values[0]);
        }
        return;
    }
    
    // Make a copy of values for permutations
    int *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr[i] = values[i];
    }
    
    // Sort the array to start with lexicographically smallest
    qsort(arr, n, sizeof(int), compare);
    
    // Best permutation so far
    int *best_perm = (int*)malloc(n * sizeof(int));
    long long best_synergy = calculate_synergy(arr, n);
    
    // Initialize best_perm with sorted array
    for (int i = 0; i < n; i++) {
        best_perm[i] = arr[i];
    }
    
    // Generate all permutations and find the best
    generate_permutations(arr, 0, n - 1, n, best_perm, &best_synergy);
    
    // Output result
    printf("%lld\n", best_synergy);
    for (int i = 0; i < n; i++) {
        printf("%d", best_perm[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");
    
    // Free memory
    free(arr);
    free(best_perm);
}

int main() {
    int t;
    scanf("%d", &t);
    
    while (t--) {
        int n;
        scanf("%d", &n);
        
        int *values = (int*)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            scanf("%d", &values[i]);
        }
        
        solve(n, values);
        
        free(values);
    }
    
    return 0;
}