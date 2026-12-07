#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9999
#define N    8              // number of packets/frequencies we handle
#define END  -1

int freqBands[8]   = {200,300,400,500,600,700,800,900};
int hopSequence[8] = {0,4,2,7,1,5,3,6};

typedef struct {
    int  seqNo;
    int  frequency;
    char data[4];   // 3 bits + '\0'
} Packet;

#endif