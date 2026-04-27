#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h> // close() function
#include <stdlib.h> // exit() funcction
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>


#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define USER_INPUT_ERROR -1

#define PORT 8000 // recommended was above 5000
#define SERVER_IP "127.0.0.1" 
#define BUFFER_SIZE 1024


int main(int argc, char ** argv)
{
    const char * client_msg = "Menna";
    int user_int = 1;
    char buffer[BUFFER_SIZE] = {0};
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);


    // Create the TCP socket for client
    int client_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket_fd == SOCKET_ERROR)
    {
        fprintf(stderr, "Socket creation failed: %d\n", errno);
        exit(EXIT_FAILURE);
    }


    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0)
    {
        fprintf(stderr, "Invalid/unsported IP Address, %d", errno);
        close(client_socket_fd);
        exit(EXIT_FAILURE);
    }
    
    if (connect(client_socket_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1)
    {
        fprintf(stderr, "Connection failed: %d\n", errno);
        close(client_socket_fd);
        exit(EXIT_FAILURE);
    }
    printf("Connection is established at %s, port %d\n", SERVER_IP, PORT);

    // sending data:
    send(client_socket_fd, client_msg, (int)strlen(client_msg) , 0);

    send(client_socket_fd, "\n", 1, 0); // delimiter

    while(1)
    {
        printf("Client:\n");
        scanf("%d", &user_int);
        uint32_t network_int = htonl(user_int);
        int valread = recv(client_socket_fd, buffer, BUFFER_SIZE - 1, 0);

        send(client_socket_fd, &network_int, sizeof(network_int), 0);

        if (valread > 0) {
            buffer[valread] = '\0';
            printf("Received echo: %s\n", buffer);
            if (strcmp(buffer, "quit") == 0 || strcmp(buffer, "exit") == 0)
            {
                printf("Request for connection to end has been accepted...\n");
                break;
            }
        } else if (valread == 0)
        {
            printf("Server closed the connection.\n");
        }
        else
        {
            fprintf(stderr, "recv failed: %d\n", errno);
        }
    }
    close(client_socket_fd);
    printf("Client socket closed.\n");
    return 0;
}