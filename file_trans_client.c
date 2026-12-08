
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define SIZE 1024

int send_all(int sock, void *data, int size)
{
    int total = 0, n;

    while (total < size)
    {
        n = send(sock, (char *)data + total,
                 size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    char filepath[512];
    char filename[256];
    char buffer[SIZE];
    int n;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("Connected to server!\n");

    // Enter complete file path
    printf("Enter file path: ");
    scanf("%511s", filepath);

    // Open original file
    FILE *fp = fopen(filepath, "rb");

    if (fp == NULL)
    {
        perror("File not found");
        close(sock);
        return 1;
    }

    // Extract filename from path
    char *base = strrchr(filepath, '/');
    base = (base == NULL) ? filepath : base + 1;

    if (strlen(base) >= sizeof(filename))
    {
        printf("Filename too long\n");
        fclose(fp);
        close(sock);
        return 1;
    }

    memset(filename, 0, sizeof(filename));
    strcpy(filename, base);

    // Send filename
    if (!send_all(sock, filename, sizeof(filename)))
    {
        printf("Filename sending failed\n");
        fclose(fp);
        close(sock);
        return 1;
    }

    // Read and send file data
    while ((n = fread(buffer, 1, SIZE, fp)) > 0)
    {
        if (!send_all(sock, buffer, n))
        {
            printf("File sending failed\n");
            fclose(fp);
            close(sock);
            return 1;
        }
    }

    if (ferror(fp))
    {
        printf("File reading failed\n");
        fclose(fp);
        close(sock);
        return 1;
    }

    fclose(fp);

    // Inform server that sending is complete
    shutdown(sock, SHUT_WR);

    printf("File sent successfully!\n");

    close(sock);

    return 0;
}
