#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

void bitDestuff(char stuffed[], char data[])
{
    int i, j = 0;
    int count = 0;

    for(i = 0; stuffed[i] != '\0'; i++)
    {
        data[j++] = stuffed[i];

        if(stuffed[i] == '1')
        {
            count++;

            if(count == 5)
            {
                i++;          // skip stuffed 0
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }

    data[j] = '\0';
}

int main()
{
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrSize = sizeof(clientAddr);

    char stuffed[1024];
    char data[1024];

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serverSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if(bind(serverSocket,
            (struct sockaddr*)&serverAddr,
            sizeof(serverAddr)) < 0)
    {
        perror("Bind failed");
        return 1;
    }

    listen(serverSocket, 5);

    printf("Bit Stuffing Server waiting...\n");

    clientSocket = accept(serverSocket,
                           (struct sockaddr*)&clientAddr,
                           &addrSize);

    printf("Client connected.\n");

    recv(clientSocket, stuffed, sizeof(stuffed), 0);

    printf("\nStuffed data received: %s\n", stuffed);

    bitDestuff(stuffed, data);

    printf("Destuffed data: %s\n", data);

    close(clientSocket);
    close(serverSocket);

    return 0;
}