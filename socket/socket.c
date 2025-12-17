#include <stdio.h>
#include <stdlib.h>

#include<string.h>
#include<sys/socket.h>
#include<sys/types.h>
#include <arpa/inet.h>

int main (int argc ,char *argv[]){
    char *adress;
    adress = argv[1]; 
    
    int client_socket ;
    client_socket = socket(AF_INET, SOCK_STREAM,0);

    struct sockaddr_in remote_address;
    remote_address.sin_family=AF_INET;
    remote_address.sin_port=htons (80);
    inet_aton(adress,&remote_address.sin_addr);

    connect (client_socket, (struct sockaddr*) &remote_address,sizeof(remote_address));

    char request[]= "GET / HTTP/1.1\r\n\r\n";
    char res [4096];
    
    send (client_socket,request,sizeof(request),0);
    
    recv (client_socket, &res, sizeof(res),0);
    
    printf("the respose is %s\n", res);
    
    close (client_socket);
    
    return 0;
}