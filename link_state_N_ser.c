
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 10
#define INF 9999

struct Request
{
    int n, src;
    int cost[MAX][MAX];
};

struct Response
{
    int dist[MAX];
    int parent[MAX];
};

// Receive complete data
int recv_all(int sock, void *data, int size)
{
    int total = 0, n;

    while (total < size)
    {
        n = recv(sock, (char *)data + total,
                 size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

// Send complete data
int send_all(int sock, void *data, int size)
{
    int total = 0, n;

    while (total < size)
    {
        n = send(sock, (char *)data + total,
                 size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    struct Request req;
    struct Response res;

    int visited[MAX] = {0};
    int u, min;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    // Listen
    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    // Accept
    client_fd = accept(server_fd,
                       (struct sockaddr *)&client_addr,
                       &len);

    // Receive network details
    if (!recv_all(client_fd, &req, sizeof(req)))
    {
        printf("Receiving failed\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    int n = req.n;
    int src = req.src;

    printf("Network received successfully!\n");
    printf("Running Dijkstra's algorithm...\n");

    // Initialize distances
    for (int i = 0; i < n; i++)
    {
        res.dist[i] = req.cost[src][i];
        res.parent[i] = src;
    }

    res.dist[src] = 0;
    visited[src] = 1;

    // Dijkstra's algorithm
    for (int count = 1; count < n; count++)
    {
        min = INF;
        u = -1;

        // Find minimum distance router
        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && res.dist[i] < min)
            {
                min = res.dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Update neighbouring routers
        for (int v = 0; v < n; v++)
        {
            if (!visited[v] &&
                req.cost[u][v] != INF &&
                res.dist[u] + req.cost[u][v] < res.dist[v])
            {
                res.dist[v] = res.dist[u] + req.cost[u][v];
                res.parent[v] = u;
            }
        }
    }

    // Send result to client
    send_all(client_fd, &res, sizeof(res));

    printf("Shortest paths calculated and sent!\n");

    close(client_fd);
    close(server_fd);

    return 0;
}
