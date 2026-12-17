
#include <stdio.h>

#define MAX 20

int main()
{
    int graph[MAX][MAX] = {0};
    int n, e, i, u, v;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v):\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Adjacency Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", graph[i][j]);

        printf("\n");
    }

    return 0;
}
