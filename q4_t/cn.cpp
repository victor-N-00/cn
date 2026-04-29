#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main(){
	int server_fd,new_socket;
	struct sockaddr_in address;
	socklen_t addrlen=sizeof(address);

	server_fd=socket(AF_INET,SOCK_STREAM,0);

	address.sin_family =AF_INET;
	address.sin_addr.s_addr =INADDR_ANY;
	address.sin_port=htons(8080);

	bind(server_fd,(struct sockaddr*)&address,sizeof(address));
	listen(server_fd,3);

	new_socket=accept(server_fd,(struct sockaddr*)&address,&addrlen);

	int a,b;
	char op;
	
	read(new_socket,&a,sizeof(a));
	read(new_socket,&b,sizeof(b));
	read(new_socket,&op,sizeof(op));
	
	int result=0;

	if(op=='+') result=a+b;
	else if(op=='-') result=a-b;
	else if(op=='*') result=a*b;
	else if(op == '/') result = b != 0 ? a / b : 0;

	send(new_socket,&result,sizeof(result),0);
	close(new_socket);
    close(server_fd);
	return 0;
}
