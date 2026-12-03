#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string>
#include<thread>

void HandleClient(int clientFd)
{

    std::cout<< "Receiving data from client..." << std::endl;
    char buffer[1024] = {};
    ssize_t bytesReceived = recv(clientFd, buffer, sizeof(buffer), 0);
    if(bytesReceived == -1)
    {
        perror("recv failed");
        close(clientFd);
        return;
    }

    if(bytesReceived == 0)
    {
        std::cout << "Receive failed: Client closed the connection" << std::endl;
        close(clientFd);
        return;
    }

    std::string message(buffer, bytesReceived);

    std::cout << "Received message: " << message << std::endl;

    std::string ack = "ORDER_ACCEPTED";
    ssize_t bytesSent = send(clientFd, ack.data(), ack.size(), 0);
    if(bytesSent == -1)
    {
        perror("send failed");  
        close(clientFd);
        return;
    }   

    std::cout << "Sent acknowledgment to client: " << ack << std::endl;
    close(clientFd);
}

int main()
{
    int sockFd= socket(AF_INET, SOCK_STREAM, 0);
    if(sockFd == -1)
    {
        perror("socket creation failed");
        return 1;       
    }

    sockaddr_in sockAddr = {};
    sockAddr.sin_family = AF_INET;
    sockAddr.sin_port = htons(6000);
    sockAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if(bind(sockFd, reinterpret_cast<sockaddr*>(&sockAddr), sizeof(sockAddr))== -1)
    {
        perror("bind failed");
        close(sockFd);
        return 1;       
    }
    
    int result = listen(sockFd, 5);
    if (result == -1)
    {
        perror("listen failed");
        close(sockFd);
        return 1;
    }

    while(true)
    {
        std::cout << "Waiting for client..." << std::endl;

        sockaddr_in clientAddr = {};
        socklen_t clientLen = sizeof(clientAddr);
        int clientFd = accept(sockFd, reinterpret_cast<sockaddr *>(&clientAddr), &clientLen);

        if (clientFd == -1) continue;

        std::cout << "Client connected FD: " << clientFd << std::endl;
        std::cout << "Client port:" << ntohs(clientAddr.sin_port) << std::endl;

        std::thread worker(HandleClient, clientFd);
        worker.detach();
    }

    close(sockFd);
    return 0;
}