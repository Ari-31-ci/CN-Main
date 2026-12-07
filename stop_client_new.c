
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    float tp, tt;
    int packets;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket error");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    if (connect(sock,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection error");
        exit(1);
    }

    printf("propagation time: ");
    scanf("%f", &tp);

    printf("transmission time: ");
    scanf("%f", &tt);

    printf("number of packets: ");
    scanf("%d", &packets);

    // Send number of packets to server
    send(sock, &packets, sizeof(packets), 0);

    // Calculate RTT
    float rtt = 2 * (tp + tt);

    float current_time = 1;

    printf("\nSTOP AND WAIT - NO ARQ\n");
    printf("================================\n");

    printf("tp = %.2f ms\n", tp);
    printf("tt = %.2f ms\n", tt);
    printf("rtt = 2 * (tp + tt)\n");
    printf("rtt = %.2f ms\n", rtt);

    for (int i = 1; i <= packets; i++)
    {
        int packet = i;
        int ack;

        printf("\nPacket %d\n", i);

        printf("  Sending packet %d at %.2f ms\n",
               packet, current_time);

        // Send one packet
        if (send(sock, &packet, sizeof(packet), 0) <= 0)
        {
            perror("Send error");
            break;
        }

        // Wait for ACK
        if (recv(sock, &ack, sizeof(ack), MSG_WAITALL) <= 0)
        {
            perror("ACK receive error");
            break;
        }

        current_time += rtt;

        printf("  ACK %d received at %.2f ms\n",
               ack, current_time);

        printf("  Packet time = %.2f ms\n", rtt);
    }

    printf("\n================================\n");
    printf("             RESULT\n");
    printf("================================\n");

    printf("number of packets: %d\n", packets);
    printf("RTT: %.2f ms\n", rtt);
    printf("start time: 1 ms\n");
    printf("final time: %.2f ms\n", current_time);
    printf("total time: %.2f ms\n", current_time - 1);

    close(sock);

    return 0;
}
