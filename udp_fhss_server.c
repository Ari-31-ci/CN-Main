
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999

typedef struct {
    int seq;
    int frequency;
    char data[4];
} Packet;

int main()
{
    int sock;
    struct sockaddr_in server, client;
    Packet p;
    socklen_t len = sizeof(client);

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(sock, (struct sockaddr*)&server, sizeof(server));

    printf("FHSS Server waiting...\n");

    // Receive packets
    while(1)
    {
        recvfrom(sock, &p, sizeof(p), 0,
                 (struct sockaddr*)&client, &len);

        if(p.seq == -1)
        {
            printf("\nTransmission completed!\n");
            break;
        }

        printf("\nPacket: %d\n", p.seq + 1);
        printf("Frequency: %d Hz\n", p.frequency);
        printf("Data: %s\n", p.data);
        printf("-------------------\n");
    }

    close(sock);

    return 0;
}
