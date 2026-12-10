#include <stdio.h>

#define MAX 20

int adj[MAX][MAX], visited[MAX], n;

void createGraph() {
    int i, j;
    printf("Cities: ");
    scanf("%d", &n);
    printf("Adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);
}

void DFS(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i])
            DFS(i);
    }
}

int main() {
    int choice, start, i;
    do {
        printf("\n1.Create 2.DFS 3.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                printf("Start city: ");
                scanf("%d", &start);
                for (i = 0; i < n; i++) visited[i] = 0;
                DFS(start);
                printf("\n");
                break;
            case 3:
                printf("Exit\n");
                break;
            default:
                printf("Invalid\n");
        }
    } while (choice != 3);
    return 0;
}