
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    char buffer[1024];

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(sock, (struct sockaddr *)&server, sizeof(server));

    printf("UDP Server waiting...\n");

    // Receive message from client
    recvfrom(sock, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&client, &len);

    printf("Client says: %s\n", buffer);

    // Send reply
    char reply[] = "Hello Client!";

    sendto(sock, reply, strlen(reply) + 1, 0,
           (struct sockaddr *)&client, len);

    printf("Reply sent to client.\n");

    close(sock);

    return 0;
}
