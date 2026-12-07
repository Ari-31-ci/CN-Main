
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr;
    socklen_t addr_size = sizeof(server_addr);

    int packets;
    int packet;
    int ack;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock < 0)
    {
        perror("Socket error");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        exit(1);
    }

    listen(server_sock, 5);

    printf("Server waiting for client...\n");

    client_sock = accept(server_sock,
                         (struct sockaddr *)&server_addr,
                         &addr_size);

    if (client_sock < 0)
    {
        perror("Accept error");
        exit(1);
    }

    printf("Client connected!\n");

    // Receive number of packets
    if (recv(client_sock, &packets,
             sizeof(packets), MSG_WAITALL) <= 0)
    {
        perror("Receive error");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    for (int i = 1; i <= packets; i++)
    {
        // Receive one packet
        if (recv(client_sock, &packet,
                 sizeof(packet), MSG_WAITALL) <= 0)
        {
            perror("Packet receive error");
            break;
        }

        printf("\nReceived packet: %d\n", packet);

        // Send ACK
        ack = packet;

        send(client_sock, &ack, sizeof(ack), 0);

        printf("ACK %d sent\n", ack);
    }

    close(client_sock);
    close(server_sock);

    return 0;
}
