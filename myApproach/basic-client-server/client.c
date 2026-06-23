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
    struct addrinfo hints, *res;
    char message[] = "Hi server!";

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int GETADDRINFO = getaddrinfo(NULL, "3490", &hints, &res);
    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    int CONNECT = connect(sockfd, res->ai_addr, res->ai_addrlen);
    int SEND = send(sockfd, message, strlen(message), 0);

    if(SEND > 0){
        printf("message sent successfuly");
    }

    close(sockfd);
    free(res);
}