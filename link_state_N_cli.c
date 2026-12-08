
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

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    struct Request req;
    struct Response res;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("Connected to server!\n");

    // Enter number of routers
    printf("Enter number of routers: ");
    scanf("%d", &req.n);

    if (req.n < 1 || req.n > MAX)
    {
        printf("Invalid number of routers\n");
        close(sock);
        return 1;
    }

    // Enter cost matrix
    printf("Enter cost matrix (0 for no edge):\n");

    for (int i = 0; i < req.n; i++)
    {
        for (int j = 0; j < req.n; j++)
        {
            scanf("%d", &req.cost[i][j]);

            if (i != j && req.cost[i][j] == 0)
                req.cost[i][j] = INF;
        }
    }

    // Enter source router
    printf("Enter source router (0 to %d): ", req.n - 1);
    scanf("%d", &req.src);

    if (req.src < 0 || req.src >= req.n)
    {
        printf("Invalid source router\n");
        close(sock);
        return 1;
    }

    // Send network details
    if (!send_all(sock, &req, sizeof(req)))
    {
        printf("Sending failed\n");
        close(sock);
        return 1;
    }

    // Receive shortest path results
    if (!recv_all(sock, &res, sizeof(res)))
    {
        printf("Receiving failed\n");
        close(sock);
        return 1;
    }

    // Display results
    printf("\nShortest Path Routing Table\n");
    printf("Destination\tCost\tPath\n");

    for (int i = 0; i < req.n; i++)
    {
        if (i == req.src)
            continue;

        printf("%d\t\t", i);

        if (res.dist[i] == INF)
        {
            printf("INF\tNo path\n");
            continue;
        }

        printf("%d\t", res.dist[i]);

        int path[MAX], k = 0, x = i;

        while (x != req.src && k < MAX)
        {
            path[k++] = x;
            x = res.parent[x];
        }

        printf("%d", req.src);

        for (int j = k - 1; j >= 0; j--)
            printf(" -> %d", path[j]);

        printf("\n");
    }

    close(sock);

    return 0;
}
