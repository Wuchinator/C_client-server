#include "erproc.h"
#include <sys/socket.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>


int main() {
    int fd = Socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in adr = {0};
    adr.sin_famile = AF_INET;
    adr.sin_port = htons(34543);

    Connect(fd, (struct sockaddr *) &adr, sizeof(adr));

    return 0;
}

