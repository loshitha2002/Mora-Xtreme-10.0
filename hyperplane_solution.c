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

int bfs(int start, int end, int n) {
    if (start == end) return 0;
    
    int* dist = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 0; i <= n; i++) {
        dist[i] = INT_MAX;
    }
    
    typedef struct {
        int node;
        int warp_lines;
    } QItem;
    
    QItem* queue = (QItem*)malloc(n * 1000 * sizeof(QItem));
    int front = 0, rear = 0;
    
    dist[start] = 0;
    queue[rear++] = (QItem){start, 0};
    
    while (front < rear) {
        QItem current = queue[front++];
        int u = current.node;
        int d = current.warp_lines;
        
        if (u == end) {
            free(dist);
            free(queue);
            return d;
        }
        
        if (d > dist[u]) continue;
        
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            int v = e->to;
            int new_dist = d + 1;
            
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                queue[rear++] = (QItem){v, new_dist};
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
            goto cleanup;
        }
        
        // Check if start and end are connected by any single color
        bool color_used[200001] = {false};
        for (int i = 0; i < m; i++) {
            color_used[edges[i].c] = true;
        }
        
        bool found_single_color = false;
        for (int color = 1; color <= 200000; color++) {
            if (!color_used[color]) continue;
            
            UnionFind uf;
            initUF(&uf, n);
            
            // Connect nodes with this color
            for (int i = 0; i < m; i++) {
                if (edges[i].c == color) {
                    unionUF(&uf, edges[i].u, edges[i].v);
                }
            }
            
            if (findUF(&uf, start) == findUF(&uf, end)) {
                printf("1\n");
                found_single_color = true;
                break;
            }
        }
        
        if (!found_single_color) {
            // Use BFS to find minimum warp lines
            int result = bfs(start, end, n);
            printf("%d\n", result);
        }
        
        cleanup:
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