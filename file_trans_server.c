
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define SIZE 1024

int recv_all(int sock, void *data, int size)
{
    int total = 0, n;

    while (total < size)
    {
        n = recv(sock, (char *)data + total,
                 size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    char filename[256];
    char buffer[SIZE];
    int n;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    // Listen
    listen(server_fd, 5);

    printf("Server waiting for client...\n");

    // Accept
    client_fd = accept(server_fd,
                       (struct sockaddr *)&client_addr,
                       &addr_len);

    // Receive filename
    if (!recv_all(client_fd, filename, sizeof(filename)))
    {
        printf("Filename reception failed\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    filename[255] = '\0';

    printf("Receiving file: %s\n", filename);

    // Open destination file
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL)
    {
        perror("File creation failed");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // Receive file contents
    while ((n = recv(client_fd, buffer, SIZE, 0)) > 0)
    {
        fwrite(buffer, 1, n, fp);
    }

    fclose(fp);

    printf("File received successfully!\n");

    close(client_fd);
    close(server_fd);

    return 0;
}
