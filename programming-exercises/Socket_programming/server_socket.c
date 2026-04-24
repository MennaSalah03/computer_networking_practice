#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h> // close() function
#include <stdlib.h> // exit() funcction
#include <string.h>
#include <netinet/in.h>

int main()
{
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    int listen(int server_socket_fd, int backlog);
    int accept(int server_socket_fd, struct sockaddr *addr, socklen_t *addrlen);
    int bind(int client_socket_fd, const struct sockaddr *addr, socklen_t addrlen);

    int rand_integer = (rand() % (100 - 1 + 1)) + 1;

    int close(server_socket_fd);
}