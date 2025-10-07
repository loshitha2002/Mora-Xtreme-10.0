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

int solve(int start, int end, int n) {
    if (start == end) return 0;
    
    // State space: (node, last_color_used)
    // We use a 2D visited array to track minimum warp lines to reach each (node, color) state
    int** dist = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        dist[i] = (int*)malloc(200001 * sizeof(int));
        for (int j = 0; j <= 200000; j++) {
            dist[i][j] = INT_MAX;
        }
    }
    
    State* queue = (State*)malloc(n * 10000 * sizeof(State));
    int front = 0, rear = 0;
    
    // Initialize: start node with no color used yet
    queue[rear++] = (State){start, -1, 0};
    
    while (front < rear) {
        State current = queue[front++];
        int node = current.node;
        int last_color = current.last_color;
        int warp_lines = current.warp_lines;
        
        // Explore all edges from current node
        for (Edge* e = adj[node]; e != NULL; e = e->next) {
            int next_node = e->to;
            int edge_color = e->color;
            
            int new_warp_lines = warp_lines;
            if (last_color == -1) {
                // First move, use this color
                new_warp_lines = 1;
            } else if (edge_color != last_color) {
                // Switch to different color
                new_warp_lines++;
            }
            // If same color, warp_lines stays the same
            
            if (new_warp_lines < dist[next_node][edge_color]) {
                dist[next_node][edge_color] = new_warp_lines;
                queue[rear++] = (State){next_node, edge_color, new_warp_lines};
            }
        }
    }
    
    // Find minimum warp lines to reach end node with any color
    int result = INT_MAX;
    for (int color = 1; color <= 200000; color++) {
        if (dist[end][color] < result) {
            result = dist[end][color];
        }
    }
    
    // Clean up
    for (int i = 0; i <= n; i++) {
        free(dist[i]);
    }
    free(dist);
    free(queue);
    
    return (result == INT_MAX) ? -1 : result;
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
        
        // Read edges and build graph
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].c);
            addEdge(edges[i].u, edges[i].v, edges[i].c);
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        if (start == end) {
            printf("0\n");
        } else {
            // Check if reachable with single color first (optimization)
            bool found_single = false;
            bool color_used[200001] = {false};
            for (int i = 0; i < m; i++) {
                color_used[edges[i].c] = true;
            }
            
            for (int color = 1; color <= 200000 && !found_single; color++) {
                if (!color_used[color]) continue;
                
                UnionFind uf;
                initUF(&uf, n);
                
                for (int i = 0; i < m; i++) {
                    if (edges[i].c == color) {
                        unionUF(&uf, edges[i].u, edges[i].v);
                    }
                }
                
                if (findUF(&uf, start) == findUF(&uf, end)) {
                    printf("1\n");
                    found_single = true;
                }
            }
            
            if (!found_single) {
                int result = solve(start, end, n);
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