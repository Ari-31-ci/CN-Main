#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999

int freq[8] = {200,300,400,500,600,700,800,900};

typedef struct {
    int seq;
    int frequency;
    char data[4];
} Packet;

int main()
{
    char bits[100], spread[300] = "";
    char *code[] = {"100","010","001"};
    int count = 0;

    printf("Enter binary string: ");
    scanf("%99s", bits);

    // Spreading
    for(int i = 0; bits[i]; i++)
    {
        if(bits[i] == '1')
        {
            strcat(spread, code[count % 3]);
            count++;
        }
        else
            strcat(spread, "000");
    }

    printf("Spread data: %s\n", spread);

    // UDP socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in server = {0};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Packet creation and transmission
    int total = strlen(spread) / 3;

    for(int i = 0; i < total; i++)
    {
        Packet p;

        p.seq = i;

        strncpy(p.data, spread + i*3, 3);
        p.data[3] = '\0';

        int index = 0;

        for(int j = 0; j < 3; j++)
            index = index * 2 + (p.data[j] - '0');

        p.frequency = freq[index];

        sendto(sock, &p, sizeof(p), 0,
               (struct sockaddr*)&server, sizeof(server));

        printf("Packet %d | Frequency: %d | Data: %s\n",
               i+1, p.frequency, p.data);

        usleep(500000);
    }

    Packet end = {-1, 0, ""};

    sendto(sock, &end, sizeof(end), 0,
           (struct sockaddr*)&server, sizeof(server));

    close(sock);

    return 0;
}
