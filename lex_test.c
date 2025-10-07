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
    return false; // equal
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
    // Test with {5, 2, 0}
    int test[] = {0, 2, 5}; // Start with sorted
    int n = 3;
    
    long long max_synergy = calculate_synergy(test, n);
    int best[3];
    memcpy(best, test, n * sizeof(int));
    
    do {
        long long synergy = calculate_synergy(test, n);
        
        if (synergy > max_synergy || 
            (synergy == max_synergy && is_lexicographically_smaller(test, best, n))) {
            max_synergy = synergy;
            memcpy(best, test, n * sizeof(int));
        }
        
    } while (next_permutation(test, n));
    
    printf("Test case {5, 2, 0}:\n");
    printf("Best arrangement: ");
    for (int i = 0; i < n; i++) printf("%d ", best[i]);
    printf("\nMax synergy: %lld\n", max_synergy);
    
    return 0;
}