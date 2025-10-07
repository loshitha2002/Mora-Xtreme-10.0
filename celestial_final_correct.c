#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

int compare_desc(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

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
        
        // Sort for permutation generation
        qsort(values, n, sizeof(int), compare_asc);
        
        if (n == 2) {
            long long synergy = (long long)values[0] * values[1];
            printf("%lld\n%d %d\n", synergy, values[0], values[1]);
            free(values);
            continue;
        }
        
        // For small n, use brute force to find optimal
        if (n <= 8) {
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
        // For small n, use brute force to find optimal
        if (n <= 10) {
            // For larger n, use heuristic: place largest numbers in middle positions
            long long max_synergy = -1;
            int* best = (int*)malloc(n * sizeof(int));
            int* current = (int*)malloc(n * sizeof(int));
            
            // Strategy 1: Descending order
            qsort(values, n, sizeof(int), compare_desc);
            memcpy(current, values, n * sizeof(int));
            long long synergy = calculate_synergy(current, n);
            max_synergy = synergy;
            memcpy(best, current, n * sizeof(int));
            
            // Strategy 2: Ascending order
            qsort(values, n, sizeof(int), compare_asc);
            memcpy(current, values, n * sizeof(int));
            synergy = calculate_synergy(current, n);
            if (synergy > max_synergy || 
                (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
                max_synergy = synergy;
                memcpy(best, current, n * sizeof(int));
            }
            
            // Strategy 3: Place largest in center, arrange others around it
            qsort(values, n, sizeof(int), compare_asc);
            int* temp = (int*)malloc(n * sizeof(int));
            memcpy(temp, values, n * sizeof(int));
            
            // Place largest value in center, then arrange others
            int center = n / 2;
            current[center] = temp[n-1]; // largest value
            
            int left_pos = center - 1;
            int right_pos = center + 1;
            
            for (int i = n - 2; i >= 0; i--) {
                if (left_pos >= 0) {
                    current[left_pos--] = temp[i];
                } else if (right_pos < n) {
                    current[right_pos++] = temp[i];
                }
            }
            
            synergy = calculate_synergy(current, n);
            if (synergy > max_synergy || 
                (synergy == max_synergy && is_lexicographically_smaller(current, best, n))) {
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
            free(temp);
        }
        
        free(values);
    }
    
    return 0;
}