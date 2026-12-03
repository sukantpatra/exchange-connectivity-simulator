#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string>
#include<thread>
#include<chrono>
#include<cstdint>
#include<arpa/inet.h>

int main()
{
    int sockFd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockFd == -1)                
    {
        perror("socket creation failed");
        return 1;       
    }

    sockaddr_in destSockAddr = {};
    destSockAddr.sin_family = AF_INET;
    destSockAddr.sin_port = htons(5000);
    if(inet_pton(AF_INET, "239.10.10.1", &destSockAddr.sin_addr) <= 0)
    {
        std::cerr << "Invalid multicast address or address family" << std::endl;
        close(sockFd);
        return 1;
    }

    in_addr interfaceAddr = {};
    interfaceAddr.s_addr = htonl(INADDR_LOOPBACK);
    if(setsockopt(sockFd, IPPROTO_IP, IP_MULTICAST_IF, &interfaceAddr, sizeof(interfaceAddr)) == -1)
    {
        perror("IP_MULTICAST_IF failed");
        close(sockFd);
        return 1;
    }

    unsigned char loop = 1;
    if(setsockopt(sockFd, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, sizeof(loop)) == -1)
    {
        perror("IP_MULTICAST_LOOP failed");
        close(sockFd);
        return 1;
    }

    unsigned char ttl = 0;
    if(setsockopt(sockFd, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) == -1)
    {
        perror("IP_MULTICAST_TTL failed");
        close(sockFd);
        return 1;
    }

    uint64_t messageCount = 1; 

    while(true)
    {
        std::string message = std::to_string(messageCount) + " AAPL 150.25";
        ssize_t bytesSent = sendto(sockFd, message.data(), message.size(), 0, reinterpret_cast<sockaddr*>(&destSockAddr), sizeof(destSockAddr));
        if(bytesSent == -1)
        {
            perror("sendto failed");
            close(sockFd);
            return 1;
        }
        std::cout << "Sent: " << bytesSent << " bytes to client: " << message << std::endl;
        ++messageCount;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

}
