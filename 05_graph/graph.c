#include <stdio.h>
#include <stdlib.h>
#include "err.h"
#include "graph.h"
#include "lqueue.h"

#define MAX_NODES 100  // Максимальное количество узлов

struct GraphRecord {
    int adj[MAX_NODES][MAX_NODES];  // Матрица смежности
    int visited[MAX_NODES];         // Массив посещений
    int nodes;                      // Количество узлов
};

// Создание графа
Graph CreateGraph(int NodesCount) {
    if (NodesCount > MAX_NODES || NodesCount <= 0) {
        Error("Invalid node count! Must be between 1 and MAX_NODES.");
    }

    Graph G = malloc(sizeof(struct GraphRecord));
    if (G == NULL) {
        Error("Out of space!");
    }

    G->nodes = NodesCount;

    // Инициализация матрицы смежности и массива посещений
    for (int i = 0; i < NodesCount; i++) {
        for (int j = 0; j < NodesCount; j++) {
            G->adj[i][j] = 0;
        }
        G->visited[i] = 0;
    }

    return G;
}

// Освобождение памяти графа
void DisposeGraph(Graph G) {
    free(G);
}

// Построение матрицы смежности
void buildadjm(Graph G) {
    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++) {
            printf("Enter 1 if there is an edge from %d to %d, otherwise enter 0: ", i, j);
            scanf("%d", &(G->adj[i][j]));
        }
    }
}

// Вывод матрицы смежности
void printadjm(Graph G) {
    int i, j;
    for (i = 0; i < G->nodes; i++) {
        for (j = 0; j < G->nodes; j++) {
            printf(" %d", G->adj[i][j]);
        }
        putchar('\n');
    }
}

// Очистка массива посещений
void ClearVisited(Graph G) {
    for (int n = 0; n < G->nodes; n++) {
        G->visited[n] = 0;
    }
}

// Рекурсивная функция для DFS
void dfs2(Graph G, int v) {
    if (v < 0 || v >= G->nodes) {
        printf("Error: Node index %d is out of bounds.\n", v);
        return;
    }

    printf("Node opened: %d\n", v);
    G->visited[v] = 1;  // Пометить узел как посещенный

    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            printf("Edge: (%d, %d)\n", v, w);  // Ребро остовного дерева
            dfs2(G, w);
        }
    }
}

// Обход DFS для всех компонент связности с проверкой на корректность аргументов
void dfs(Graph G) {
    if (G == NULL) {
        printf("Error: Graph is NULL.\n");
        return;
    }
    if (G->nodes <= 0 || G->nodes > MAX_NODES) {
        printf("Error: Invalid number of nodes in the graph.\n");
        return;
    }

    // Проверка значений на главной диагонали
    for (int i = 0; i < G->nodes; i++) {
        if (G->adj[i][i] != 0) {
            printf("Error: Self-loops are not allowed.\n");
            return;
        }
    }

    // Проверка значений вне главной диагонали
    for (int i = 0; i < G->nodes; i++) {
        for (int j = 0; j < G->nodes; j++) {
            if (G->adj[i][j] < 0 || G->adj[i][j] > 1) {
                printf("Error: Invalid adjacency matrix values.\n");
                return;
            }
        }
    }

    ClearVisited(G);
    printf("DFS traversal:\n");

    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("Component starting at node: %d\n", i);
            dfs2(G, i);
        }
    }
}

// Обход BFS для всех компонент связности с проверкой на корректность аргументов
void bfs(Graph G) {
    if (G == NULL || G->nodes <= 0 || G->nodes > MAX_NODES) {
        printf("Error: Invalid graph or number of nodes.\n");
        return;
    }

    ClearVisited(G);
    printf("BFS traversal:\n");

    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("Component starting at node: %d\n", i);
            
            LQueue Q = CreateQueue();
            Enqueue(i, Q);
            G->visited[i] = 1;

            while (!IsEmptyQueue(Q)) {
                int v = FrontAndDequeue(Q);
                printf("Node opened: %d\n", v);

                for (int w = 0; w < G->nodes; w++) {
                    if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                        printf("Edge: (%d, %d)\n", v, w);  // Ребро остовного дерева
                        G->visited[w] = 1;
                        Enqueue(w, Q);
                    }
                }
            }

            RemoveQueue(&Q);
        }
    }
}

// DFS Spanning Tree для всех компонент связности
void dfsst(Graph G) {
    if (G == NULL || G->nodes <= 0 || G->nodes > MAX_NODES) {
        printf("Error: Invalid graph or number of nodes.\n");
        return;
    }

    ClearVisited(G);
    printf("DFS Spanning tree edges:\n");

    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("Component starting at node: %d\n", i);
            dfs2(G, i);
        }
    }
}

// BFS Spanning Tree для всех компонент связности
void bfsst(Graph G) {
    if (G == NULL || G->nodes <= 0 || G->nodes > MAX_NODES) {
        printf("Error: Invalid graph or number of nodes.\n");
        return;
    }

    ClearVisited(G);
    printf("BFS Spanning tree edges:\n");

    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("Component starting at node: %d\n", i);
            
            LQueue Q = CreateQueue();
            Enqueue(i, Q);
            G->visited[i] = 1;

            while (!IsEmptyQueue(Q)) {
                int v = FrontAndDequeue(Q);

                for (int w = 0; w < G->nodes; w++) {
                    if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                        printf("Edge: (%d, %d)\n", v, w);  // Ребро остовного дерева
                        G->visited[w] = 1;
                        Enqueue(w, Q);
                    }
                }
            }

            RemoveQueue(&Q);
        }
    }
}
