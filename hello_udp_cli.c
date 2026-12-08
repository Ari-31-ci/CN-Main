#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    char message[] = "Hello Server!";
    char buffer[1024];

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message to server
    sendto(sock, message, strlen(message) + 1, 0,
           (struct sockaddr *)&server, len);

    printf("Message sent to server.\n");

    // Receive reply
    recvfrom(sock, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&server, &len);

    printf("Server says: %s\n", buffer);

    close(sock);

    return 0;
}

