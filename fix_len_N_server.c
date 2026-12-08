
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
    socklen_t addr_len = sizeof(client);

    char ip[50];
    int n;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));

    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    client_fd = accept(server_fd,
                (struct sockaddr *)&client, &addr_len);

    recv(client_fd, ip, sizeof(ip), 0);
    recv(client_fd, &n, sizeof(n), 0);

    printf("\nNetwork IP: %s", ip);
    printf("\nNumber of subnets: %d\n", n);

    struct in_addr addr;
    inet_pton(AF_INET, ip, &addr);

    unsigned int network = ntohl(addr.s_addr);

    int bits = 0;
    while ((1 << bits) < n)
        bits++;

    int prefix = 24 + bits;

    if (prefix > 30)
    {
        printf("Too many subnets for this network.\n");
        close(client_fd);
        close(server_fd);
        return 0;
    }

    int host_bits = 32 - prefix;

    unsigned int subnet_size = 1U << host_bits;
    unsigned int mask = 0xFFFFFFFF << host_bits;

    struct in_addr temp;

    printf("\n========== FIXED LENGTH SUBNETTING ==========\n");

    printf("Subnet Mask: ");
    temp.s_addr = htonl(mask);
    printf("%s\n", inet_ntoa(temp));

    printf("Prefix: /%d\n", prefix);
    printf("Usable hosts per subnet: %u\n", subnet_size - 2);

    for (int i = 0; i < n; i++)
    {
        unsigned int subnet = network + i * subnet_size;

        unsigned int first = subnet + 1;
        unsigned int last = subnet + subnet_size - 2;
        unsigned int broadcast = subnet + subnet_size - 1;

        printf("\nSubnet %d\n", i + 1);

        temp.s_addr = htonl(subnet);
        printf("Subnet Address : %s\n", inet_ntoa(temp));

        temp.s_addr = htonl(first);
        printf("First IP       : %s\n", inet_ntoa(temp));

        temp.s_addr = htonl(last);
        printf("Last IP        : %s\n", inet_ntoa(temp));

        temp.s_addr = htonl(broadcast);
        printf("Broadcast IP   : %s\n", inet_ntoa(temp));
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
