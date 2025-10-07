#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

bool canMakePalindrome(vector<int>& arr, int n, int k) {
    // For each possible segment length >= k
    for (int len = k; len <= n; len++) {
        for (int start = 0; start <= n - len; start++) {
            int end = start + len - 1;
            
            // Extract the subarray [start, end]
            vector<int> sub(arr.begin() + start, arr.begin() + start + len);
            
            // Find k-th smallest element efficiently
            vector<int> sorted_sub = sub;
            sort(sorted_sub.begin(), sorted_sub.end());
            int kth_smallest = sorted_sub[k-1];
            
            // Remove one occurrence of k-th smallest element
            vector<int> remaining;
            bool removed = false;
            for (int x : sub) {
                if (x == kth_smallest && !removed) {
                    removed = true;
                    continue;
                }
                remaining.push_back(x);
            }
            
            // Check if remaining array forms a palindrome
            bool is_palindrome = true;
            int m = remaining.size();
            for (int i = 0; i < m/2; i++) {
                if (remaining[i] != remaining[m-1-i]) {
                    is_palindrome = false;
                    break;
                }
            }
            
            if (is_palindrome) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    
    while (t--) {
        int n, k;
        cin >> n >> k;
        
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        
        // Edge case: if k > n, impossible
        if (k > n) {
            cout << "NO\n";
            continue;
        }
        
        // Edge case: if k == n, check if removing any element leaves palindrome
        if (k == n) {
            vector<int> sorted_arr = arr;
            sort(sorted_arr.begin(), sorted_arr.end());
            int kth_smallest = sorted_arr[k-1];
            
            vector<int> remaining;
            bool removed = false;
            for (int x : arr) {
                if (x == kth_smallest && !removed) {
                    removed = true;
                    continue;
                }
                remaining.push_back(x);
            }
            
            bool is_palindrome = true;
            int m = remaining.size();
            for (int i = 0; i < m/2; i++) {
                if (remaining[i] != remaining[m-1-i]) {
                    is_palindrome = false;
                    break;
                }
            }
            
            cout << (is_palindrome ? "YES" : "NO") << "\n";
            continue;
        }
        
        if (canMakePalindrome(arr, n, k)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    
    return 0;
}