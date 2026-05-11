#include <sys/socket.h>
#include <sys/types.h>

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);

    return 0;
}