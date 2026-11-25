#ifndef SETUP_UDP_SOCKET_HPP
#define SETUP_UDP_SOCKET_HPP

#include <netinet/in.h>

// UDPソケットをセットアップし、ソケットディスクリプタを返す
// エラーの場合は -1 を返す
int setupUdpSocket(struct sockaddr_in* broadcastAddr);

#endif // SETUP_UDP_SOCKET_HPP