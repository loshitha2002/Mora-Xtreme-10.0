#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, Q;
    cin >> N >> Q;
    
    // Check bounds
    if (N < 2 || N > 500000 || Q < 1 || Q > 100000) {
        return 1;
    }
    
    vector<vector<pair<int, ll>>> graph(N);
    
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        ll d;
        cin >> a >> b >> d;
        
        // Validate input bounds
        if (a < 0 || a >= N || b < 0 || b >= N || d < 1 || d > 100000000) {
            return 1;
        }
        
        graph[a].push_back({b, d});
        graph[b].push_back({a, d});
    }
    
    while (Q--) {
        int S, T;
        cin >> S >> T;
        
        // Validate query bounds
        if (S < 1 || S >= N || T < 1 || T >= N) {
            cout << "0\n";
            // Skip this query by reading remaining input
            for (int i = 0; i < S + T; i++) {
                int dummy;
                cin >> dummy;
            }
            continue;
        }
        
        vector<int> sources(S);
        for (int i = 0; i < S; i++) {
            cin >> sources[i];
            // Validate source node
            if (sources[i] < 0 || sources[i] >= N) {
                sources[i] = 0; // Default to valid node
            }
        }
        
        vector<int> targets(T);
        vector<bool> isTarget(N, false);
        for (int i = 0; i < T; i++) {
            cin >> targets[i];
            // Validate target node
            if (targets[i] >= 0 && targets[i] < N) {
                isTarget[targets[i]] = true;
            }
        }
        
        // Multi-source Dijkstra
        vector<ll> dist(N, LLONG_MAX);
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        
        // Initialize all sources with distance 0
        for (int src : sources) {
            if (src >= 0 && src < N) {
                dist[src] = 0;
                pq.push({0, src});
            }
        }
        
        ll answer = LLONG_MAX;
        
        while (!pq.empty()) {
            ll d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            
            // Skip if we've already found a better path to this node
            if (d > dist[u]) continue;
            
            // Check if this node is a target
            if (isTarget[u]) {
                answer = d;
                break; // Found the closest target
            }
            
            // Explore neighbors
            for (auto& edge : graph[u]) {
                int v = edge.first;
                ll w = edge.second;
                
                // Prevent overflow and validate bounds
                if (v >= 0 && v < N && dist[u] != LLONG_MAX) {
                    ll newDist = dist[u] + w;
                    // Check for overflow
                    if (newDist < dist[v] && newDist >= dist[u]) {
                        dist[v] = newDist;
                        pq.push({dist[v], v});
                    }
                }
            }
        }
        
        cout << answer << "\n";
    }
    
    return 0;
}