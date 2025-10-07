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

int main() {
    int t;
    scanf("%d", &t);
    
    while(t--) {
        int n;
        scanf("%d", &n);
        
        static int arr[100005];  // Use static to avoid stack overflow
        for(int i = 0; i < n; i++) {
            scanf("%d", &arr[i]);
        }
        
        // For small arrays, use brute force permutations
        if(n <= 11) {  // Extended to handle more cases with brute force
            static int temp[12];
            memcpy(temp, arr, n * sizeof(int));
            qsort(temp, n, sizeof(int), compare);
            
            long long max_synergy = -1;
            static int best_seq[12];
            
            // Initialize best_seq
            memcpy(best_seq, temp, n * sizeof(int));
            max_synergy = calculate_synergy(temp, n);
            
            int iterations = 0;
            do {
                iterations++;
                // Timeout protection - if too many iterations, break
                if(iterations > 10000000) break;
                
                long long synergy = calculate_synergy(temp, n);
                if(synergy > max_synergy) {
                    max_synergy = synergy;
                    memcpy(best_seq, temp, n * sizeof(int));
                } else if(synergy == max_synergy) {
                    // Check lexicographically smaller
                    int is_smaller = 0;
                    for(int i = 0; i < n; i++) {
                        if(temp[i] < best_seq[i]) {
                            is_smaller = 1;
                            break;
                        } else if(temp[i] > best_seq[i]) {
                            break;
                        }
                    }
                    if(is_smaller) {
                        memcpy(best_seq, temp, n * sizeof(int));
                    }
                }
            } while(next_permutation(temp, n));
            
            printf("%lld\n", max_synergy);
            for(int i = 0; i < n; i++) {
                printf("%d", best_seq[i]);
                if(i < n-1) printf(" ");
            }
            printf("\n");
        } else {
            // For larger arrays, we need to use a more sophisticated approach
            // The key insight is that to maximize synergy, we want large numbers adjacent to large numbers
            // This can be achieved by creating a specific arrangement pattern
            
            qsort(arr, n, sizeof(int), compare);
            
            long long best_synergy = -1;
            static int best_arrangement[100005];
            static int candidate[100005];
            
            // Strategy 1: Create a "double mountain" - place largest numbers in the center
            // and build outward alternately, creating two peaks
            int mid1 = n/3;
            int mid2 = 2*n/3;
            
            // Clear candidate array
            for(int i = 0; i < n; i++) candidate[i] = 0;
            
            // Place largest numbers at strategic positions
            candidate[mid1] = arr[n-1];
            candidate[mid2] = arr[n-2];
            
            int pos1 = mid1, pos2 = mid2;
            int idx = n-3;
            int direction1 = -1, direction2 = 1;
            
            // Fill remaining positions alternately around the two peaks
            while(idx >= 0) {
                // Try to place around first peak
                if(pos1 + direction1 >= 0 && pos1 + direction1 < n && candidate[pos1 + direction1] == 0) {
                    pos1 += direction1;
                    candidate[pos1] = arr[idx--];
                    direction1 *= -1;
                } 
                // Try to place around second peak
                else if(pos2 + direction2 >= 0 && pos2 + direction2 < n && candidate[pos2 + direction2] == 0) {
                    pos2 += direction2;
                    candidate[pos2] = arr[idx--];
                    direction2 *= -1;
                }
                // Fill any remaining gaps from left to right
                else {
                    for(int i = 0; i < n && idx >= 0; i++) {
                        if(candidate[i] == 0) {
                            candidate[i] = arr[idx--];
                        }
                    }
                }
            }
            
            long long syn = calculate_synergy(candidate, n);
            if(syn > best_synergy) {
                best_synergy = syn;
                memcpy(best_arrangement, candidate, n * sizeof(int));
            }
            
            // Strategy 2: Simple mountain from center
            static int mountain[100005];
            int center = n/2;
            for(int i = 0; i < n; i++) mountain[i] = 0;
            
            mountain[center] = arr[n-1];
            int left = center - 1, right = center + 1;
            
            for(int i = n-2; i >= 0; i--) {
                if(left >= 0 && right < n) {
                    if(i % 2 == 0) {
                        mountain[left--] = arr[i];
                    } else {
                        mountain[right++] = arr[i];
                    }
                } else if(left >= 0) {
                    mountain[left--] = arr[i];
                } else if(right < n) {
                    mountain[right++] = arr[i];
                }
            }
            
            syn = calculate_synergy(mountain, n);
            if(syn > best_synergy || (syn == best_synergy && memcmp(mountain, best_arrangement, n * sizeof(int)) < 0)) {
                best_synergy = syn;
                memcpy(best_arrangement, mountain, n * sizeof(int));
            }
            
            // Strategy 3: Descending order (sometimes optimal)
            static int desc[100005];
            for(int i = 0; i < n; i++) desc[i] = arr[n-1-i];
            syn = calculate_synergy(desc, n);
            if(syn > best_synergy || (syn == best_synergy && memcmp(desc, best_arrangement, n * sizeof(int)) < 0)) {
                best_synergy = syn;
                memcpy(best_arrangement, desc, n * sizeof(int));
            }
            
            // Strategy 4: Ascending order
            syn = calculate_synergy(arr, n);
            if(syn > best_synergy || (syn == best_synergy && memcmp(arr, best_arrangement, n * sizeof(int)) < 0)) {
                best_synergy = syn;
                memcpy(best_arrangement, arr, n * sizeof(int));
            }
            
            // Strategy 5: Greedy construction - start with largest element and build optimally
            static int greedy[100005];
            static int used[100005];
            for(int i = 0; i < n; i++) used[i] = 0;
            
            // Start with the largest element
            greedy[0] = arr[n-1];
            used[n-1] = 1;
            int greedy_len = 1;
            
            // Greedily add elements to maximize synergy
            for(int step = 1; step < n; step++) {
                long long best_gain = -1;
                int best_pos = -1, best_elem = -1;
                
                // Try adding each unused element at each possible position
                for(int elem = 0; elem < n; elem++) {
                    if(used[elem]) continue;
                    
                    for(int pos = 0; pos <= greedy_len; pos++) {
                        // Calculate gain from inserting arr[elem] at position pos
                        long long gain = 0;
                        
                        // Calculate the synergy change
                        if(pos > 0) {
                            gain += (long long)greedy[pos-1] * arr[elem];
                            if(pos < greedy_len) {
                                gain -= (long long)greedy[pos-1] * greedy[pos];
                            }
                        }
                        if(pos < greedy_len) {
                            gain += (long long)arr[elem] * greedy[pos];
                        }
                        
                        if(gain > best_gain || (gain == best_gain && arr[elem] < arr[best_elem])) {
                            best_gain = gain;
                            best_pos = pos;
                            best_elem = elem;
                        }
                    }
                }
                
                // Insert the best element at the best position
                if(best_elem != -1) {
                    for(int i = greedy_len; i > best_pos; i--) {
                        greedy[i] = greedy[i-1];
                    }
                    greedy[best_pos] = arr[best_elem];
                    used[best_elem] = 1;
                    greedy_len++;
                }
            }
            
            syn = calculate_synergy(greedy, n);
            if(syn > best_synergy || (syn == best_synergy && memcmp(greedy, best_arrangement, n * sizeof(int)) < 0)) {
                best_synergy = syn;
                memcpy(best_arrangement, greedy, n * sizeof(int));
            }
            
            printf("%lld\n", best_synergy);
            for(int i = 0; i < n; i++) {
                printf("%d", best_arrangement[i]);
                if(i < n-1) printf(" ");
            }
            printf("\n");
        }
    }
    
    return 0;
}