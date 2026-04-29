    #include <iostream>
    #include <cstring>
    #include <arpa/inet.h>
    #include <unistd.h>

    using namespace std;

    #define PORT 8080
    #define BUFFER_SIZE 1024

    int main() {
        int sockfd;
        char buffer[BUFFER_SIZE];
        struct sockaddr_in server_addr{};
        socklen_t len = sizeof(server_addr);

        // Create socket
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        int vote;
        cout << "Enter your vote (1-3): ";
        cin >> vote;

        string msg = to_string(vote);

        // Send vote
        sendto(sockfd, msg.c_str(), msg.size(),0,(struct sockaddr*)&server_addr,sizeof(server_addr));

        // Receive response
        memset(buffer, 0, BUFFER_SIZE);
        recvfrom(sockfd, buffer, BUFFER_SIZE, 0,(struct sockaddr*)&server_addr,&len);

        cout << "Server: " << buffer << endl;

        close(sockfd);
        return 0;
    }