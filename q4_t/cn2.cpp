#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

struct Data {
    int a;
    int b;
    char op;
};

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    Data d;

    cout << "Enter first number: ";
    cin >> d.a;
    cout << "Enter second number: ";
    cin >> d.b;
    cout << "Enter operator: ";
    cin >> d.op;

    send(sock, &d, sizeof(d), 0);

    int result;
    read(sock, &result, sizeof(result));

    cout << "Result = " << result << endl;

    close(sock);
    return 0;
}