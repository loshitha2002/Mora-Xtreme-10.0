#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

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

int solve(int start, int end, int n, int* colors, int unique_colors) {
    if (start == end) return 0;
    
    // Use a hash map approach to track visited states
    // State: (node << 20) | color_index
    #define MAX_STATES 500000
    long long* visited_states = (long long*)malloc(MAX_STATES * sizeof(long long));
    int* state_dist = (int*)malloc(MAX_STATES * sizeof(int));
    int state_count = 0;
    
    // Queue for BFS
    State* queue = (State*)malloc(500000 * sizeof(State));
    int front = 0, rear = 0;
    
    // Create color mapping for compression
    int* color_map = (int*)malloc(200001 * sizeof(int));
    for (int i = 0; i <= 200000; i++) color_map[i] = -1;
    
    for (int i = 0; i < unique_colors; i++) {
        color_map[colors[i]] = i;
    }
    
    // Start BFS - add initial state for each possible color from start
    for (Edge* e = adj[start]; e != NULL; e = e->next) {
        int color_idx = color_map[e->color];
        if (color_idx != -1) {
            queue[rear++] = (State){e->to, e->color, 1};
        }
    }
    
    while (front < rear) {
        State current = queue[front++];
        int node = current.node;
        int last_color = current.last_color;
        int warp_lines = current.warp_lines;
        
        if (node == end) {
            free(visited_states);
            free(state_dist);
            free(queue);
            free(color_map);
            return warp_lines;
        }
        
        // Explore neighbors
        for (Edge* e = adj[node]; e != NULL; e = e->next) {
            int next_node = e->to;
            int edge_color = e->color;
            int color_idx = color_map[edge_color];
            
            if (color_idx == -1) continue; // Invalid color
            
            int new_warp_lines = warp_lines;
            if (edge_color != last_color) {
                new_warp_lines++;
            }
            
            // Create state hash
            long long state_hash = ((long long)next_node << 20) | color_idx;
            
            // Check if this state was visited with better distance
            bool should_add = true;
            for (int i = 0; i < state_count; i++) {
                if (visited_states[i] == state_hash && state_dist[i] <= new_warp_lines) {
                    should_add = false;
                    break;
                }
            }
            
            if (should_add && state_count < MAX_STATES - 1 && rear < 499999) {
                visited_states[state_count] = state_hash;
                state_dist[state_count] = new_warp_lines;
                state_count++;
                queue[rear++] = (State){next_node, edge_color, new_warp_lines};
            }
        }
    }
    
    free(visited_states);
    free(state_dist);
    free(queue);
    free(color_map);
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
        
        typedef struct {
            int u, v, c;
        } EdgeInfo;
        EdgeInfo* edges = (EdgeInfo*)malloc(m * sizeof(EdgeInfo));
        
        // Collect unique colors
        bool color_used[200001] = {false};
        int unique_colors_list[200001];
        int unique_count = 0;
        
        // Read edges
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].c);
            addEdge(edges[i].u, edges[i].v, edges[i].c);
            
            if (!color_used[edges[i].c]) {
                color_used[edges[i].c] = true;
                unique_colors_list[unique_count++] = edges[i].c;
            }
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        // Check if reachable with single color
        bool found_single = false;
        
        for (int i = 0; i < unique_count && !found_single; i++) {
            int color = unique_colors_list[i];
            UnionFind uf;
            initUF(&uf, n);
            
            for (int j = 0; j < m; j++) {
                if (edges[j].c == color) {
                    unionUF(&uf, edges[j].u, edges[j].v);
                }
            }
            
            if (findUF(&uf, start) == findUF(&uf, end)) {
                printf("1\n");
                found_single = true;
            }
        }
        
        if (!found_single) {
            int result = solve(start, end, n, unique_colors_list, unique_count);
            printf("%d\n", result);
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