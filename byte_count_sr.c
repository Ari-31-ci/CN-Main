
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr;

    char buffer[100];
    int count;

    // Create TCP socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_sock, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    // Listen
    listen(server_sock, 5);

    printf("Server waiting for client...\n");

    // Accept
    client_sock = accept(server_sock, NULL, NULL);

    printf("Client connected!\n");

    // Receive byte count
    recv(client_sock, &count, sizeof(count), MSG_WAITALL);

    // Receive actual data
    recv(client_sock, buffer, count - 1, MSG_WAITALL);

    buffer[count - 1] = '\0';

    printf("\nReceived Frame:\n");
    printf("Byte Count: %d\n", count);
    printf("Data: %s\n", buffer);

    close(client_sock);
    close(server_sock);

    return 0;
}
