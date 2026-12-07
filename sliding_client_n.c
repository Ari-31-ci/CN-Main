#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define TOTAL 11
#define WINDOW 8

int main() {
    int sock;
    struct sockaddr_in server;

    int base = 0;
    int next = 0;
    int ack;

    int O = 0;
    int A = 0;
    int t = 1;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("\nConnected to Server!\n\n");

    printf("  T\tO\tA\n");
    printf("---------------------\n");

    while (base < TOTAL) {

        // Send frames within window
        while (next < base + WINDOW && next < TOTAL) {

            send(sock, &next, sizeof(next), 0);

            O++;

            printf(" t%d\t%d\t%d\n", t++, O, A);

            next++;
        }

        // Receive ACK
        recv(sock, &ack, sizeof(ack), MSG_WAITALL);

        printf("\nACK received for Frame %d\n", ack);

        O--;
        A++;
        base++;

        printf(" t%d\t%d\t%d\n", t++, O, A);

        printf("---------------------\n");
    }

    printf("\nAll frames transmitted successfully!\n");

    close(sock);

    return 0;
}
