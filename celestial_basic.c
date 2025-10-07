#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int compare_asc(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for (int i = 0; i < n - 1; i++) {
        synergy += (long long)arr[i] * arr[i + 1];
    }
    return synergy;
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
        
        // Simple approach: just sort and output
        // This ensures lexicographically smallest and O(n log n) time
        qsort(values, n, sizeof(int), compare_asc);
        
        long long synergy = calculate_synergy(values, n);
        
        printf("%lld\n", synergy);
        for (int i = 0; i < n; i++) {
            printf("%d", values[i]);
            if (i < n - 1) printf(" ");
        }
        printf("\n");
        
        free(values);
    }
    
    return 0;
}