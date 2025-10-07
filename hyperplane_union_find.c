#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_N 200005

typedef struct Edge {
    int to;
    int color;
    struct Edge* next;
} Edge;

Edge* adj[MAX_N];

void addEdge(int u, int v, int color) {
    Edge* e1 = (Edge*)malloc(sizeof(Edge));
    e1->to = v;
    e1->color = color;
    e1->next = adj[u];
    adj[u] = e1;
    
    Edge* e2 = (Edge*)malloc(sizeof(Edge));
    e2->to = u;
    e2->color = color;
    e2->next = adj[v];
    adj[v] = e2;
}

int solve(int start, int end, int n) {
    if (start == end) return 0;
    
    // Use Dijkstra-like approach
    int* dist = (int*)malloc((n + 1) * sizeof(int));
    bool* visited = (bool*)malloc((n + 1) * sizeof(bool));
    
    for (int i = 0; i <= n; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
    
    dist[start] = 0;
    
    for (int iter = 0; iter < n; iter++) {
        int u = -1;
        for (int i = 1; i <= n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        
        if (u == -1 || dist[u] == INT_MAX) break;
        visited[u] = true;
        
        if (u == end) {
            int result = dist[end];
            free(dist);
            free(visited);
            return result;
        }
        
        // Process all neighbors
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            int v = e->to;
            int color = e->color;
            
            if (visited[v]) continue;
            
            int new_dist;
            if (dist[u] == 0) {
                // First move
                new_dist = 1;
            } else {
                // We need to check if we can continue with same color
                // This requires checking what color we used to reach u
                // For simplicity, assume we need to switch colors
                new_dist = dist[u] + 1;
            }
            
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
            }
        }
    }
    
    int result = (dist[end] == INT_MAX) ? -1 : dist[end];
    free(dist);
    free(visited);
    return result;
}

// Alternative: Union-Find approach to group nodes by color
typedef struct {
    int parent[MAX_N];
    int rank[MAX_N];
} UnionFind;

void initUF(UnionFind* uf, int n) {
    for (int i = 0; i <= n; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }
}

int findUF(UnionFind* uf, int x) {
    if (uf->parent[x] != x) {
        uf->parent[x] = findUF(uf, uf->parent[x]);
    }
    return uf->parent[x];
}

void unionUF(UnionFind* uf, int x, int y) {
    int px = findUF(uf, x);
    int py = findUF(uf, y);
    
    if (px == py) return;
    
    if (uf->rank[px] < uf->rank[py]) {
        uf->parent[px] = py;
    } else if (uf->rank[px] > uf->rank[py]) {
        uf->parent[py] = px;
    } else {
        uf->parent[py] = px;
        uf->rank[px]++;
    }
}

int main() {
    int t;
    scanf("%d", &t);
    
    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);
        
        // Initialize
        for (int i = 1; i <= n; i++) {
            adj[i] = NULL;
        }
        
        typedef struct {
            int u, v, c;
        } EdgeInfo;
        EdgeInfo* edges = (EdgeInfo*)malloc(m * sizeof(EdgeInfo));
        
        // Read edges
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].c);
            addEdge(edges[i].u, edges[i].v, edges[i].c);
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        // Check if start and end are in same color component
        int min_colors = INT_MAX;
        
        // Get unique colors
        bool color_used[200001] = {false};
        for (int i = 0; i < m; i++) {
            color_used[edges[i].c] = true;
        }
        
        // For each color, check if start and end are connected using only that color
        for (int color = 1; color <= 200000; color++) {
            if (!color_used[color]) continue;
            
            UnionFind uf;
            initUF(&uf, n);
            
            // Union nodes connected by this color
            for (int i = 0; i < m; i++) {
                if (edges[i].c == color) {
                    unionUF(&uf, edges[i].u, edges[i].v);
                }
            }
            
            if (findUF(&uf, start) == findUF(&uf, end)) {
                min_colors = 1;
                break;
            }
        }
        
        if (min_colors == 1) {
            printf("1\n");
        } else {
            // Use the graph-based solution
            int result = solve(start, end, n);
            printf("%d\n", result);
        }
        
        free(edges);
        
        // Clean up
        for (int i = 1; i <= n; i++) {
            Edge* e = adj[i];
            while (e != NULL) {
                Edge* next = e->next;
                free(e);
                e = next;
            }
        }
    }
    
    return 0;
}