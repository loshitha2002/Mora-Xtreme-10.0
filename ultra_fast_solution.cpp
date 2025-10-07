#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

bool canMakePalindrome(vector<int>& arr, int n, int k) {
    // For each possible window of size >= k, check if we can make it palindromic
    for (int len = k; len <= n; len++) {
        for (int start = 0; start <= n - len; start++) {
            int end = start + len - 1;
            
            // Extract the subarray
            vector<int> sub(arr.begin() + start, arr.begin() + start + len);
            
            // Sort to find k-th smallest
            vector<int> sorted_sub = sub;
            sort(sorted_sub.begin(), sorted_sub.end());
            int kth_smallest = sorted_sub[k-1]; // k-1 because 0-indexed
            
            // Remove the k-th smallest element
            vector<int> remaining;
            bool removed = false;
            for (int x : sub) {
                if (x == kth_smallest && !removed) {
                    removed = true;
                    continue;
                }
                remaining.push_back(x);
            }
            
            // Check if remaining array is palindromic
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
        
        if (canMakePalindrome(arr, n, k)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    
    return 0;
}