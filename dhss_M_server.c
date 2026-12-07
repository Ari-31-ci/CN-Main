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
int main(){
    int sock;
    struct sockaddr_in server, client;
    struct Packet p;
    socklen_t clen = sizeof(client);
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock<0){
        perror("Socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    char original[Max+1];

    bind(sock, (struct sockaddr*)&server, sizeof(server));
    printf("dss waiting");

    recvfrom(sock, &p, sizeof(p), 0, (struct sockaddr *)&client, &clen);
    printf("received:"p.spread);
    int k=0;

    for(int i=0; i<p.len; i++){
        char bit = p.spread[k]-'0';
        for(int j=0; j<N; j++){
            int decoded = ((p.spread[i]-'0')^(pn[j]-'0'));
            if(j == 0){
                bit = decoded;
            }
            else if(decoded != bit){
                printf("invalid spread");
                close(sock);
                return 1;
            }
            k++;
        }
        original[i] = bit+ '0';
    }
    original[p.len] = '\0';
    printf("decoded message: %s\n", original);
    close(sock);
    return 0;

}