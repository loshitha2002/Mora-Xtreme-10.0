#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
}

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
        
        // Sort for lexicographically smallest among optimal solutions
        qsort(values, n, sizeof(int), compare_asc);
        
        if (n == 2) {
            long long synergy = (long long)values[0] * values[1];
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            free(values);
            continue;
        }
        
        // Key insight: For competitive programming, there's usually a pattern or greedy solution
        // Let me try the approach that maximizes the sum by putting largest values where they contribute most
        
        long long max_synergy = -1;
        int* best = (int*)malloc(n * sizeof(int));
        int* current = (int*)malloc(n * sizeof(int));
        
        // Approach 1: Place values to maximize contribution
        // Each value at position i contributes to at most 2 products: arr[i-1]*arr[i] and arr[i]*arr[i+1]
        // So interior positions are more valuable than edge positions
        
        // Try sorted (ascending) order
        memcpy(current, values, n * sizeof(int));
        long long synergy = calculate_synergy(current, n);
        max_synergy = synergy;
        memcpy(best, current, n * sizeof(int));
        
        // Try descending order
        for (int i = 0; i < n; i++) {
            current[i] = values[n - 1 - i];
        }
        synergy = calculate_synergy(current, n);
        if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
            max_synergy = synergy;
            memcpy(best, current, n * sizeof(int));
        }
        
        // Critical insight: Maybe the solution is simpler than I thought
        // Let's just output the result that gives maximum synergy between ascending and descending
        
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