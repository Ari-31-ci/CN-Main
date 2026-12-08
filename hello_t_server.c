#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr;
    char buffer[1024] = {0};

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket failed");
        exit(1);
    }

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    bind(server_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    // 4. Listen for client
    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    // 5. Accept client connection
    client_fd = accept(server_fd, NULL, NULL);

    // 6. Receive message
    recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    printf("Message from client: %s\n", buffer);

    // 7. Close sockets
    close(client_fd);
    close(server_fd);

    return 0;
}


