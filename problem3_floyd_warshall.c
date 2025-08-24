// problem3_floyd_warshall_fixed.c
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 10
#define INF 99999

void printMatrix(int **m, int V, const char *title) {
    printf("%s\n", title);
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (m[i][j] == INF) printf("%7s", "INF");
            else printf("%7d", m[i][j]);
        }
        printf("\n");
    }
}

void floydWarshall(int **graph, int V) {
    // allocate dist
    int **dist = (int**)malloc(V * sizeof(int*));
    if (!dist) { perror("malloc"); return; }
    for (int i = 0; i < V; ++i) {
        dist[i] = (int*)malloc(V * sizeof(int));
        if (!dist[i]) { perror("malloc"); for (int r = 0; r < i; ++r) free(dist[r]); free(dist); return; }
    }

    // initialize (force diag 0)
    for (int i = 0; i < V; ++i)
        for (int j = 0; j < V; ++j)
            dist[i][j] = (i == j) ? 0 : graph[i][j];

    // Floyd-Warshall with INF checks
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < V; ++j) {
                if (dist[k][j] == INF) continue;
                int via = dist[i][k] + dist[k][j];
                if (via < dist[i][j]) dist[i][j] = via;
            }
        }
    }

    printMatrix(dist, V, "All-pairs shortest distances (INF = unreachable):");

    // negative cycle detection (optional)
    for (int i = 0; i < V; ++i) {
        if (dist[i][i] < 0) {
            printf("\nWarning: negative-weight cycle detected (dist[%d][%d] = %d)\n", i, i, dist[i][i]);
            break;
        }
    }

    for (int i = 0; i < V; ++i) free(dist[i]);
    free(dist);
}

int main(void) {
    int V;
    printf("Enter number of vertices (max %d): ", MAX_V);
    if (scanf("%d", &V) != 1) { fprintf(stderr, "Bad input\n"); return 1; }
    if (V <= 0 || V > MAX_V) { fprintf(stderr, "Invalid V\n"); return 1; }

    // allocate graph
    int **graph = (int**)malloc(V * sizeof(int*));
    if (!graph) { perror("malloc"); return 1; }
    for (int i = 0; i < V; ++i) {
        graph[i] = (int*)malloc(V * sizeof(int));
        if (!graph[i]) { perror("malloc"); for (int r = 0; r < i; ++r) free(graph[r]); free(graph); return 1; }
    }

    printf("Enter adjacency matrix (%d x %d).\n", V, V);
    printf("Use -1 (or any negative number) to indicate NO EDGE. Diagonal will be set to 0.\n");

    for (int i = 0; i < V; ++i) {
        printf("Row %d: ", i+1);
        for (int j = 0; j < V; ++j) {
            int w;
            if (scanf("%d", &w) != 1) { fprintf(stderr, "Bad matrix input\n"); 
                for (int r = 0; r < V; ++r) free(graph[r]); free(graph); return 1; }
            if (i == j) graph[i][j] = 0;
            else graph[i][j] = (w < 0) ? INF : w;  // convert -1 to INF automatically
        }
    }

    printMatrix(graph, V, "\nInput graph (INF means no direct edge):\n");
    printf("\nRunning Floyd–Warshall...\n\n");
    floydWarshall(graph, V);

    for (int i = 0; i < V; ++i) free(graph[i]);
    free(graph);
    return 0;
}
