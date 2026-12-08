
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    char ip[50];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    printf("Enter Network IP: ");
    scanf("%49s", ip);

    printf("Enter number of subnets: ");
    scanf("%d", &n);

    send(sock, ip, sizeof(ip), 0);
    send(sock, &n, sizeof(n), 0);

    printf("\nData sent to server successfully!\n");

    close(sock);

    return 0;
}
