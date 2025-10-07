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

// Generate next permutation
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
    // Test with small case first: {5, 2, 0}
    int test[] = {0, 2, 5}; // Start with sorted
    int n = 3;
    
    long long max_synergy = calculate_synergy(test, n);
    int best[3];
    memcpy(best, test, sizeof(test));
    
    printf("Starting with: ");
    for (int i = 0; i < n; i++) printf("%d ", test[i]);
    printf("synergy = %lld\n", max_synergy);
    
    do {
        long long synergy = calculate_synergy(test, n);
        if (synergy > max_synergy) {
            max_synergy = synergy;
            memcpy(best, test, sizeof(test));
        }
        
        printf("Arrangement: ");
        for (int i = 0; i < n; i++) printf("%d ", test[i]);
        printf("synergy = %lld\n", synergy);
        
    } while (next_permutation(test, n));
    
    printf("\nBest arrangement: ");
    for (int i = 0; i < n; i++) printf("%d ", best[i]);
    printf("max synergy = %lld\n", max_synergy);
    
    return 0;
}