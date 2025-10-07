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

int solve(int start, int end, int n) {
    if (start == end) return 0;
    
    // Use a simpler approach with just distance tracking
    int* dist = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 0; i <= n; i++) {
        dist[i] = INT_MAX;
    }
    
    State* queue = (State*)malloc(n * 1000 * sizeof(State));
    int front = 0, rear = 0;
    
    // Start BFS from start node
    dist[start] = 0;
    queue[rear++] = (State){start, -1, 0}; // -1 means no color used yet
    
    while (front < rear) {
        State current = queue[front++];
        int node = current.node;
        int last_color = current.last_color;
        int warp_lines = current.warp_lines;
        
        if (node == end) {
            free(dist);
            free(queue);
            return warp_lines;
        }
        
        // Explore neighbors
        for (Edge* e = adj[node]; e != NULL; e = e->next) {
            int next_node = e->to;
            int edge_color = e->color;
            
            int new_warp_lines = warp_lines;
            if (last_color == -1) {
                // First move
                new_warp_lines = 1;
            } else if (edge_color != last_color) {
                // Different color, increment
                new_warp_lines++;
            }
            // Same color, no increment needed
            
            if (new_warp_lines < dist[next_node]) {
                dist[next_node] = new_warp_lines;
                queue[rear++] = (State){next_node, edge_color, new_warp_lines};
            }
        }
    }
    
    int result = dist[end];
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
        
        // Read edges
        for (int i = 0; i < m; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            addEdge(u, v, c);
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        int result = solve(start, end, n);
        printf("%d\n", result);
        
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