
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define TOTAL 11

int main() {
    int s, ns;
    struct sockaddr_in server;
    int frame, ack;

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));
    listen(s, 5);

    printf("Server waiting for client...\n");

    ns = accept(s, NULL, NULL);
    printf("Client connected!\n\n");

    for (int i = 0; i < TOTAL; i++) {
        recv(ns, &frame, sizeof(frame), MSG_WAITALL);

        printf("Received Frame: %d\n", frame);

        ack = frame;
        send(ns, &ack, sizeof(ack), 0);

        printf("ACK sent: %d\n", ack);
    }

    close(ns);
    close(s);

    return 0;
}
