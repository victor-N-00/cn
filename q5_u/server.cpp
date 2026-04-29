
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
    struct sockaddr_in server_addr{}, client_addr{};
    socklen_t len = sizeof(client_addr);

    // Create socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    cout << "Server running...\n";

    while (true) {
        memset(buffer, 0, BUFFER_SIZE);

        // Receive vote
        recvfrom(sockfd, buffer, BUFFER_SIZE, 0,(struct sockaddr*)&client_addr, &len);

        int vote = atoi(buffer);
        string response;

        if (vote >= 1 && vote <= 3) {
            response = "Vote recorded for Candidate " + to_string(vote);
        } else {
            response = "Invalid vote";
        }

        // Send response
        sendto(sockfd, response.c_str(), response.size(), 0,(struct sockaddr*)&client_addr, len);
    }

    close(sockfd);
    return 0;
}