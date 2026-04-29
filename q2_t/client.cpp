#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <cstring>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in server_addr{};
    char buffer[BUFFER_SIZE];
    string filename;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    cout << "Enter filename: ";
    cin >> filename;

    write(sock, filename.c_str(), filename.length());

    string newfile = "received_" + filename;
    int fd = creat(newfile.c_str(), 0644);

    int bytes;
    while ((bytes = read(sock, buffer, BUFFER_SIZE)) > 0) {
        if (strncmp(buffer, "ERROR", 5) == 0) {
            cout << buffer << endl;
            break;
        }
        write(fd, buffer, bytes);
    }

    close(fd);
    close(sock);

    return 0;
}