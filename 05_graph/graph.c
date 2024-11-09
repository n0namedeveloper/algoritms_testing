#include <stdio.h>
#include <stdlib.h>
#include "err.h"
#include "graph.h"
#include "lqueue.h"


struct GraphRecord {
    int adj[max][max];
    int visited[max];
    int nodes;
};

// Function to create a graph with a specified number of nodes
Graph CreateGraph(int NodesCount) {
    if (NodesCount <= 0 || NodesCount > max) {
        Error("Invalid number of nodes!");
    }

    Graph G = malloc(sizeof(struct GraphRecord));
    if (G == NULL) {
        Error("Out of space!!!");
    }
    G->nodes = NodesCount;
    ClearVisited(G); // Initialize visited nodes
    return G;
}

// Function to free the allocated memory for the graph
void DisposeGraph(Graph G) {
    if (G != NULL) {
        free(G);
    }
}

// Function to build the adjacency matrix of a graph
void buildadjm(Graph G) {
    if (G == NULL) {
        Error("Graph is NULL while building adjacency matrix!");
    }

    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++) {
            printf("Enter 1 if there is an edge from %d to %d, otherwise enter 0: ", i, j);
            scanf("%d", &G->adj[i][j]);
        }
    }
}

// Function to print the adjacency matrix
void printadjm(Graph G) {
    if (G == NULL) {
        Error("Graph is NULL while printing adjacency matrix!");
    }

    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++)
            printf(" %d", G->adj[i][j]);
        putchar('\n');
    }
}

// Function to clear the visited status of each node
void ClearVisited(Graph G) {
    if (G == NULL) {
        Error("Graph is NULL while clearing visited nodes!");
    }

    for (int n = 0; n < G->nodes; n++)
        G->visited[n] = 0;
}

// Depth-First Search traversal with component checking
void dfs(Graph G, int start) {
    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {
        Error("Invalid argument for DFS: Graph is NULL or start node is out of range.");
    }

    ClearVisited(G);
    printf("Component starting from node %d:\n", start);
    dfs2(G, start);

    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) {
            printf("Component starting from node %d:\n", v);
            dfs2(G, v);
        }
    }
}

// Recursive DFS helper function
void dfs2(Graph G, int v) {
    if (G == NULL) {
        Error("Graph is NULL during DFS traversal!");
    }

    G->visited[v] = 1;
    printf("Visited node: %d\n", v);

    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            dfs2(G, w);
        }
    }
}

// Depth-First Spanning Tree (DFSS) function
void dfsst(Graph G, int start) {
    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {
        Error("Invalid argument for DFS Spanning Tree.");
    }

    ClearVisited(G);
    printf("DFS Spanning Tree starting from node %d:\n", start);
    dfsst2(G, start);

    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) {
            printf("DFS Spanning Tree starting from node %d:\n", v);
            dfsst2(G, v);
        }
    }
}

// Helper function for DFS Spanning Tree recursion
void dfsst2(Graph G, int v) {
    if (G == NULL) {
        Error("Graph is NULL during DFS Spanning Tree traversal!");
    }

    G->visited[v] = 1;
    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            printf("Edge in DFS Spanning Tree: (%d, %d)\n", v, w);
            dfsst2(G, w);
        }
    }
}

// Breadth-First Search traversal with component checking
void bfs(Graph G, int start) {
    if (G == NULL || start < 0 || start >= G->nodes) {
        Error("Invalid argument for BFS.");
    }

    ClearVisited(G);

    LQueue Q = CreateQueue();
    if (Q == NULL) {
        Error("Queue creation failed.");
    }

    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) {
            printf("Component starting from node %d:\n", v);
            Enqueue(v, Q);
            G->visited[v] = 1;

            while (!IsEmptyQueue(Q)) {
                int u = FrontAndDequeue(Q);
                printf("Visited node: %d\n", u);

                for (int w = 0; w < G->nodes; w++) {
                    if (G->adj[u][w] == 1 && G->visited[w] == 0) {
                        Enqueue(w, Q);
                        G->visited[w] = 1;
                    }
                }
            }
        }
    }

    MakeEmptyQueue(Q);
    RemoveQueue(&Q);
}

// Breadth-First Spanning Tree (BFSS) function
void bfsst(Graph G, int start) {
    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {
        printf("Invalid argument for BFS Spanning Tree.\n");
        return;
    }

    ClearVisited(G);

    LQueue Q = CreateQueue();
    if (Q == NULL) {
        printf("Queue creation failed.\n");
        return;
    }

    printf("BFS Spanning Tree starting from node %d:\n", start);
    Enqueue(start, Q);
    G->visited[start] = 1;

    while (!IsEmptyQueue(Q)) {
        int u = FrontAndDequeue(Q);

        for (int w = 0; w < G->nodes; w++) {
            if (G->adj[u][w] == 1 && G->visited[w] == 0) {
                printf("Edge in BFS Spanning Tree: (%d, %d)\n", u, w);
                Enqueue(w, Q);
                G->visited[w] = 1;
            }
        }
    }

    // Дополнительно проверяем, были ли ещё не посещённые узлы (для разделённых компонентов графа)
    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) { // Если узел ещё не посещён
            printf("BFS Spanning Tree starting from node %d:\n", v);
            Enqueue(v, Q);  // Начинаем новый обход
            G->visited[v] = 1;

            while (!IsEmptyQueue(Q)) {
                int u = FrontAndDequeue(Q);

                for (int w = 0; w < G->nodes; w++) {
                    if (G->adj[u][w] == 1 && G->visited[w] == 0) {
                        printf("Edge in BFS Spanning Tree: (%d, %d)\n", u, w);
                        Enqueue(w, Q);
                        G->visited[w] = 1;
                    }
                }
            }
        }
    }

    MakeEmptyQueue(Q);
    RemoveQueue(&Q);
}

