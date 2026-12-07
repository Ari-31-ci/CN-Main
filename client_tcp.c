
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

    // 1. Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket failed");
        exit(1);
    }

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to server
    connect(sock, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    // 4. Send message
    char message[] = "Hello";

    send(sock, message, strlen(message), 0);

    printf("Message sent to server: %s\n", message);

    // 5. Close socket
    close(sock);

    return 0;
}
