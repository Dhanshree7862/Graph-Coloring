#include <stdio.h>
#include <stdbool.h>

#define V 5

bool isSafe(int v, int graph[V][V], int color[], int c) {
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return false;
    }
    return true;
}

bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    int c;
    if (v == V)
        return true;

    for (c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c;
            if (graphColoringUtil(graph, m, color, v + 1))
                return true;
            color[v] = 0;
        }
    }
    return false;
}

void graphColoring(int graph[V][V], int m) {
    int color[V];
    int i;
    for (i = 0; i < V; i++)
        color[i] = 0;

    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("No solution exists using %d colors.\n", m);
        return;
    }

    printf("Color assigned to each vertex:\n");
    for (i = 0; i < V; i++)
        printf("Vertex %d --> Color %d\n", i + 1, color[i]);
}

int main() {
    int graph1[V][V] = {
        {0, 1, 1, 0, 1},
        {1, 0, 1, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 0, 1, 0, 1},
        {1, 0, 0, 1, 0}
    };

    int graph2[V][V] = {
        {0, 1, 1, 1, 1},
        {1, 0, 1, 1, 1},
        {1, 1, 0, 1, 1},
        {1, 1, 1, 0, 1},
        {1, 1, 1, 1, 0}
    };

    printf("Graph 1 Coloring (using 3 colors):\n");
    graphColoring(graph1, 3);

    printf("\n-----------------------------\n");

    printf("Graph 2 Coloring (using 5 colors):\n");
    graphColoring(graph2, 5);

    return 0;
}

