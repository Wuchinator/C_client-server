#include <sys/socket.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "erproc.h"

int main() {
    int server = Socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in adr = {0};
    
    adr.sin_family = AF_INET;
    adr.sin_port = htons(34543);
    socklen_t addrlen = sizeof adr;
    ssize_t nread;
    char buf[256];
    
    Bind(server, (struct sockaddr *) &adr, sizeof(adr));
    Listen(server, 5);
    int fd = Accept(server, (struct sockaddr *) &adr, &addrlen);
    nread = read(fd, buf, sizeof(buf));

    if (nread == -1 ) {
        perror("Failed to read");
        exit(EXIT_FAILURE);
    }

    if (nread == 0) {
        printf("Successfully read 0 bytes, client closed connection\n");
    }

    write(STDOUT_FILENO, buf, nread);
    write(fd, buf, nread);

    sleep(1);

    close(fd);
    close(server);

    return 0;
}