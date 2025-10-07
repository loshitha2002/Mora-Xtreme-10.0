#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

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

// Compare function for sorting
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Generate permutations with time limit
void generate_permutations_timed(int arr[], int start, int n, int best[], long long* max_synergy, int* iterations, clock_t start_time) {
    // Stop if we've been running too long or done too many iterations
    if (*iterations > 500000 || (clock() - start_time) > CLOCKS_PER_SEC / 4) {
        return;
    }
    
    if (start == n) {
        (*iterations)++;
        long long synergy = calculate_synergy(arr, n);
        if (synergy > *max_synergy || 
            (synergy == *max_synergy && is_lexicographically_smaller(arr, best, n))) {
            *max_synergy = synergy;
            memcpy(best, arr, n * sizeof(int));
        }
        return;
    }
    
    bool used[1001] = {false};
    
    for (int i = start; i < n; i++) {
        if (used[arr[i]]) continue;
        used[arr[i]] = true;
        
        swap(&arr[start], &arr[i]);
        generate_permutations_timed(arr, start + 1, n, best, max_synergy, iterations, start_time);
        swap(&arr[start], &arr[i]);
        
        // Early exit if time limit reached
        if (*iterations > 500000 || (clock() - start_time) > CLOCKS_PER_SEC / 4) {
            return;
        }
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
        
        clock_t start_time = clock();
        
        if (n <= 7) {
            // For small arrays, use limited brute force
            int* temp_arr = (int*)malloc(n * sizeof(int));
            memcpy(temp_arr, values, n * sizeof(int));
            int iterations = 0;
            
            generate_permutations_timed(temp_arr, 0, n, best_arrangement, &max_synergy, &iterations, start_time);
            free(temp_arr);
        } else {
            // For larger arrays, use smart heuristics only
            
            // Sort the values
            int* sorted = (int*)malloc(n * sizeof(int));
            memcpy(sorted, values, n * sizeof(int));
            qsort(sorted, n, sizeof(int), compare);
            
            // Try multiple promising patterns
            
            // Pattern 1: Descending order
            int* desc = (int*)malloc(n * sizeof(int));
            for (int i = 0; i < n; i++) {
                desc[i] = sorted[n - 1 - i];
            }
            long long desc_synergy = calculate_synergy(desc, n);
            if (desc_synergy > max_synergy || 
                (desc_synergy == max_synergy && is_lexicographically_smaller(desc, best_arrangement, n))) {
                max_synergy = desc_synergy;
                memcpy(best_arrangement, desc, n * sizeof(int));
            }
            
            // Pattern 2: Alternating small-large
            int* alt1 = (int*)malloc(n * sizeof(int));
            int left = 0, right = n - 1;
            for (int i = 0; i < n; i++) {
                if (i % 2 == 0) {
                    alt1[i] = sorted[left++];
                } else {
                    alt1[i] = sorted[right--];
                }
            }
            long long alt1_synergy = calculate_synergy(alt1, n);
            if (alt1_synergy > max_synergy || 
                (alt1_synergy == max_synergy && is_lexicographically_smaller(alt1, best_arrangement, n))) {
                max_synergy = alt1_synergy;
                memcpy(best_arrangement, alt1, n * sizeof(int));
            }
            
            // Pattern 3: Reverse alternating
            int* alt2 = (int*)malloc(n * sizeof(int));
            left = 0; right = n - 1;
            for (int i = 0; i < n; i++) {
                if (i % 2 == 1) {
                    alt2[i] = sorted[left++];
                } else {
                    alt2[i] = sorted[right--];
                }
            }
            long long alt2_synergy = calculate_synergy(alt2, n);
            if (alt2_synergy > max_synergy || 
                (alt2_synergy == max_synergy && is_lexicographically_smaller(alt2, best_arrangement, n))) {
                max_synergy = alt2_synergy;
                memcpy(best_arrangement, alt2, n * sizeof(int));
            }
            
            // Pattern 4: Place largest values in middle
            int* mid = (int*)malloc(n * sizeof(int));
            memcpy(mid, sorted, n * sizeof(int));
            
            // Simple greedy improvement
            for (int pass = 0; pass < 2; pass++) {
                for (int i = 1; i < n - 1; i++) {
                    // Try swapping with neighbors to improve synergy
                    long long original = calculate_synergy(mid, n);
                    
                    // Try swap with left neighbor
                    swap(&mid[i], &mid[i-1]);
                    long long new_synergy = calculate_synergy(mid, n);
                    if (new_synergy <= original) {
                        swap(&mid[i], &mid[i-1]); // swap back
                    }
                    
                    // Try swap with right neighbor
                    if (i < n - 1) {
                        swap(&mid[i], &mid[i+1]);
                        new_synergy = calculate_synergy(mid, n);
                        if (new_synergy <= original) {
                            swap(&mid[i], &mid[i+1]); // swap back
                        }
                    }
                }
            }
            
            long long mid_synergy = calculate_synergy(mid, n);
            if (mid_synergy > max_synergy || 
                (mid_synergy == max_synergy && is_lexicographically_smaller(mid, best_arrangement, n))) {
                max_synergy = mid_synergy;
                memcpy(best_arrangement, mid, n * sizeof(int));
            }
            
            // Pattern 5: Try some random improvements
            int* random_arr = (int*)malloc(n * sizeof(int));
            memcpy(random_arr, sorted, n * sizeof(int));
            
            // Try a few random swaps
            for (int trial = 0; trial < 20; trial++) {
                int pos1 = trial % n;
                int pos2 = (trial * 3) % n;
                if (pos1 != pos2) {
                    swap(&random_arr[pos1], &random_arr[pos2]);
                    long long random_synergy = calculate_synergy(random_arr, n);
                    if (random_synergy > max_synergy || 
                        (random_synergy == max_synergy && is_lexicographically_smaller(random_arr, best_arrangement, n))) {
                        max_synergy = random_synergy;
                        memcpy(best_arrangement, random_arr, n * sizeof(int));
                    }
                    swap(&random_arr[pos1], &random_arr[pos2]); // restore for next trial
                }
            }
            
            free(sorted);
            free(desc);
            free(alt1);
            free(alt2);
            free(mid);
            free(random_arr);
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