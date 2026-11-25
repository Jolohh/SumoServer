#include "setupUdpSocket.hpp"
#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int setupUdpSocket(struct sockaddr_in* broadcastAddr) {
    // UDP ソケットの作成とブロードキャスト先の設定
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0)
    {
        perror("socket");
        return -1;
    }
    int broadcastEnable = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &broadcastEnable, sizeof(broadcastEnable)) < 0)
    {
        perror("setsockopt (SO_BROADCAST)");
        close(sock);
        return -1;
    }

    std::memset(broadcastAddr, 0, sizeof(*broadcastAddr));
    broadcastAddr->sin_family = AF_INET;
    broadcastAddr->sin_port = htons(5000); // 送信先ポート
    if (inet_pton(AF_INET, "255.255.255.255", &broadcastAddr->sin_addr) != 1)
    {
        std::cerr << "inet_pton failed for broadcast address" << std::endl;
        close(sock);
        return -1;
    }

    return sock;
}