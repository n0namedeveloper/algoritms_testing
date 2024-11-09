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
        return NULL;
    }

    Graph G = malloc(sizeof(struct GraphRecord));
    if (G == NULL) Error("Out of space!!!");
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
    if (G == NULL) return;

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
    if (G == NULL) return;

    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++)
            printf(" %d", G->adj[i][j]);
        putchar('\n');
    }
}

// Function to clear the visited status of each node
void ClearVisited(Graph G) {
    if (G == NULL) return;

    for (int n = 0; n < G->nodes; n++)
        G->visited[n] = 0;
}

// Depth-First Search traversal with component checking
void dfs(Graph G, int start) {
    // Argument validation
    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {
        printf("Invalid argument for DFS: Graph is NULL or start node is out of range.\n");
        return;
    }

    // Reset visitation status of all nodes
    ClearVisited(G);

    // Start DFS traversal for each unvisited node to cover disconnected components
    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) { // Unvisited node
            printf("Component starting from node %d:\n", v);
            dfs2(G, v);
        }
    }
}

// Recursive DFS helper function
void dfs2(Graph G, int v) {
    if (G == NULL) return; // Null check for safety

    // Mark node as visited
    G->visited[v] = 1;
    printf("Visited node: %d\n", v);

    // Visit all adjacent unvisited nodes
    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) { // Edge exists and node is unvisited
            dfs2(G, w);
        }
    }

    // Mark node as fully processed
    G->visited[v] = 2;
}


// Depth-First Spanning Tree (DFSS) function
void dfsst(Graph G, int start) {
    // Validate the input arguments
    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {
        printf("Invalid argument for DFS Spanning Tree.\n");
        return;
    }

    ClearVisited(G); // Clear the visited array

    // Start DFS from the specified starting node
    printf("DFS Spanning Tree starting from node %d:\n", start);
    dfsst2(G, start); // Call the recursive helper function
}

// Helper function for DFS Spanning Tree recursion
void dfsst2(Graph G, int v) {
    if (G == NULL || G->visited[v] == 1) return; // Check if the graph is valid and if the node is already visited

    G->visited[v] = 1; // Mark the current node as visited
    for (int w = 0; w < G->nodes; w++) {
        // Check if there is an edge and the adjacent node hasn't been visited
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            printf("Edge in DFS Spanning Tree: (%d, %d)\n", v, w);
            dfsst2(G, w); // Recursive call for the adjacent node
        }
    }
}

// Breadth-First Search traversal with component checking
// Breadth-First Search traversal with component checking
void bfs(Graph G, int start) {
    // Проверка на недопустимые аргументы
    if (G == NULL || start < 0 || start >= G->nodes) {
        printf("Invalid argument for BFS.\n");
        return;
    }

    // Очистка статуса посещения узлов
    ClearVisited(G);

    // Инициализация очереди для BFS
    LQueue Q = CreateQueue();

    // Запуск BFS для каждого несвязного компонента
    for (int v = 0; v < G->nodes; v++) {
        if (G->visited[v] == 0) { // Узел ещё не посещен
            printf("Component starting from node %d:\n", v);
            Enqueue(v, Q);
            G->visited[v] = 1;

            // Обход смежных узлов
            while (!IsEmptyQueue(Q)) {
                int u = FrontAndDequeue(Q);
                printf("Visited node: %d\n", u);

                // Проверка всех смежных узлов
                for (int w = 0; w < G->nodes; w++) {
                    if (G->adj[u][w] == 1 && G->visited[w] == 0) {
                        Enqueue(w, Q);
                        G->visited[w] = 1;
                    }
                }
            }
        }
    }

    // Освобождение памяти, выделенной под очередь
    MakeEmptyQueue(Q);
    RemoveQueue(&Q);
}

// Breadth-First Spanning Tree (BFSS) function
void bfsst(Graph G, int start) {

    // Check for invalid arguments

    if (G == NULL || G->nodes <= 0 || start < 0 || start >= G->nodes) {

        printf("Invalid argument for BFS Spanning Tree.\n");

        return;

    }


    // Clear the visited array

    ClearVisited(G);


    // Create a queue for BFS

    LQueue Q = CreateQueue();

    if (Q == NULL) {

        printf("Queue creation failed.\n");

        return;

    }


    // Start BFS from the specified start node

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


    // Clean up the queue

    MakeEmptyQueue(Q);

    RemoveQueue(&Q);

}
