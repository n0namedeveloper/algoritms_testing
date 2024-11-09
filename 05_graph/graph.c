#include <stdio.h>
#include "err.h"
#include "graph.h"
#include "lqueue.h"

struct GraphRecord {
    int adj[max][max];
    int visited[max];
    int nodes;
};

Graph CreateGraph(int NodesCount) {
    Graph G;

    G = malloc(sizeof(struct GraphRecord));
    if (G == NULL) Error("Out of space!!!");

    G->nodes = NodesCount;

    return G;
}

void DisposeGraph(Graph G) {
    free(G);
}

void buildadjm(Graph G) {
    int i, j;
    for (i = 0; i < G->nodes; i++)
        for (j = 0; j < G->nodes; j++) {
            printf("enter 1 if there is an edge from %d to %d, otherwise enter 0 \n", i, j);
            scanf("%d", &(G->adj[i][j]));
        }
}

void printadjm(Graph G) {
    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++)
            printf(" %d", G->adj[i][j]);
        putchar('\n');
    }
}

void ClearVisited(Graph G) {
    int n;
    for (n = 0; n < G->nodes; n++)
        G->visited[n] = 0;
}

// Depth-First Search (DFS)
void dfs(Graph G, int v0) {
    ClearVisited(G);
    dfs2(G, v0);
}

void dfs2(Graph G, int v) {
    int w;

    printf("The node opened: %d\n", v);
    G->visited[v] = 1;  // Mark the node as visited (opened)
    for (w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            printf("Edge: (%d, %d)\n", v, w);  // Output edge for DFS spanning tree
            dfs2(G, w);
        }
    }
    G->visited[v] = 2;  // Mark the node as fully processed (closed)
}

// Breadth-First Search (BFS)
void bfs(Graph G, int v0) {
    ClearVisited(G);
    LQueue Q = CreateQueue();
    Enqueue(v0, Q);
    G->visited[v0] = 1;

    while (!IsEmptyQueue(Q)) {
        int v = FrontAndDequeue(Q);
        printf("The node opened: %d\n", v);

        for (int w = 0; w < G->nodes; w++) {
            if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                printf("Edge: (%d, %d)\n", v, w);  // Output edge for BFS spanning tree
                G->visited[w] = 1;
                Enqueue(w, Q);
            }
        }
    }

    RemoveQueue(&Q);
}

// DFS Spanning Tree
void dfsst(Graph G, int v0) {
    ClearVisited(G);
    printf("DFS Spanning tree edges:\n");
    dfs2(G, v0);
}

// BFS Spanning Tree
void bfsst(Graph G, int v0) {
    ClearVisited(G);
    LQueue Q = CreateQueue();
    Enqueue(v0, Q);
    G->visited[v0] = 1;
    printf("BFS Spanning tree edges:\n");

    while (!IsEmptyQueue(Q)) {
        int v = FrontAndDequeue(Q);

        for (int w = 0; w < G->nodes; w++) {
            if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                printf("Edge: (%d, %d)\n", v, w);  // Output edge for BFS spanning tree
                G->visited[w] = 1;
                Enqueue(w, Q);
            }
        }
    }

    RemoveQueue(&Q);
}
