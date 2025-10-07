#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Function to calculate synergy of an arrangement
long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
}

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Check if first array is lexicographically smaller than second
bool is_lexicographically_smaller(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return false;
}

// Generate all permutations recursively
void generate_permutations(int arr[], int start, int n, int best[], long long* max_synergy) {
    if (start == n) {
        long long synergy = calculate_synergy(arr, n);
        if (synergy > *max_synergy || 
            (synergy == *max_synergy && is_lexicographically_smaller(arr, best, n))) {
            *max_synergy = synergy;
            memcpy(best, arr, n * sizeof(int));
        }
        return;
    }
    
    // To avoid duplicate permutations when there are repeated elements,
    // we need to ensure we don't swap identical elements
    bool used[1001] = {false}; // Assuming values are <= 1000
    
    for (int i = start; i < n; i++) {
        if (used[arr[i]]) continue; // Skip if we've already used this value at this position
        used[arr[i]] = true;
        
        swap(&arr[start], &arr[i]);
        generate_permutations(arr, start + 1, n, best, max_synergy);
        swap(&arr[start], &arr[i]); // backtrack
    }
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
        
        // Handle special cases
        if (n == 1) {
            printf("0\n%d\n", values[0]);
            free(values);
            continue;
        }
        
        if (n == 2) {
            long long synergy = (long long)values[0] * values[1];
            if (values[0] <= values[1]) {
                printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            } else {
                printf("%lld\n%d %d\n", synergy, values[1], values[0]);
            }
            free(values);
            continue;
        }
        
        // Initialize best arrangement
        int* best_arrangement = (int*)malloc(n * sizeof(int));
        memcpy(best_arrangement, values, n * sizeof(int));
        long long max_synergy = calculate_synergy(values, n);
        
        // Use brute force with pruning for duplicate permutations
        int* temp_arr = (int*)malloc(n * sizeof(int));
        memcpy(temp_arr, values, n * sizeof(int));
        
        generate_permutations(temp_arr, 0, n, best_arrangement, &max_synergy);
        
        free(temp_arr);
        
        // Output the result
        printf("%lld\n", max_synergy);
        for (int i = 0; i < n; i++) {
            printf("%d", best_arrangement[i]);
            if (i < n - 1) {
                printf(" ");
            }
        }
        printf("\n");
        
        free(values);
        free(best_arrangement);
    }
    
    return 0;
}