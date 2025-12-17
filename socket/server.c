#include <stdio.h>
#include<stdlib.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>

int main () {
    char server_massage[256];

    //create server socket
    int server_socket;
    server_socket = socket (AF_INET,SOCK_STREAM,0);

    //DEFINE SERVER ADDRESS
    struct sockaddr_in server_address ;
    server_address.sin_family=AF_INET;
    server_address.sin_port=htons(9002);
    server_address.sin_addr.s_addr=INADDR_ANY;
  
    //LINK SOCKET TO OUR IP AND PORT
    bind(server_socket,(struct sockaddr *) &server_address, sizeof (server_address));

    //listen to connetion

    listen(server_socket, 256);

    int client_SOCKET;
    client_SOCKET = accept(server_socket,NULL, NULL);
    send (client_SOCKET,server_massage, sizeof (server_massage),0);

    close (server_socket);


    return 0;
}