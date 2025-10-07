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

int compare_desc(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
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
        
        // For n >= 3, we need a good strategy
        long long max_synergy = -1;
        int* best = (int*)malloc(n * sizeof(int));
        int* temp = (int*)malloc(n * sizeof(int));
        
        // Strategy 1: Sort and try descending
        memcpy(temp, values, n * sizeof(int));
        qsort(temp, n, sizeof(int), compare_desc);
        long long synergy = calculate_synergy(temp, n);
        if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(temp, best, n))) {
            max_synergy = synergy;
            memcpy(best, temp, n * sizeof(int));
        }
        
        // Strategy 2: Try ascending
        memcpy(temp, values, n * sizeof(int));
        qsort(temp, n, sizeof(int), compare_asc);
        synergy = calculate_synergy(temp, n);
        if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(temp, best, n))) {
            max_synergy = synergy;
            memcpy(best, temp, n * sizeof(int));
        }
        
        // Strategy 3: Greedy approach - place largest values where they contribute most
        // This is inspired by the observation that largest products come from adjacent large numbers
        memcpy(temp, values, n * sizeof(int));
        qsort(temp, n, sizeof(int), compare_desc);
        
        // Try placing two largest values together and arrange others optimally
        if (n >= 3) {
            int* greedy = (int*)malloc(n * sizeof(int));
            greedy[0] = temp[0];  // largest
            greedy[1] = temp[1];  // second largest
            
            // Fill remaining positions with remaining values in descending order
            for (int i = 2; i < n; i++) {
                greedy[i] = temp[i];
            }
            
            synergy = calculate_synergy(greedy, n);
            if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(greedy, best, n))) {
                max_synergy = synergy;
                memcpy(best, greedy, n * sizeof(int));
            }
            
            // Try another arrangement: largest, smallest, second largest, second smallest, etc.
            qsort(temp, n, sizeof(int), compare_asc);
            int left = 0, right = n - 1;
            for (int i = 0; i < n; i++) {
                if (i % 2 == 0) {
                    greedy[i] = temp[right--];
                } else {
                    greedy[i] = temp[left++];
                }
            }
            
            synergy = calculate_synergy(greedy, n);
            if (synergy > max_synergy || (synergy == max_synergy && is_lexicographically_smaller(greedy, best, n))) {
                max_synergy = synergy;
                memcpy(best, greedy, n * sizeof(int));
            }
            
            free(greedy);
        }
        
        printf("%lld\n", max_synergy);
        for (int i = 0; i < n; i++) {
            printf("%d", best[i]);
            if (i < n - 1) printf(" ");
        }
        printf("\n");
        
        free(values);
        free(best);
        free(temp);
    }
    
    return 0;
}