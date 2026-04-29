#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define SERVER_PORT 8080

int main() {
    int sockfd;
    char ch;
    struct sockaddr_in server_addr{};

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Enter character: ";
    cin >> ch;

    sendto(sockfd, &ch, sizeof(ch), 0,(struct sockaddr*)&server_addr, sizeof(server_addr));

    close(sockfd);
}