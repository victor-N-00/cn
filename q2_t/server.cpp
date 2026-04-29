#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <cstring>
#include <sys/wait.h>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address{};
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);

    while (true) {
        client_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);

        if (fork() == 0) {
            close(server_fd);

            memset(buffer, 0, BUFFER_SIZE);
            read(client_socket, buffer, BUFFER_SIZE);

            int fd = open(buffer, O_RDONLY);

            if (fd < 0) {
                strcpy(buffer, "ERROR: File not found");
                write(client_socket, buffer, strlen(buffer));
            } else {
                while (true) {
                    int bytes = read(fd, buffer, BUFFER_SIZE);
                    if (bytes <= 0) break;
                    write(client_socket, buffer, bytes);
                }
                close(fd);
            }

            close(client_socket);
            exit(0);
        }

        close(client_socket);
        while (waitpid(-1, NULL, WNOHANG) > 0);
    }

    return 0;
}z