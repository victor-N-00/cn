#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr{};
    char buffer[BUFFER_SIZE] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    int address;
    cout << "Enter address: ";
    cin >> address;

    string msg = to_string(address);
    send(sock, msg.c_str(), msg.size(), 0);

    read(sock, buffer, BUFFER_SIZE);
    cout << "Response: " << buffer << endl;

    close(sock);
    return 0;
}