
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    char data[100];
    int count;

    // Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    connect(sock, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    printf("Enter data: ");
    scanf("%99s", data);

    // Calculate byte count
    count = strlen(data) + 1;

    // Send byte count
    send(sock, &count, sizeof(count), 0);

    // Send actual data
    send(sock, data, strlen(data), 0);

    printf("\nFrame sent successfully!\n");
    printf("Byte Count: %d\n", count);
    printf("Data: %s\n", data);

    close(sock);

    return 0;
}
