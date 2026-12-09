#include <stdio.h>
#include <stdlib.h>

int i, j, u, v, ru, rv, n, ne = 1;
int min, mincost = 0, cost[9][9], parent[9];

int find(int u) {
    while (parent[u]) {
        u = parent[u];
    }
    return u;
}

void uni(int ru, int rv) {
    parent[rv] = ru;
}

int main(void) {
    printf("\nEnter the no of vertices: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n >= 9) {
        printf("Invalid number of vertices (must be 1 to 8).\n");
        return 1;
    }

    printf("\nEnter the cost adjacency matrix:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0) {
                cost[i][j] = 999; 
            }
        }
    }

    printf("The edges of the minimum cost spanning tree are\n");
    while (ne < n) {
        min = 999;
        u = 0;
        v = 0;

        for (i = 1; i <= n; i++) {
            for (j = 1; j <= n; j++) {
                if (cost[i][j] < min) {
                    min = cost[i][j];
                    u = i;
                    v = j;
                }
            }
        }

        if (u == 0 || v == 0 || min == 999) {
            printf("Graph is disconnected; spanning tree is incomplete.\n");
            break;
        }

        ru = find(u);
        rv = find(v);

        if (ru != rv) {
            uni(ru, rv);
            printf("%d edge (%d,%d)=%d\n", ne++, u, v, min);
            mincost += min;
        }

        cost[u][v] = cost[v][u] = 999;
    }

    printf("\n\tMinimum cost=%d\n", mincost);
    return 0;
}

