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
#define BACKLOG 5 // max. simultaneous messages to send
#define EXIT_SIGNAL -1
#define SERVER_IP "127.0.0.1" 


#define PORT 8000 // recommended was above 5000
#define BUFFER_SIZE 1024

int main()
{
    struct sockaddr_in server_address, client_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    int server_addrlen = sizeof(server_address);
    int client_addrlen = sizeof(client_address);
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

    if (bind(server_socket_fd, (const struct sockaddr*)&server_address, server_addrlen) == SOCKET_ERROR)
    {
        fprintf(stderr, "bind failed with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }

    // listening for connection requests from client
    if (listen(server_socket_fd, BACKLOG) == -1)
    {
        fprintf(stderr, "Listen failed with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server listening at port %u...\n", PORT);

    // accepting connection request and assigning data about client
    if ((new_connection_sock = accept(server_socket_fd, (struct sockaddr *)&client_address, (socklen_t*)&client_addrlen)) == INVALID_SOCKET)
    {
        fprintf(stderr, "Failed to accept connection with error: %d\n", errno);
        close(server_socket_fd);
        exit(EXIT_FAILURE);
    }
    printf("Connection has been established from %s: %u\n", inet_ntoa(server_address.sin_addr), ntohs(server_address.sin_port));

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

            if (host_int < 1 || host_int > 100)
            {
                if (host_int == -1)
                {
                    printf("Request for exitting is received and being processed...");
                    break;
                }
                printf("The sent integer is out of range! Closing connection...\n");
                break;
            }
            else
            {
                printf("Received message: %d\n", host_int);
                printf("Adding %d + %d = %d\n", host_int, rand_integer, sum);
                int32_t network_sum = htonl(sum);
                send(new_connection_sock, &network_sum, sizeof(network_sum), 0);
            }
        }
        else
        {
            printf("closing connection...\n");
            break;
        }
    }
    close(new_connection_sock);
    close(server_socket_fd);
    return 0;
}