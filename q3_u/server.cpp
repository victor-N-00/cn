#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define SERVER_PORT 8080
#define CLIENT2_PORT 9090

int main() {
    int sockfd;
    char ch;
    struct sockaddr_in server_addr{}, client1_addr{}, client2_addr{};
    socklen_t len = sizeof(client1_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    recvfrom(sockfd, &ch, sizeof(ch), 0,(struct sockaddr*)&client1_addr, &len);

    ch = ch - 1;

    client2_addr.sin_family = AF_INET;
    client2_addr.sin_port = htons(CLIENT2_PORT);
    client2_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(sockfd, &ch, sizeof(ch), 0,(struct sockaddr*)&client2_addr, sizeof(client2_addr));

    close(sockfd);
}