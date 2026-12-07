
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>

int main()
{
    int sock;
    unsigned char buffer[65536];

    struct sockaddr saddr;
    socklen_t saddr_len = sizeof(saddr);

    // Create raw socket
    sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    printf("Packet analyser started...\n");
    printf("Capturing packets. Press Ctrl+C to stop.\n");

    while(1)
    {
        int packet_size = recvfrom(sock, buffer,
                          sizeof(buffer), 0,
                          &saddr, &saddr_len);

        if(packet_size < 0)
        {
            perror("Receive failed");
            continue;
        }

        printf("\n========== PACKET ANALYSIS ==========\n");

        // 1. ETHERNET HEADER

        struct ethhdr *eth = (struct ethhdr *)buffer;

        printf("\n--- ETHERNET HEADER ---\n");

        printf("Source MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
            eth->h_source[0], eth->h_source[1],
            eth->h_source[2], eth->h_source[3],
            eth->h_source[4], eth->h_source[5]);

        printf("Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
            eth->h_dest[0], eth->h_dest[1],
            eth->h_dest[2], eth->h_dest[3],
            eth->h_dest[4], eth->h_dest[5]);

        printf("Ethernet Type: 0x%04X\n",
            ntohs(eth->h_proto));

        // Check IPv4

        if(ntohs(eth->h_proto) != ETH_P_IP)
            continue;

        // 2. IP HEADER

        struct iphdr *ip =
            (struct iphdr *)(buffer + sizeof(struct ethhdr));

        int ip_len = ip->ihl * 4;

        printf("\n--- IP HEADER ---\n");

        printf("Version: %d\n", ip->version);
        printf("Header Length: %d bytes\n", ip_len);
        printf("TTL: %d\n", ip->ttl);

        struct in_addr src, dest;

        src.s_addr = ip->saddr;
        dest.s_addr = ip->daddr;

        printf("Source IP: %s\n", inet_ntoa(src));
        printf("Destination IP: %s\n", inet_ntoa(dest));

        printf("Protocol: %d\n", ip->protocol);

        // Transport layer header position

        unsigned char *transport =
            buffer + sizeof(struct ethhdr) + ip_len;

        // 3. TCP HEADER

        if(ip->protocol == IPPROTO_TCP)
        {
            struct tcphdr *tcp =
                (struct tcphdr *)transport;

            printf("\n--- TCP HEADER ---\n");

            printf("Source Port: %d\n",
                ntohs(tcp->source));

            printf("Destination Port: %d\n",
                ntohs(tcp->dest));

            printf("Sequence Number: %u\n",
                ntohl(tcp->seq));

            printf("Acknowledgment Number: %u\n",
                ntohl(tcp->ack_seq));

            printf("TCP Header Length: %d bytes\n",
                tcp->doff * 4);
        }

        // 4. UDP HEADER

        else if(ip->protocol == IPPROTO_UDP)
        {
            struct udphdr *udp =
                (struct udphdr *)transport;

            printf("\n--- UDP HEADER ---\n");

            printf("Source Port: %d\n",
                ntohs(udp->source));

            printf("Destination Port: %d\n",
                ntohs(udp->dest));

            printf("UDP Length: %d bytes\n",
                ntohs(udp->len));
        }
    }

    close(sock);

    return 0;
}
