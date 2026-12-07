
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999
#define N 11
#define MAX 256

char pn[] = "11010010111";

struct Packet {
    int len;
    char spread[MAX * N + 1];
};

int main()
{
    int sock;
    struct sockaddr_in server;
    struct Packet p;

    char data[MAX + 1];
    int k = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter binary data: ");
    scanf("%255s", data);

    p.len = strlen(data);

    // Validate input
    for (int i = 0; i < p.len; i++)
    {
        if (data[i] != '0' && data[i] != '1') {
            printf("Enter only binary digits!\n");
            close(sock);
            return 1;
        }
    }

    // DSSS spreading using XOR
    for (int i = 0; i < p.len; i++)
    {
        for (int j = 0; j < N; j++)
        {
            p.spread[k++] =
                ((data[i] - '0') ^ (pn[j] - '0')) + '0';
        }
    }

    p.spread[k] = '\0';

    printf("\nPN sequence: %s", pn);
    printf("\nOriginal data: %s", data);
    printf("\nSpread sequence:\n%s\n", p.spread);

    sendto(sock, &p, sizeof(p), 0,
           (struct sockaddr *)&server, sizeof(server));

    printf("\nSpread data sent to server!\n");

    close(sock);
    return 0;
}
