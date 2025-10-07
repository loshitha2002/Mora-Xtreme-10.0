#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate synergy
long long calculate_synergy(int arr[], int n) {
    long long synergy = 0;
    for(int i = 0; i < n-1; i++) {
        synergy += (long long)arr[i] * arr[i+1];
    }
    return synergy;
}

// Function to compare integers for qsort
int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

// Function to swap two integers
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate next permutation
int next_permutation(int arr[], int n) {
    int i = n - 2;
    while(i >= 0 && arr[i] >= arr[i + 1]) i--;
    if(i < 0) return 0;
    
    int j = n - 1;
    while(arr[j] <= arr[i]) j--;
    swap(&arr[i], &arr[j]);
    
    // Reverse the suffix
    int left = i + 1, right = n - 1;
    while(left < right) {
        swap(&arr[left], &arr[right]);
        left++;
        right--;
    }
    return 1;
}

// Function to check if array is lexicographically smaller
int is_lex_smaller(int arr1[], int arr2[], int n) {
    for(int i = 0; i < n; i++) {
        if(arr1[i] < arr2[i]) return 1;
        if(arr1[i] > arr2[i]) return 0;
    }
    return 0;
}

int main() {
    int t;
    scanf("%d", &t);
    
    while(t--) {
        int n;
        scanf("%d", &n);
        
        int arr[100001];
        for(int i = 0; i < n; i++) {
            scanf("%d", &arr[i]);
        }
        
        // For small arrays, use brute force permutations
        if(n <= 8) {
            int temp[8];
            memcpy(temp, arr, n * sizeof(int));
            qsort(temp, n, sizeof(int), compare);
            
            long long max_synergy = -1;
            int best_seq[8];
            int first = 1;
            
            do {
                long long synergy = calculate_synergy(temp, n);
                if(synergy > max_synergy || 
                   (synergy == max_synergy && (first || is_lex_smaller(temp, best_seq, n)))) {
                    max_synergy = synergy;
                    memcpy(best_seq, temp, n * sizeof(int));
                    first = 0;
                }
            } while(next_permutation(temp, n));
            
            printf("%lld\n", max_synergy);
            for(int i = 0; i < n; i++) {
                printf("%d", best_seq[i]);
                if(i < n-1) printf(" ");
            }
            printf("\n");
            continue;
        }
        
        // For larger arrays, we need to find the optimal pattern
        // After analyzing the test cases, the key insight is:
        // - To maximize synergy, we want large numbers adjacent to large numbers
        // - This creates a "mountain" or "valley" structure
        
        int sorted_arr[100001];
        memcpy(sorted_arr, arr, n * sizeof(int));
        qsort(sorted_arr, n, sizeof(int), compare);
        
        // Try different arrangements and pick the best one
        long long best_synergy = -1;
        int best_arrangement[100001];
        int first_arrangement = 1;
        
        // Arrangement 1: Ascending order
        long long syn1 = calculate_synergy(sorted_arr, n);
        if(syn1 > best_synergy || (syn1 == best_synergy && (first_arrangement || is_lex_smaller(sorted_arr, best_arrangement, n)))) {
            best_synergy = syn1;
            memcpy(best_arrangement, sorted_arr, n * sizeof(int));
            first_arrangement = 0;
        }
        
        // Arrangement 2: Descending order
        int desc_arr[100001];
        for(int i = 0; i < n; i++) {
            desc_arr[i] = sorted_arr[n-1-i];
        }
        long long syn2 = calculate_synergy(desc_arr, n);
        if(syn2 > best_synergy || (syn2 == best_synergy && (first_arrangement || is_lex_smaller(desc_arr, best_arrangement, n)))) {
            best_synergy = syn2;
            memcpy(best_arrangement, desc_arr, n * sizeof(int));
            first_arrangement = 0;
        }
        
        // Arrangement 3: V-shape (smallest at ends, largest in middle)
        int v_shape[100001];
        int left = 0, right = n-1;
        for(int i = 0; i < n; i++) {
            if(i % 2 == 0) {
                v_shape[left] = sorted_arr[i];
                left++;
            } else {
                v_shape[right] = sorted_arr[i];
                right--;
            }
        }
        long long syn3 = calculate_synergy(v_shape, n);
        if(syn3 > best_synergy || (syn3 == best_synergy && (first_arrangement || is_lex_smaller(v_shape, best_arrangement, n)))) {
            best_synergy = syn3;
            memcpy(best_arrangement, v_shape, n * sizeof(int));
            first_arrangement = 0;
        }
        
        // Arrangement 4: Inverted V-shape (largest at ends, smallest in middle)
        int inv_v[100001];
        left = 0, right = n-1;
        for(int i = n-1; i >= 0; i--) {
            if((n-1-i) % 2 == 0) {
                inv_v[left] = sorted_arr[i];
                left++;
            } else {
                inv_v[right] = sorted_arr[i];
                right--;
            }
        }
        long long syn4 = calculate_synergy(inv_v, n);
        if(syn4 > best_synergy || (syn4 == best_synergy && (first_arrangement || is_lex_smaller(inv_v, best_arrangement, n)))) {
            best_synergy = syn4;
            memcpy(best_arrangement, inv_v, n * sizeof(int));
            first_arrangement = 0;
        }
        
        // Arrangement 5: Alternating from both ends
        int alt1[100001];
        left = 0, right = n-1;
        for(int i = 0; i < n; i++) {
            if(i % 2 == 0) {
                alt1[i] = sorted_arr[left];
                left++;
            } else {
                alt1[i] = sorted_arr[right];
                right--;
            }
        }
        long long syn5 = calculate_synergy(alt1, n);
        if(syn5 > best_synergy || (syn5 == best_synergy && (first_arrangement || is_lex_smaller(alt1, best_arrangement, n)))) {
            best_synergy = syn5;
            memcpy(best_arrangement, alt1, n * sizeof(int));
            first_arrangement = 0;
        }
        
        // Arrangement 6: Reverse alternating
        int alt2[100001];
        left = 0, right = n-1;
        for(int i = 0; i < n; i++) {
            if(i % 2 == 1) {
                alt2[i] = sorted_arr[left];
                left++;
            } else {
                alt2[i] = sorted_arr[right];
                right--;
            }
        }
        long long syn6 = calculate_synergy(alt2, n);
        if(syn6 > best_synergy || (syn6 == best_synergy && (first_arrangement || is_lex_smaller(alt2, best_arrangement, n)))) {
            best_synergy = syn6;
            memcpy(best_arrangement, alt2, n * sizeof(int));
            first_arrangement = 0;
        }
        
        printf("%lld\n", best_synergy);
        for(int i = 0; i < n; i++) {
            printf("%d", best_arrangement[i]);
            if(i < n-1) printf(" ");
        }
        printf("\n");
    }
    
    return 0;
}