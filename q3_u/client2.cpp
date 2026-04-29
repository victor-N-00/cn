#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define CLIENT2_PORT 9090

int main() {
    int sockfd;
    char ch;
    struct sockaddr_in client_addr{}, server_addr{};
    socklen_t len = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(CLIENT2_PORT);

    bind(sockfd, (struct sockaddr*)&client_addr, sizeof(client_addr));

    recvfrom(sockfd, &ch, sizeof(ch), 0,(struct sockaddr*)&server_addr, &len);

    cout << "Received character: " << ch << endl;

    close(sockfd);
}