#include <sys/socket.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "erproc.h"
#include <arpa/inet.h>

int Socket(int domain, int types, int protocol) {
    int res = socket(domain, types, protocol);
    if (res == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    return res;
}


void Bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    int res = bind(sockfd, addr, addrlen);
    if (res == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
}


void Listen(int sockfd, int backlog) {
    int res = listen(sockfd, backlog);
    if (res == -1) {
        perror("failed to listen");
        exit(EXIT_FAILURE);
    }
}

int Accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen) {
    int res = accept(sockfd, addr, addrlen);
    if (res == -1) {
        perror("Failed to accept");
        exit(EXIT_FAILURE);
    }

    return res;
}

void Connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    int res = connect(sockfd, addr, addrlen);
    if (res == -1) {
        perror("Failed to connect");
        exit(EXIT_FAILURE);
    }
}

void Inet_pton(int af, const char *src , void *dst) {
    int res = inet_pton(af, src, dst);
    if (res == 0) {
        printf("inet_pton failed: src does not contain a char string representing a valid network addr in the spec addr family\n");
        exit(EXIT_FAILURE);
    } 
    
    if (res == -1) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }
}