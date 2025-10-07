#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <unordered_set>
using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

vector<vector<pair<int, ll>>> graph;
int N;

// Optimized multi-source Dijkstra with early termination
ll findMinDistance(const vector<int>& sources, const vector<int>& targets) {
    vector<ll> dist(N, LLONG_MAX);
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    
    // Use unordered_set for faster target lookup
    unordered_set<int> targetSet(targets.begin(), targets.end());
    
    // Initialize all sources
    for (int src : sources) {
        if (src >= 0 && src < N) {
            dist[src] = 0;
            pq.push({0, src});
        }
    }
    
    while (!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        
        // Early termination - skip if we've found a better path
        if (d > dist[u]) continue;
        
        // Check if current node is a target
        if (targetSet.count(u)) {
            return d;
        }
        
        // Explore neighbors
        for (const auto& edge : graph[u]) {
            int v = edge.first;
            ll w = edge.second;
            
            if (v >= 0 && v < N && dist[u] != LLONG_MAX) {
                ll newDist = dist[u] + w;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    pq.push({newDist, v});
                }
            }
        }
    }
    
    return LLONG_MAX;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int Q;
    cin >> N >> Q;
    
    graph.resize(N);
    
    // Read edges
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        ll d;
        cin >> a >> b >> d;
        graph[a].push_back({b, d});
        graph[b].push_back({a, d});
    }
    
    // Process queries
    while (Q--) {
        int S, T;
        cin >> S >> T;
        
        vector<int> sources(S);
        for (int i = 0; i < S; i++) {
            cin >> sources[i];
        }
        
        vector<int> targets(T);
        for (int i = 0; i < T; i++) {
            cin >> targets[i];
        }
        
        // Handle edge cases
        if (S == 0 || T == 0) {
            cout << LLONG_MAX << "\n";
            continue;
        }
        
        // Check if any source is also a target
        unordered_set<int> sourceSet(sources.begin(), sources.end());
        bool found = false;
        for (int target : targets) {
            if (sourceSet.count(target)) {
                cout << "0\n";
                found = true;
                break;
            }
        }
        
        if (!found) {
            ll result = findMinDistance(sources, targets);
            cout << result << "\n";
        }
    }
    
    return 0;
}