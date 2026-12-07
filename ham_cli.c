#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock, m, r = 0, total, error;
    char data[100], h[100];
    struct sockaddr_in addr;

    // Read data
    printf("Enter data bits: ");
    scanf("%s", data);

    m = strlen(data); //Number of original data bits

    // Calculate parity bits
    while ((1 << r) < (m + r + 1))
        r++;

    total = m + r; //Total bits after adding parity

    // Initialize array
    for (int i = 1; i <= total; i++)
        h[i] = '0';

        //i = hamming pos
        //j= original data pos

    // Insert original data bits into non-parity positions
    int j = 0;

    for (int i = total; i >= 1; i--)
    {
        if ((i & (i - 1)) != 0)
            h[i] = data[j++];
    }

    // Calculate parity bits
    for (int p = 0; p < r; p++)
    {
        int pp = 1 << p, count = 0;

        for (int i = 1; i <= total; i++)
        {
            if ((i & pp) && i != pp && h[i] == '1')
                count++;
        }

        h[pp] = (count % 2) ? '1' : '0';
    }

    // Display parity bits
for (int p = 0; p < r; p++)
{
    int pp = 1 << p;
    printf("P%d = %c\n", pp, h[pp]);
}

// Display position and value
printf("\nPosition: ");
for (int i = total; i >= 1; i--)
    printf("%2d ", i);

printf("\nValue:    ");
for (int i = total; i >= 1; i--)
    printf("%2c ", h[i]);

printf("\n");

// Display Hamming code
printf("\nHamming Code: ");
for (int i = total; i >= 1; i--)
    printf("%c", h[i]);

printf("\n");

    printf("Hamming Code: ");
    for (int i = total; i >= 1; i--)
        printf("%c", h[i]);

    // Introduce error
    printf("\nEnter error position (0 for none): ");
    scanf("%d", &error);

    if (error >= 1 && error <= total)
        h[error] = (h[error] == '0') ? '1' : '0';

printf("Code sent to server: ");
for (int i = total; i >= 1; i--)
    printf("%c", h[i]);
printf("\n");

    // Socket creation
    sock = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&addr, sizeof(addr));

    // Send data
    send(sock, &total, sizeof(total), 0);
    send(sock, h + 1, total, 0);

    printf("\nCode sent successfully.\n");

    close(sock);
    return 0;
}
