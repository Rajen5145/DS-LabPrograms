/*
 * Program 9: Graph traversal using an adjacency matrix
 *   a) Print all nodes reachable from a starting node using BFS
 *   b) Check whether the graph is connected using DFS
 * Vertices are numbered 0 to n-1.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int n = 0;

int readInt(int *x)
{
    int c;
    if (scanf("%d", x) == 1)
        return 1;
    if (feof(stdin))
        exit(0);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 0;
}

void readGraph(void)
{
    int i, j, count;

    printf("Enter number of vertices (1-%d): ", MAX);
    if (!readInt(&count) || count < 1 || count > MAX) {
        printf("Invalid number of vertices\n");
        return;
    }
    printf("Enter the %d x %d adjacency matrix (0 or 1):\n", count, count);
    for (i = 0; i < count; i++)
        for (j = 0; j < count; j++)
            if (!readInt(&adj[i][j])) {
                printf("Invalid input\n");
                n = 0;
                return;
            }
    n = count;
    printf("Graph stored\n");
}

void bfs(int start)
{
    int queue[MAX], front = 0, rear = 0;
    int i, v;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("Nodes reachable from %d (BFS order): ", start);
    while (front < rear) {
        v = queue[front++];
        printf("%d ", v);
        for (i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
    }
    printf("\n");
}

void dfs(int v)
{
    int i;
    visited[v] = 1;
    for (i = 0; i < n; i++)
        if (adj[v][i] && !visited[i])
            dfs(i);
}

void checkConnected(void)
{
    int i;

    for (i = 0; i < n; i++)
        visited[i] = 0;
    dfs(0);

    for (i = 0; i < n; i++)
        if (!visited[i]) {
            printf("Graph is NOT connected (vertex %d is unreachable from 0)\n", i);
            return;
        }
    printf("Graph is connected\n");
}

int main(void)
{
    int choice, start;

    while (1) {
        printf("\n--- GRAPH TRAVERSAL ---\n");
        printf("1. Read graph (adjacency matrix)\n2. BFS: nodes reachable from a vertex\n");
        printf("3. DFS: check if graph is connected\n4. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice)) {
            printf("Invalid input\n");
            continue;
        }

        if ((choice == 2 || choice == 3) && n == 0) {
            printf("Read the graph first\n");
            continue;
        }

        switch (choice) {
        case 1:
            readGraph();
            break;
        case 2:
            printf("Enter starting vertex (0 to %d): ", n - 1);
            if (readInt(&start) && start >= 0 && start < n)
                bfs(start);
            else
                printf("Invalid vertex\n");
            break;
        case 3:
            checkConnected();
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
