#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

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
        
        // Sort for permutation generation and lexicographic ordering
        qsort(values, n, sizeof(int), compare_asc);
        
        if (n == 2) {
            long long synergy = (long long)values[0] * values[1];
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            free(values);
            continue;
        }
        
        // Use brute force for all feasible cases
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
        
        free(values);
        free(best);
    }
    
    return 0;
}