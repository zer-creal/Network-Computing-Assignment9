#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define ICMP_DATA_SIZE 32

typedef struct {
    unsigned char type;
    unsigned char code;
    unsigned short checksum;
    unsigned short id;
    unsigned short sequence;
    unsigned long timestamp;
    unsigned char data[ICMP_DATA_SIZE];
} ICMP_PACKET;

unsigned short checksum(unsigned short* buffer, int length) {
    unsigned long sum = 0;
    while (length > 1) {
        sum += *buffer++;
        length -= 2;
    }
    if (length == 1) sum += *(unsigned char*)buffer;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    return (unsigned short)(~sum);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s -c <ip> [count]   (client mode)\n", argv[0]);
        printf("       %s -s                (server mode)\n", argv[0]);
        return 1;
    }

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    if (strcmp(argv[1], "-s") == 0) {
        SOCKET sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
        if (sock == INVALID_SOCKET) {
            printf("socket failed: %d\n", WSAGetLastError());
            return 1;
        }

        printf("Server started, waiting...\n");

        while (1) {
            char buf[1024];
            struct sockaddr_in client;
            int len = sizeof(client);

            int r = recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr*)&client, &len);
            if (r == SOCKET_ERROR) continue;

            int ip_len = (buf[0] & 0x0F) * 4;
            ICMP_PACKET* icmp = (ICMP_PACKET*)(buf + ip_len);

            if (icmp->type == ICMP_ECHO_REQUEST) {
                char ip[INET_ADDRSTRLEN];
                InetNtopA(AF_INET, &client.sin_addr, ip, INET_ADDRSTRLEN);
                printf("Request from %s\n", ip);

                icmp->type = ICMP_ECHO_REPLY;
                icmp->checksum = 0;
                icmp->checksum = checksum((unsigned short*)icmp, sizeof(ICMP_PACKET));

                sendto(sock, (char*)icmp, r - ip_len, 0, (struct sockaddr*)&client, len);
            }
        }
    }
    else if (strcmp(argv[1], "-c") == 0) {
        if (argc < 3) {
            printf("Need IP address or domain name\n");
            return 1;
        }

        char* target = argv[2];
        int count = (argc > 3) ? atoi(argv[3]) : 4;

        SOCKET sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
        if (sock == INVALID_SOCKET) {
            printf("socket failed: %d\n", WSAGetLastError());
            return 1;
        }

        int timeout = 1000;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

        struct sockaddr_in dest;
        memset(&dest, 0, sizeof(dest));
        dest.sin_family = AF_INET;

        if (InetPtonA(AF_INET, target, &dest.sin_addr) != 1) {
            struct addrinfo hints, *res;
            memset(&hints, 0, sizeof(hints));
            hints.ai_family = AF_INET;
            hints.ai_socktype = SOCK_STREAM;

            if (getaddrinfo(target, NULL, &hints, &res) != 0) {
                printf("Invalid IP address or domain name\n");
                return 1;
            }

            dest.sin_addr = ((struct sockaddr_in*)res->ai_addr)->sin_addr;
            freeaddrinfo(res);
        }

        char target_ip[INET_ADDRSTRLEN];
        InetNtopA(AF_INET, &dest.sin_addr, target_ip, INET_ADDRSTRLEN);

        unsigned short pid = (unsigned short)GetCurrentProcessId();

        printf("Pinging %s [%s] with %d bytes:\n\n", target, target_ip, ICMP_DATA_SIZE);

        int sent = 0, recv = 0;

        for (int i = 0; i < count; i++) {
            ICMP_PACKET pkt;
            pkt.type = ICMP_ECHO_REQUEST;
            pkt.code = 0;
            pkt.id = htons(pid);
            pkt.sequence = htons(i + 1);
            pkt.timestamp = htonl(GetTickCount());
            pkt.checksum = 0;
            memset(pkt.data, 'A', ICMP_DATA_SIZE);
            pkt.checksum = checksum((unsigned short*)&pkt, sizeof(pkt));

            unsigned long t1 = GetTickCount();
            sendto(sock, (char*)&pkt, sizeof(pkt), 0, (struct sockaddr*)&dest, sizeof(dest));
            sent++;

            char buf[1024];
            struct sockaddr_in from;
            int fromlen = sizeof(from);

            int r = recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr*)&from, &fromlen);
            unsigned long t2 = GetTickCount();

            if (r != SOCKET_ERROR) {
                int ip_len = (buf[0] & 0x0F) * 4;
                ICMP_PACKET* reply = (ICMP_PACKET*)(buf + ip_len);

                if (reply->type == ICMP_ECHO_REPLY && ntohs(reply->id) == pid) {
                    char ip[INET_ADDRSTRLEN];
                    InetNtopA(AF_INET, &from.sin_addr, ip, INET_ADDRSTRLEN);
                    printf("Reply from %s: time=%lums\n", ip, t2 - t1);
                    recv++;
                }
            } else {
                printf("Request timed out\n");
            }
        }

        printf("\n--- %s ping statistics ---\n", target);
        printf("%d sent, %d received, %d%% lost\n", sent, recv, (sent - recv) * 100 / sent);
    }

    WSACleanup();
    return 0;
}