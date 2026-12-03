#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string>
#include<arpa/inet.h>

int main()
{
    int sockFd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockFd == -1)                
    {
        perror("socket creation failed");
        return 1;       
    }

    sockaddr_in sockAddr = {};
    sockAddr.sin_family = AF_INET;
    sockAddr.sin_port = htons(5000);
    sockAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    int reuse = 1;
    if(setsockopt(sockFd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1)
    {
        perror("SO_REUSEADDR failed");
        close(sockFd);
        return 1;
    }
    if(setsockopt(sockFd, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse)) == -1)
    {
        perror("SO_REUSEPORT failed");
        close(sockFd);
        return 1;
    }

    if(bind(sockFd, reinterpret_cast<sockaddr*>(&sockAddr), sizeof(sockAddr))== -1)
    {
        perror("bind failed");
        close(sockFd);
        return 1;       
    }

    struct ip_mreq membership = {};
    if(inet_pton(AF_INET, "239.10.10.1", &membership.imr_multiaddr) <= 0)
    {
        std::cerr << "Invalid multicast address" << std::endl;
        close(sockFd);
        return 1;
    }
    membership.imr_interface.s_addr = htonl(INADDR_LOOPBACK);

    if(setsockopt(sockFd, IPPROTO_IP, IP_ADD_MEMBERSHIP, &membership, sizeof(membership))== -1)
    {
        perror("IP_ADD_MEMBERSHIP failed");
        close(sockFd);
        return 1;       
    }

    while(true)
    {

        char buffer[1024];
        sockaddr_in serverAddr = {};
        socklen_t serverAddrLen = sizeof(serverAddr);

        ssize_t bytesReceived = recvfrom(sockFd, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&serverAddr), &serverAddrLen);
        if(bytesReceived == -1)
        {
            perror("recvfrom failed");    
            close(sockFd);
            return 1; 
        }
        
        if(bytesReceived == 0) continue;
        std::string message(buffer, bytesReceived);

        char ipAddress[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &serverAddr.sin_addr, ipAddress, sizeof(ipAddress));

        std::cout << "Received " << message << " from server: " << ipAddress << ":" << ntohs(serverAddr.sin_port) << std::endl;
    }

}