#include<iostream>
#include<cstdio>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string>

int main(){
    int sockFd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockFd == -1)
    {
        perror("socket creation failed");
        return 1;       
    }

    sockaddr_in sockAddr = {};
    sockAddr.sin_family = AF_INET;
    sockAddr.sin_port = htons(6000);    
    sockAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);  


    if(connect(sockFd, reinterpret_cast<sockaddr*>(&sockAddr), sizeof(sockAddr)) == -1)
    {
        perror("connect failed");
        close(sockFd);
        return 1;
    }

    std::cout << "Connected to server" << std::endl;
    
    std::cout << "Sending data to server..." << std::endl;
    std::string message = "BUY AAPL 100";
    
    ssize_t bytesSent = send(sockFd, message.data(), message.size(), 0);
    if(bytesSent == -1)
    {
        perror("send failed");
        close(sockFd);
        return 1;
    }
    
    std::cout << "Sent" << bytesSent << " bytes to server" << std::endl;

    char buffer[1024] = {};

    ssize_t bytesReceived = recv(sockFd, buffer, sizeof(buffer), 0);
    if(bytesReceived == -1)
    {
        perror("recv failed");
        close(sockFd);
        return 1;
    }

    if(bytesReceived == 0)
    {
        std::cout << "Server closed the connection" << std::endl;
        close(sockFd);
        return 1;
    }
    
    std::string ack(buffer, bytesReceived);
    std::cout << "Received acknowledgment from server: " << ack << std::endl;


    std::cin.get();

    close(sockFd);
    return 0;
}