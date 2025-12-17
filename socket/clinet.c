#include <stdio.h>
#include <stdlib.h>

#include <sys/types.h>
#include<sys/socket.h>
#include <netinet/in.h>

#include<unistd.h>

uint16_t compute_checksum(const char *data, int length);

int main () {
    //create socket TCP 
    int network_socket ;

    network_socket= socket(AF_INET, SOCK_STREAM, 0);

    // address for socket
    struct sockaddr_in server_address;
    server_address.sin_family= AF_INET;
    server_address.sin_port =htons (9002);
    server_address.sin_addr.s_addr=INADDR_ANY;

    int connection_status = connect(network_socket, (struct sockaddr *) &server_address,sizeof (server_address));

    ///check connection
    if (connection_status== -1) {
        printf("there is error in connection'\n\n");
    }

    char server_response [256];

    uint16_t resp = compute_checksum(server_response, 256);
    
    recv(network_socket, &resp,sizeof(resp),0);

    //print out data
    printf("the server sent data : %s\n", server_response);
     
    //We close the Server Here
    close (network_socket);

    return 0;
}

#include <stdint.h>

uint16_t compute_checksum(const char *data, int length) {
    uint32_t sum = 0;
    
    // Sum 16-bit words
    for (int i = 0; i < length; i += 2) {
        uint16_t word = (data[i] << 8);
        if (i + 1 < length) {
            word |= (data[i + 1] & 0xFF);
        }
        sum += word;
    }
    
    // Add carry bits
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return ~sum & 0xFFFF;
}