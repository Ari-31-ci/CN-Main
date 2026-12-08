
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define N 4
#define INF 999

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t addrlen = sizeof(client);

    int cost[N][N] = {
        {0, 2, 7, INF},
        {2, 0, 1, 5},
        {7, 1, 0, 2},
        {INF, 5, 2, 0}
    };

    int dist[N][N];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 5);

    printf("Server waiting...\n");

    client_fd = accept(server_fd,
                (struct sockaddr *)&client, &addrlen);

    printf("Client connected!\n");

    // Send network cost matrix
    send(client_fd, cost, sizeof(cost), 0);

    // Initialize distance vector
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            dist[i][j] = cost[i][j];

    // Bellman-Ford algorithm
    for(int k = 0; k < N; k++)
    {
        for(int i = 0; i < N; i++)
        {
            for(int j = 0; j < N; j++)
            {
                for(int v = 0; v < N; v++)
                {
                    if(cost[i][v] != INF &&
                       dist[v][j] != INF &&
                       cost[i][v] + dist[v][j] < dist[i][j])
                    {
                        dist[i][j] =
                            cost[i][v] + dist[v][j];
                    }
                }
            }
        }
    }

    // Display routing table
    printf("\nDistance Vector Routing Table\n");

    for(int i = 0; i < N; i++)
    {
        printf("\nRouter %d:\n", i);

        for(int j = 0; j < N; j++)
        {
            printf("To Router %d = %d\n", j, dist[i][j]);
        }
    }

    send(client_fd, dist, sizeof(dist), 0);

    close(client_fd);
    close(server_fd);

    return 0;
}
