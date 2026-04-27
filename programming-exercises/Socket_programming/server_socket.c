#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h> // close() function
#include <stdlib.h> // exit() funcction
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/types.h>

#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define USER_INPUT_ERROR -1
#define BACKLOG 5

#define PORT 8000 // recommended was above 5000
#define BUFFER_SIZE 1024

int main()
{
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    int addrlen = sizeof(address);
    int rand_integer = (rand() % (100 - 1 + 1)) + 1;

    char buffer[BUFFER_SIZE] = {0};
    int valread;
    int new_connection_sock; // for the accepted connection
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == SOCKET_ERROR)
    {
        fprintf(stderr, "Socket creation failed: %d\n", errno);
        exit(EXIT_FAILURE);
    }
    printf("Server Socket created successfully!\n");

    int opt = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt)) < 0)
    {
        perror("setsockopt failed");
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }

    if (bind(server_socket_fd, (const struct sockaddr*)&address, addrlen) == SOCKET_ERROR)
    {
        fprintf(stderr, "bind failed with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }
    if (listen(server_socket_fd, BACKLOG) == -1)
    {
        fprintf(stderr, "Listen failed with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server listening at port %d...\n", PORT);
    if ((new_connection_sock = accept(server_socket_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) == INVALID_SOCKET)
    {
        fprintf(stderr, "Failed to accept connection with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }
    printf("Connection has been established from %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

    valread = recv(new_connection_sock, buffer, BUFFER_SIZE - 1, 0);

    if (valread > 0) {
        buffer[valread] = '\0'; 
        printf("Received message: %s\n", buffer);

        send(new_connection_sock, buffer, strlen(buffer), 0);
        printf("Echoed back: %s\n", buffer);
    } else if (valread == 0) {
        printf("Client disconnected.\n");
    } else
    {
        fprintf(stderr, "recv failed with error: %d\n", errno);
    }

    close(server_socket_fd);
    close(new_connection_sock);
    return 0;
}