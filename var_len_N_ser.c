
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    char buffer[2000];
    char output[5000] = "";

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    client_fd = accept(server_fd, (struct sockaddr *)&client, &len);

    recv(client_fd, buffer, sizeof(buffer), 0);

    char ip[30];
    int n, hosts[50];

    sscanf(buffer, "%s %d", ip, &n);

    char *p = buffer;
    p = strchr(p, ' ') + 1;
    p = strchr(p, ' ') + 1;

    for (int i = 0; i < n; i++)
    {
        hosts[i] = atoi(p);
        p = strchr(p, ' ');
        if (p != NULL)
            p++;
    }

    // Sort departments by hosts in descending order
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (hosts[i] < hosts[j])
            {
                int temp = hosts[i];
                hosts[i] = hosts[j];
                hosts[j] = temp;
            }
        }
    }

    struct in_addr addr;
    inet_aton(ip, &addr);

    unsigned int current = ntohl(addr.s_addr);

    sprintf(output, "\n========== VLSM SUBNETTING ==========\n");

    for (int i = 0; i < n; i++)
    {
        int bits = 0;
        int total = 1;

        // Find required block size
        while (total < hosts[i] + 2)
        {
            total *= 2;
            bits++;
        }

        int prefix = 32 - bits;
        unsigned int network = current;
        unsigned int broadcast = network + total - 1;

        struct in_addr a;

        char net[30], first[30], last[30], bc[30], mask[30];

        a.s_addr = htonl(network);
        strcpy(net, inet_ntoa(a));

        a.s_addr = htonl(network + 1);
        strcpy(first, inet_ntoa(a));

        a.s_addr = htonl(broadcast - 1);
        strcpy(last, inet_ntoa(a));

        a.s_addr = htonl(broadcast);
        strcpy(bc, inet_ntoa(a));

        unsigned int m = (0xFFFFFFFFU << bits);
        a.s_addr = htonl(m);
        strcpy(mask, inet_ntoa(a));

        sprintf(output + strlen(output),
            "\nSubnet %d\n"
            "Required Hosts : %d\n"
            "Network ID     : %s/%d\n"
            "Subnet Mask    : %s\n"
            "First IP       : %s\n"
            "Last IP        : %s\n"
            "Broadcast IP   : %s\n"
            "Block Size     : %d\n",
            i + 1, hosts[i], net, prefix,
            mask, first, last, bc, total);

        current = broadcast + 1;
    }

    send(client_fd, output, strlen(output) + 1, 0);

    printf("%s", output);

    close(client_fd);
    close(server_fd);

    return 0;
}
