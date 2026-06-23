#define _POSIX_C_SOURCE 200112L
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netdb.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<unistd.h>

int main(){
    struct addrinfo hints, *res, *p;
    int status;
    char hostname[100];
    size_t size = sizeof(hostname);
    char RECVBUFFER[100];
    socklen_t addr_size;
    struct sockaddr_storage their_addr;
    
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    //int GETHOSTNAME = gethostname(&hostname, size);
    int GETADDRINFO = getaddrinfo(NULL, "3490", &hints, &res);
    if (GETADDRINFO != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(GETADDRINFO));
        return 2;
    }

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd == -1) {
        fprintf(stderr, "SOCKFD\n");
        return 2;
    }

    int BIND = bind(sockfd, res->ai_addr, res->ai_addrlen);
    if (BIND == -1) {
        fprintf(stderr, "BIND\n");
        return 2;
    }

    int LISTEN = listen(sockfd, 5);
    if (LISTEN == -1) {
        fprintf(stderr, "LISTEN\n");
        return 2;
    }

    printf("Waiting for connection...\n");

    addr_size = sizeof(their_addr);
    int new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &addr_size);
    if (new_fd == -1) {
        fprintf(stderr, "ACCEPT\n");
        return 2;
    }

    printf("Server is listening: ");

    int RECV = recv(new_fd, RECVBUFFER, sizeof(RECVBUFFER) - 1, 0);
    if (RECV == -1) {
        fprintf(stderr, "RECV");
        return 2;
    }

    if (RECV > 0) {
        RECVBUFFER[RECV] = '\0';
        printf("Received: %s\n", RECVBUFFER);
    }

    
    
    close(new_fd);
    close(sockfd);
    freeaddrinfo(res);
    return 0;
}