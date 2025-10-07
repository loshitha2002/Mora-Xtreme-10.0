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

// Function to reverse array from start to end
void reverse(int arr[], int start, int end) {
    while (start < end) {
        swap(&arr[start], &arr[end]);
        start++;
        end--;
    }
}

// Generate next lexicographical permutation
bool next_permutation(int arr[], int n) {
    int i = n - 2;
    while (i >= 0 && arr[i] >= arr[i + 1]) {
        i--;
    }
    
    if (i < 0) {
        return false;
    }
    
    int j = n - 1;
    while (arr[j] <= arr[i]) {
        j--;
    }
    
    swap(&arr[i], &arr[j]);
    reverse(arr, i + 1, n - 1);
    
    return true;
}

// Compare function for sorting
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Check if two arrays are lexicographically equal
bool arrays_equal(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

// Check if first array is lexicographically smaller than second
bool is_lexicographically_smaller(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return false; // They are equal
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
        
        // Sort the values to start with lexicographically smallest permutation
        qsort(values, n, sizeof(int), compare);
        
        // Initialize with the first permutation
        int* best_arrangement = (int*)malloc(n * sizeof(int));
        memcpy(best_arrangement, values, n * sizeof(int));
        long long max_synergy = calculate_synergy(values, n);
        
        // For small n, try all permutations
        if (n <= 7) {
            int* current_perm = (int*)malloc(n * sizeof(int));
            memcpy(current_perm, values, n * sizeof(int));
            
            do {
                long long current_synergy = calculate_synergy(current_perm, n);
                
                if (current_synergy > max_synergy || 
                    (current_synergy == max_synergy && 
                     is_lexicographically_smaller(current_perm, best_arrangement, n))) {
                    max_synergy = current_synergy;
                    memcpy(best_arrangement, current_perm, n * sizeof(int));
                }
            } while (next_permutation(current_perm, n));
            
            free(current_perm);
        } else {
            // For larger n, try many different heuristic approaches
            
            // Approach 1: Try descending order
            int* desc_arr = (int*)malloc(n * sizeof(int));
            for (int i = 0; i < n; i++) {
                desc_arr[i] = values[n - 1 - i];
            }
            
            long long desc_synergy = calculate_synergy(desc_arr, n);
            if (desc_synergy > max_synergy || 
                (desc_synergy == max_synergy && 
                 is_lexicographically_smaller(desc_arr, best_arrangement, n))) {
                max_synergy = desc_synergy;
                memcpy(best_arrangement, desc_arr, n * sizeof(int));
            }
            
            // Approach 2: Try alternating pattern (smallest, largest, second smallest, second largest, ...)
            int* alt_arr = (int*)malloc(n * sizeof(int));
            int left = 0, right = n - 1;
            for (int i = 0; i < n; i++) {
                if (i % 2 == 0) {
                    alt_arr[i] = values[left++];
                } else {
                    alt_arr[i] = values[right--];
                }
            }
            
            long long alt_synergy = calculate_synergy(alt_arr, n);
            if (alt_synergy > max_synergy || 
                (alt_synergy == max_synergy && 
                 is_lexicographically_smaller(alt_arr, best_arrangement, n))) {
                max_synergy = alt_synergy;
                memcpy(best_arrangement, alt_arr, n * sizeof(int));
            }
            
            // Approach 3: Try reverse alternating pattern
            int* rev_alt_arr = (int*)malloc(n * sizeof(int));
            left = 0; right = n - 1;
            for (int i = 0; i < n; i++) {
                if (i % 2 == 1) {
                    rev_alt_arr[i] = values[left++];
                } else {
                    rev_alt_arr[i] = values[right--];
                }
            }
            
            long long rev_alt_synergy = calculate_synergy(rev_alt_arr, n);
            if (rev_alt_synergy > max_synergy || 
                (rev_alt_synergy == max_synergy && 
                 is_lexicographically_smaller(rev_alt_arr, best_arrangement, n))) {
                max_synergy = rev_alt_synergy;
                memcpy(best_arrangement, rev_alt_arr, n * sizeof(int));
            }
            
            // Approach 4: Try placing largest values in middle
            int* mid_arr = (int*)malloc(n * sizeof(int));
            memcpy(mid_arr, values, n * sizeof(int));
            
            // Move largest elements towards middle
            for (int pass = 0; pass < 3; pass++) {
                for (int i = 1; i < n - 1; i++) {
                    if (mid_arr[i] > mid_arr[i-1] && mid_arr[i] > mid_arr[i+1]) {
                        // This element is larger than neighbors, try swapping with neighbors
                        if (i > 1) {
                            swap(&mid_arr[i], &mid_arr[i-1]);
                            long long test_synergy = calculate_synergy(mid_arr, n);
                            if (test_synergy <= calculate_synergy(values, n)) {
                                swap(&mid_arr[i], &mid_arr[i-1]); // swap back
                            }
                        }
                        if (i < n - 2) {
                            swap(&mid_arr[i], &mid_arr[i+1]);
                            long long test_synergy = calculate_synergy(mid_arr, n);
                            if (test_synergy <= calculate_synergy(values, n)) {
                                swap(&mid_arr[i], &mid_arr[i+1]); // swap back
                            }
                        }
                    }
                }
            }
            
            long long mid_synergy = calculate_synergy(mid_arr, n);
            if (mid_synergy > max_synergy || 
                (mid_synergy == max_synergy && 
                 is_lexicographically_smaller(mid_arr, best_arrangement, n))) {
                max_synergy = mid_synergy;
                memcpy(best_arrangement, mid_arr, n * sizeof(int));
            }
            
            // Approach 5: Try random swaps to escape local optima
            int* random_arr = (int*)malloc(n * sizeof(int));
            memcpy(random_arr, values, n * sizeof(int));
            
            // Try different starting positions and do local improvements
            for (int start = 0; start < n - 1; start++) {
                memcpy(random_arr, values, n * sizeof(int));
                
                // Rotate starting from position 'start'
                for (int i = start; i < n - 1; i++) {
                    swap(&random_arr[i], &random_arr[i + 1]);
                }
                
                long long random_synergy = calculate_synergy(random_arr, n);
                if (random_synergy > max_synergy || 
                    (random_synergy == max_synergy && 
                     is_lexicographically_smaller(random_arr, best_arrangement, n))) {
                    max_synergy = random_synergy;
                    memcpy(best_arrangement, random_arr, n * sizeof(int));
                }
            }
            
            // Approach 6: Try grouping similar values
            int* group_arr = (int*)malloc(n * sizeof(int));
            memcpy(group_arr, values, n * sizeof(int));
            
            // Simple grouping: try to put similar values together
            for (int i = 0; i < n - 2; i += 2) {
                if (i + 1 < n) {
                    // Check if swapping improves synergy
                    long long before = calculate_synergy(group_arr, n);
                    swap(&group_arr[i], &group_arr[i + 1]);
                    long long after = calculate_synergy(group_arr, n);
                    if (after <= before) {
                        swap(&group_arr[i], &group_arr[i + 1]); // swap back
                    }
                }
            }
            
            long long group_synergy = calculate_synergy(group_arr, n);
            if (group_synergy > max_synergy || 
                (group_synergy == max_synergy && 
                 is_lexicographically_smaller(group_arr, best_arrangement, n))) {
                max_synergy = group_synergy;
                memcpy(best_arrangement, group_arr, n * sizeof(int));
            }
            
            free(desc_arr);
            free(alt_arr);
            free(rev_alt_arr);
            free(mid_arr);
            free(random_arr);
            free(group_arr);
        }
        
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