#include <sys/socket.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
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


int main() {
    int server = Socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in adr = {0};
    
    adr.sin_family = AF_INET;
    adr.sin_port = htons(34543);
    
    Bind(server, (struct sockaddr *)
    &adr, sizeof(adr));
    
    Listen(server, 5);
    
    socklen_t addrlen = sizeof adr;
    int fd = Accept(server, (struct sockaddr *) &adr, &addrlen);


    return 0;
}