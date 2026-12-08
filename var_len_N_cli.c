
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server;

    char ip[30];
    char buffer[2000];
    char result[5000];

    int n, hosts[50];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Enter Network IP: ");
    scanf("%s", ip);

    printf("Enter number of departments: ");
    scanf("%d", &n);

    sprintf(buffer, "%s %d", ip, n);

    for (int i = 0; i < n; i++)
    {
        printf("Enter hosts for department %d: ", i + 1);
        scanf("%d", &hosts[i]);

        char temp[30];
        sprintf(temp, " %d", hosts[i]);
        strcat(buffer, temp);
    }

    send(sock, buffer, strlen(buffer) + 1, 0);

    recv(sock, result, sizeof(result), 0);

    printf("\n%s\n", result);

    close(sock);

    return 0;
}
