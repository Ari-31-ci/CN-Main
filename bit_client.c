#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

void bitStuff(char data[], char stuffed[])
{
    int i, j = 0;
    int count = 0;

    for(i = 0; data[i] != '\0'; i++)
    {
        stuffed[j++] = data[i];

        if(data[i] == '1')
        {
            count++;

            if(count == 5)
            {
                stuffed[j++] = '0';
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }

    stuffed[j] = '\0';
}

int main()
{
    int clientSocket;
    struct sockaddr_in serverAddr;

    char data[1024];
    char stuffed[2048];

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(clientSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(clientSocket,
               (struct sockaddr*)&serverAddr,
               sizeof(serverAddr)) < 0)
    {
        perror("Connection failed");
        return 1;
    }

    printf("Connected to server.\n");

    printf("Enter binary data: ");
    scanf("%s", data);

    bitStuff(data, stuffed);

    printf("\nOriginal data: %s\n", data);
    printf("Stuffed data : %s\n", stuffed);

    send(clientSocket,
         stuffed,
         strlen(stuffed) + 1,
         0);

    printf("Data sent to server.\n");

    close(clientSocket);

    return 0;
}