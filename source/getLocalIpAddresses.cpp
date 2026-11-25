#include "getLocalIpAddresses.hpp"
#include <ifaddrs.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstdio>

std::vector<std::string> getLocalIpAddresses() {
    // ネットワークインターフェースからIPv4アドレスを取得
    struct ifaddrs *ifaddr, *ifa;
    std::vector<std::string> ip_addresses;
    if (getifaddrs(&ifaddr) == -1)
    {
        perror("getifaddrs");
        return ip_addresses;
    }
    for (ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next)
    {
        if (ifa->ifa_addr == nullptr)
            continue;
        if (ifa->ifa_addr->sa_family == AF_INET)
        { // IPv4 のみ
            char addr[INET_ADDRSTRLEN];
            void *in_addr = &((struct sockaddr_in *)ifa->ifa_addr)->sin_addr;
            inet_ntop(AF_INET, in_addr, addr, INET_ADDRSTRLEN);
            ip_addresses.push_back(std::string(addr));
        }
    }
    freeifaddrs(ifaddr);

    return ip_addresses;
}