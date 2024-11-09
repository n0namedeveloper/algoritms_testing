#include <stdio.h>
#include "err.h"
#include "graph.h"
#include "lqueue.h"

struct GraphRecord
{
      int adj[max][max];
      int visited[max];
      int nodes;
};

Graph CreateGraph(int NodesCount)
{
      Graph G;

      G = malloc(sizeof(struct GraphRecord));
      if(G == NULL) Error( "Out of space!!!" );

      G->nodes = NodesCount;

      return G;
}


void DisposeGraph(Graph G)
{
     free(G);
}


/* a function to build adjacency matrix of a graph */
void buildadjm(Graph G)
   {
     int i,j;
     for(i=0;i<G->nodes;i++)
         for(j=0;j<G->nodes;j++)
          {
           printf("enter 1 if there is an edge from %d to %d, otherwise enter 0 \n", i,j);
           scanf("%d",&(G->adj[i][j]));
           }
      }

void printadjm(Graph G)
{
     int i,j;
     for(i=0;i<G->nodes;i++)
     {
         for(j=0;j<G->nodes;j++)
          printf(" %d",G->adj[i][j]);
         putchar('\n');
     }
}

void ClearVisited(Graph G)
{
     int n;
     for(n=0; n<G->nodes; n++)
         G->visited[n] = 0;
}

// 3 stavy - 0 (not found), 1 (opened), 2 (closed)
void dfs(Graph G, int v0)
{
    ClearVisited(G);
    printf("Component of connected nodes:\n");
    dfs2(G, v0);

    // Pre každý uzol, ak nebol navštívený, zavoláme dfs2
    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("Component of connected nodes:\n");
            dfs2(G, i);
        }
    }
}

void dfs2(Graph G, int v)
{
    G->visited[v] = 1; // Označte uzol ako navštívený
    printf("The node opened: %d\n", v);

    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            dfs2(G, w);
        }
    }
    G->visited[v] = 2; // Označte uzol ako uzavretý
}

void dfsst(Graph G, int v0)
{
    ClearVisited(G);
    printf("Spanning tree edges:\n");
    dfsst2(G, v0);

    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            dfsst2(G, i);
        }
    }
}

void dfsst2(Graph G, int v)
{
    G->visited[v] = 1;

    for (int w = 0; w < G->nodes; w++) {
        if (G->adj[v][w] == 1 && G->visited[w] == 0) {
            printf("Edge: %d - %d\n", v, w); // Vypíšte hranu
            dfsst2(G, w);
        }
    }
}

void bfs(Graph G, int v0)
{
    ClearVisited(G);
    printf("BFS traversal:\n");

    LQueue Q = CreateQueue(); // Predpokladáme, že máme implementovanú frontu
    Enqueue(Q, v0);
    G->visited[v0] = 1;

    while (!IsEmpty(Q)) {
        int v = Dequeue(Q);
        printf("The node opened: %d\n", v);

        for (int w = 0; w < G->nodes; w++) {
            if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                Enqueue(Q, w);
                G->visited[w] = 1;
            }
        }
    }

    // Rovnako ako pri DFS, pre každú komponentu
    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("BFS traversal for component starting at node %d:\n", i);
            bfs(G, i); // Znovu zavoláme bfs pre nevisitované uzly
        }
    }
}

void bfsst(Graph G, int v0)
{
    ClearVisited(G);
    printf("Spanning tree edges (BFS):\n");

    LQueue Q = CreateQueue(); // Predpokladáme, že máme implementovanú frontu
    Enqueue(Q, v0);
    G->visited[v0] = 1;

    while (!IsEmpty(Q)) {
        int v = Dequeue(Q);

        for (int w = 0; w < G->nodes; w++) {
            if (G->adj[v][w] == 1 && G->visited[w] == 0) {
                printf("Edge: %d - %d\n", v, w); // Vypíšte hranu
                Enqueue(Q, w);
                G->visited[w] = 1;
            }
        }
    }

    // Rovnako ako pri DFS, pre každú komponentu
    for (int i = 0; i < G->nodes; i++) {
        if (G->visited[i] == 0) {
            printf("BFS spanning tree for component starting at node %d:\n", i);
            bfsst(G, i); // Znovu zavoláme bfsst pre nevisitované uzly
        }
    }
}
