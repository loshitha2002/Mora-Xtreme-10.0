#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <cstring>
using namespace std;

typedef long long ll;

const ll INF = 1e18;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, Q;
    cin >> N >> Q;
    
    vector<vector<pair<int, ll>>> adj(N);
    
    // Build adjacency list
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        ll d;
        cin >> a >> b >> d;
        adj[a].emplace_back(b, d);
        adj[b].emplace_back(a, d);
    }
    
    while (Q--) {
        int S, T;
        cin >> S >> T;
        
        vector<int> sources(S), targets(T);
        vector<bool> isTarget(N, false);
        
        for (int i = 0; i < S; i++) {
            cin >> sources[i];
        }
        
        for (int i = 0; i < T; i++) {
            cin >> targets[i];
            isTarget[targets[i]] = true;
        }
        
        // Check if any source is already a target
        bool foundZero = false;
        for (int src : sources) {
            if (isTarget[src]) {
                foundZero = true;
                break;
            }
        }
        
        if (foundZero) {
            cout << "0\n";
            continue;
        }
        
        // Multi-source Dijkstra with optimizations
        vector<ll> dist(N, INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        
        // Initialize sources
        for (int src : sources) {
            dist[src] = 0;
            pq.emplace(0, src);
        }
        
        ll answer = INF;
        
        while (!pq.empty() && answer == INF) {
            ll d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            
            if (d > dist[u]) continue;
            
            // Check if we reached a target
            if (isTarget[u]) {
                answer = d;
                break;
            }
            
            // Relax edges
            for (const auto& edge : adj[u]) {
                int v = edge.first;
                ll w = edge.second;
                ll newDist = dist[u] + w;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    pq.emplace(newDist, v);
                }
            }
        }
        
        cout << answer << "\n";
    }
    
    return 0;
}