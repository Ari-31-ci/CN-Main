#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int s, c, total, r = 0, error = 0;
    char h[100];
    struct sockaddr_in addr, client;
    socklen_t len = sizeof(client);

    // Socket creation
    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind, Listen, Accept
    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 5);

    printf("Waiting for client...\n");

    c = accept(s, (struct sockaddr *)&client, &len);

    // Receive data
    recv(c, &total, sizeof(total), MSG_WAITALL);
    recv(c, h + 1, total, MSG_WAITALL);

    h[total + 1] = '\0';

    printf("Received code: ");
    for (int i = total; i >= 1; i--)
        printf("%c", h[i]);

/*
printf("\nReceived Hamming Code: ");

for (int i = total; i >= 1; i--)
    printf("%c", h[i]);

printf("\n");

printf("\nPosition: ");
for (int i = total; i >= 1; i--)
    printf("%2d ", i);

printf("\nValue:    ");
for (int i = total; i >= 1; i--)
    printf("%2c ", h[i]);

printf("\n");
*/
    // Calculate parity bits
    while ((1 << r) < total + 1)
        r++;

    // Check parity bits
    for (int p = 0; p < r; p++)
    {
        int pp = 1 << p, count = 0;

        for (int i = 1; i <= total; i++)
        {
            if ((i & pp) && h[i] == '1')
                count++;
        }

        if (count % 2 != 0)
            error += pp;
    }

    // Detect and correct
    if (error == 0)
        printf("\nNo error detected.\n");
    else
    {
        printf("\nError at position: %d\n", error);

        h[error] = (h[error] == '0') ? '1' : '0';

        printf("Corrected code: ");
        for (int i = total; i >= 1; i--)
            printf("%c", h[i]);
    }

    printf("\n");

    close(c);
    close(s);

    return 0;
}
