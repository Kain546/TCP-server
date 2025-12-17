#include <stdio.h>
#include <stdlib.h>

#include<string.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<unistd.h>
#include <netinet/in.h>

int main () {
     FILE *fh = fopen("index.html", "r");

     char response_DATA[1024];
     fgets(response_DATA, 1024, fh);
    char http_HEADER[4096]= "HTTP/1.1200 ok\n\n";
    strcat (http_HEADER, response_DATA);

    //create SOCKET
    int server_socket;
    server_socket= socket(AF_INET, SOCK_STREAM,0);

    struct sockaddr_in server_address;
    server_address.sin_family=AF_INET;
    server_address.sin_port = htons (8001);
    server_address.sin_addr.s_addr= INADDR_ANY;

bind (server_socket, (struct sockaddr *) &server_address, sizeof (server_address));

listen ( server_socket,256);

int client_socket ;
while (1){
    client_socket = accept(server_socket,NULL , NULL);
    send ( client_socket,
     http_HEADER, sizeof (http_HEADER),0);
     close (client_socket);
}
     fclose(fh);

    return 0;
}