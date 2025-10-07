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
    
    // BFS with state: (node, last_color_used, warp_lines_count)
    State* queue = (State*)malloc(n * 10000 * sizeof(State));
    int front = 0, rear = 0;
    
    // visited[node][color] = minimum warp lines to reach node with last color = color
    int** visited = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        visited[i] = (int*)malloc(200001 * sizeof(int));
        for (int j = 0; j <= 200000; j++) {
            visited[i][j] = INT_MAX;
        }
    }
    
    // Start with any edge from start node
    for (Edge* e = adj[start]; e != NULL; e = e->next) {
        int next_node = e->to;
        int color = e->color;
        
        if (visited[next_node][color] > 1) {
            visited[next_node][color] = 1;
            queue[rear++] = (State){next_node, color, 1};
        }
    }
    
    while (front < rear) {
        State current = queue[front++];
        int node = current.node;
        int last_color = current.last_color;
        int warp_lines = current.warp_lines;
        
        if (node == end) {
            // Clean up
            for (int i = 0; i <= n; i++) {
                free(visited[i]);
            }
            free(visited);
            free(queue);
            return warp_lines;
        }
        
        // Skip if we've found a better path to this state
        if (warp_lines > visited[node][last_color]) continue;
        
        // Explore neighbors
        for (Edge* e = adj[node]; e != NULL; e = e->next) {
            int next_node = e->to;
            int edge_color = e->color;
            
            int new_warp_lines = warp_lines;
            if (edge_color != last_color) {
                new_warp_lines++;
            }
            
            if (new_warp_lines < visited[next_node][edge_color]) {
                visited[next_node][edge_color] = new_warp_lines;
                queue[rear++] = (State){next_node, edge_color, new_warp_lines};
            }
        }
    }
    
    // Clean up
    for (int i = 0; i <= n; i++) {
        free(visited[i]);
    }
    free(visited);
    free(queue);
    
    return -1;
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