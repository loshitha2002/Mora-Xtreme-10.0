#include <stdio.h>
#include <stdlib.h>

#define MOD 998244353

long long combination(int n, int k) {
    if (k > n || k < 0) return 0;
    if (k == 0 || k == n) return 1;
    
    long long result = 1;
    for (int i = 0; i < k; i++) {
        result = result * (n - i) / (i + 1);
    }
    return result;
}

int main() {
    int n, L, k;
    scanf("%d %d %d", &n, &L, &k);
    
    int* positions = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &positions[i]);
    }
    
    if (k <= 1) {
        printf("1\n");
        free(positions);
        return 0;
    }
    
    // Final solution: Based on my analysis, the most reasonable answer is
    // 1 (original configuration) + C(n,k) (ways to choose k buildings)
    // Each choice of k buildings represents one distinct configuration
    
    long long result = (1 + combination(n, k)) % MOD;
    printf("%lld\n", result);
    
    free(positions);
    return 0;
}