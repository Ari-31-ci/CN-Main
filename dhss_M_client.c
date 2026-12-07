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
    char spread[MAX*N +1];
};
int main()
{
    int sock;
    struct sockaddr_in server_addr;
    struct Packet p;
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if(sock<0){
        perror("Socket");
        exit(1);
    }

    char data[Max+1];
    int k=0;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter binary data: ");
    scanf("%255s", data);

    p.len = strlen(data);

    for(int i=0; i< p.len; i++){
        if(data[i]!=0 && data[i]!=1){
            printf("enter correct data");
            close(sock);
            return 1;
        }
    }

    for(int i=0; i<p.len; i++) //for data
    {
        for(int j=0; j<N; j++)// for 11010010111
        {
            p.spread[k++] = 
            ((data[i]-'0')^ (pn[j]-'0')) + '0';
        }
    }
    p.spread[k] = '\0';
    printf("Pn seq:%s", pn);
    printf("Orginal data:%s", data);
    printf("spread data: %s", p.spread);
    sendto(sock, &p, sizeof(p), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    close(sock);
    return 0;
}

p.len = strlen(data);
for(in i=0; i<p.len; i++){
    for(int j=0; j<N;j++){
        p.spread[k++]=
        ((data[i]-'0')^ (pn[j]-'0'))+'0';
    }
}
p.spread[k]='\0';
