
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define N 4

int main()
{
    int sock;
    struct sockaddr_in server;

    int cost[N][N];
    int dist[N][N];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server,
            sizeof(server));

    printf("Connected to server!\n");

    // Receive network cost matrix
    recv(sock, cost, sizeof(cost), MSG_WAITALL);

    printf("\nNetwork Cost Matrix:\n");

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
            printf("%5d", cost[i][j]);

        printf("\n");
    }

    // Receive shortest distance matrix
    recv(sock, dist, sizeof(dist), MSG_WAITALL);

    printf("\nFinal Distance Vector Routing Table:\n");

    for(int i = 0; i < N; i++)
    {
        printf("\nRouter %d:\n", i);

        for(int j = 0; j < N; j++)
        {
            printf("Destination %d : Cost %d\n",
                   j, dist[i][j]);
        }
    }

    close(sock);

    return 0;
}
