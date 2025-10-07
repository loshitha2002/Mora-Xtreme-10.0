#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_N 200005

typedef struct {
    int to;
    int color;
    struct Edge* next;
} Edge;

typedef struct {
    int node;
    int dist;
} QueueItem;

Edge* adj[MAX_N];
int dist[MAX_N];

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

int bfs(int start, int end, int n) {
    if (start == end) return 0;
    
    // Initialize distances
    for (int i = 1; i <= n; i++) {
        dist[i] = INT_MAX;
    }
    
    // Use 0-1 BFS approach
    // If we stay on same color: distance += 0
    // If we switch color: distance += 1
    
    QueueItem* queue = (QueueItem*)malloc(n * 1000 * sizeof(QueueItem));
    int front = 0, rear = 0;
    
    dist[start] = 0;
    queue[rear++] = (QueueItem){start, 0};
    
    while (front < rear) {
        QueueItem current = queue[front++];
        int u = current.node;
        int d = current.dist;
        
        if (d > dist[u]) continue;
        
        if (u == end) {
            free(queue);
            return d;
        }
        
        // Explore all neighbors
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            int v = e->to;
            int color = e->color;
            
            // For the first move, cost is 1 (we must use some color)
            // For subsequent moves, cost is 0 if same color, 1 if different color
            int new_dist = (d == 0) ? 1 : d + 1;
            
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                queue[rear++] = (QueueItem){v, new_dist};
            }
        }
    }
    
    free(queue);
    return -1;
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
        
        // Read edges
        for (int i = 0; i < m; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            addEdge(u, v, c);
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        int result = bfs(start, end, n);
        printf("%d\n", result);
        
        // Clean up memory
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