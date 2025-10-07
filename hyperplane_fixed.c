#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define MAX_N 200005
#define MAX_COLOR 200005

typedef struct Edge {
    int to;
    int color;
    struct Edge* next;
} Edge;

typedef struct {
    int parent[MAX_N];
} UnionFind;

typedef struct {
    int node;
    int last_color;
    int warp_lines;
} State;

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

void initUF(UnionFind* uf, int n) {
    for (int i = 0; i <= n; i++) {
        uf->parent[i] = i;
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
    if (px != py) {
        uf->parent[px] = py;
    }
}

int solve(int start, int end, int n, int max_color) {
    if (start == end) return 0;
    
    // Use Dijkstra's algorithm approach
    // State: (warp_lines, node, last_color)
    typedef struct {
        int warp_lines;
        int node;
        int last_color;
    } PQItem;
    
    // Priority queue simulation using array (for simplicity)
    PQItem* pq = (PQItem*)malloc(1000000 * sizeof(PQItem));
    int pq_size = 0;
    
    // Distance array: dist[node][color] = min warp lines to reach node with last color
    // Use hash map approach to save memory - only allocate what we need
    int** dist = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        dist[i] = (int*)malloc((max_color + 2) * sizeof(int));
        for (int j = 0; j <= max_color + 1; j++) {
            dist[i][j] = INT_MAX;
        }
    }
    
    // Start with dummy color 0 (no color used yet)
    pq[pq_size++] = (PQItem){0, start, 0};
    dist[start][0] = 0;
    
    while (pq_size > 0) {
        // Find minimum element (simple linear search for small sizes)
        int min_idx = 0;
        for (int i = 1; i < pq_size; i++) {
            if (pq[i].warp_lines < pq[min_idx].warp_lines) {
                min_idx = i;
            }
        }
        
        PQItem current = pq[min_idx];
        // Remove from queue by swapping with last element
        pq[min_idx] = pq[--pq_size];
        
        int node = current.node;
        int last_color = current.last_color;
        int warp_lines = current.warp_lines;
        
        // Skip if we've found a better path to this state
        if (warp_lines > dist[node][last_color]) continue;
        
        // If we reached the end, return the result
        if (node == end) {
            // Clean up
            for (int i = 0; i <= n; i++) {
                free(dist[i]);
            }
            free(dist);
            free(pq);
            return warp_lines;
        }
        
        // Explore neighbors
        for (Edge* e = adj[node]; e != NULL; e = e->next) {
            int next_node = e->to;
            int edge_color = e->color;
            
            int new_warp_lines = warp_lines;
            if (last_color == 0) {
                // First move
                new_warp_lines = 1;
            } else if (edge_color != last_color) {
                // Different color
                new_warp_lines++;
            }
            // Same color: no increment
            
            if (edge_color <= max_color && new_warp_lines < dist[next_node][edge_color]) {
                dist[next_node][edge_color] = new_warp_lines;
                if (pq_size < 999999) {
                    pq[pq_size++] = (PQItem){new_warp_lines, next_node, edge_color};
                }
            }
        }
    }
    
    // Find minimum distance to end node with any color
    int result = INT_MAX;
    for (int color = 1; color <= max_color; color++) {
        if (dist[end][color] < result) {
            result = dist[end][color];
        }
    }
    
    // Clean up
    for (int i = 0; i <= n; i++) {
        free(dist[i]);
    }
    free(dist);
    free(pq);
    
    return (result == INT_MAX) ? -1 : result;
}

int main() {
    int t;
    scanf("%d", &t);
    
    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);
        
        // Initialize adjacency list
        for (int i = 1; i <= n; i++) {
            adj[i] = NULL;
        }
        
        typedef struct {
            int u, v, c;
        } EdgeInfo;
        EdgeInfo* edges = (EdgeInfo*)malloc(m * sizeof(EdgeInfo));
        
        int max_color = 0;
        
        // Read edges
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].c);
            addEdge(edges[i].u, edges[i].v, edges[i].c);
            if (edges[i].c > max_color) {
                max_color = edges[i].c;
            }
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        if (start == end) {
            printf("0\n");
        } else {
            // Check if reachable with single color
            bool found_single = false;
            
            // Only check colors that actually exist
            for (int color = 1; color <= max_color && !found_single; color++) {
                UnionFind uf;
                initUF(&uf, n);
                
                bool color_exists = false;
                for (int i = 0; i < m; i++) {
                    if (edges[i].c == color) {
                        unionUF(&uf, edges[i].u, edges[i].v);
                        color_exists = true;
                    }
                }
                
                if (color_exists && findUF(&uf, start) == findUF(&uf, end)) {
                    printf("1\n");
                    found_single = true;
                }
            }
            
            if (!found_single) {
                int result = solve(start, end, n, max_color);
                printf("%d\n", result);
            }
        }
        
        free(edges);
        
        // Clean up adjacency list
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