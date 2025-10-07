#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_N 200005
#define MAX_C 200005
#define INF 1000000

typedef struct {
    int to;
    int color;
    int next;
} Edge;

typedef struct {
    int node;
    int colors_used;
} State;

typedef struct {
    State* data;
    int front, rear, size;
} Queue;

Edge edges[MAX_C * 2];
int head[MAX_N];
int edge_count;

Queue* createQueue(int capacity) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->data = (State*)malloc(capacity * sizeof(State));
    q->front = q->rear = 0;
    q->size = capacity;
    return q;
}

void enqueue(Queue* q, int node, int colors) {
    q->data[q->rear].node = node;
    q->data[q->rear].colors_used = colors;
    q->rear = (q->rear + 1) % q->size;
}

State dequeue(Queue* q) {
    State result = q->data[q->front];
    q->front = (q->front + 1) % q->size;
    return result;
}

bool isEmpty(Queue* q) {
    return q->front == q->rear;
}

void addEdge(int u, int v, int color) {
    edges[edge_count].to = v;
    edges[edge_count].color = color;
    edges[edge_count].next = head[u];
    head[u] = edge_count++;
    
    edges[edge_count].to = u;
    edges[edge_count].color = color;
    edges[edge_count].next = head[v];
    head[v] = edge_count++;
}

int solve(int n, int start, int end) {
    if (start == end) return 0;
    
    // BFS to find minimum number of colors
    Queue* q = createQueue(n * 10);
    bool** visited = (bool**)malloc((n + 1) * sizeof(bool*));
    for (int i = 0; i <= n; i++) {
        visited[i] = (bool*)calloc(MAX_C, sizeof(bool));
    }
    
    enqueue(q, start, 0);
    
    while (!isEmpty(q)) {
        State current = dequeue(q);
        int node = current.node;
        int colors = current.colors_used;
        
        if (node == end) {
            // Clean up
            free(q->data);
            free(q);
            for (int i = 0; i <= n; i++) {
                free(visited[i]);
            }
            free(visited);
            return colors;
        }
        
        // Explore all edges from current node
        for (int edge_idx = head[node]; edge_idx != -1; edge_idx = edges[edge_idx].next) {
            int next_node = edges[edge_idx].to;
            int edge_color = edges[edge_idx].color;
            
            // Check if we can reach next_node with colors+1 colors
            if (colors + 1 < MAX_C && !visited[next_node][colors + 1]) {
                visited[next_node][colors + 1] = true;
                enqueue(q, next_node, colors + 1);
            }
        }
    }
    
    // Clean up
    free(q->data);
    free(q);
    for (int i = 0; i <= n; i++) {
        free(visited[i]);
    }
    free(visited);
    
    return -1; // No path found
}

int main() {
    int t;
    scanf("%d", &t);
    
    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);
        
        // Initialize
        edge_count = 0;
        for (int i = 0; i <= n; i++) {
            head[i] = -1;
        }
        
        // Read edges
        for (int i = 0; i < m; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            addEdge(u, v, c);
        }
        
        int start, end;
        scanf("%d %d", &start, &end);
        
        int result = solve(n, start, end);
        printf("%d\n", result);
    }
    
    return 0;
}