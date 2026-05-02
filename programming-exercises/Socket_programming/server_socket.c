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
#define EXIT_SIGNAL -1

#define PORT 8000 // recommended was above 5000
#define BUFFER_SIZE 1024

int main()
{
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    printf("%u", address.sin_port);
    int addrlen = sizeof(address);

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
    printf("Connection has been established from %s: %u\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

    // First Message from client.
    char client_message[BUFFER_SIZE];
    recv(new_connection_sock, &client_message, BUFFER_SIZE, 0);
    printf("Server of %s\n", client_message);

    while (1)
    {
        puts("Server:\n");
        int32_t buffer;
        int rand_integer = (rand() % (100 - 1 + 1)) + 1;
        valread = recv(new_connection_sock, &buffer, sizeof(buffer), 0);

        if (valread > 0)
        {
            int32_t host_int = ntohl(buffer);
            int32_t sum = host_int + rand_integer;
            printf("Received message: %d\n", host_int);
            printf("Adding %d + %d = %d\n", host_int, rand_integer, sum);
            int32_t network_sum = htonl(sum);
            send(new_connection_sock, &network_sum, sizeof(network_sum), 0);
        }
        else if (valread == 0)
        {
            printf("Client disconnected.\n");
            break;
        }
        else
        {
            fprintf(stderr, "recv failed with error: %d\n", errno);
        }
    }
    close(new_connection_sock);
    close(server_socket_fd);
    return 0;
}