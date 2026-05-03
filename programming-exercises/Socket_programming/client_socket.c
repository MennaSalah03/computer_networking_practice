#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h> // close() function
#include <stdlib.h> // exit() funcction
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <stdbool.h>
#include <ctype.h>


#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define USER_INPUT_ERROR -1

#define PORT 8000 // recommended was above 5000
#define SERVER_IP "127.0.0.1" 
#define BUFFER_SIZE 1024
#define INPUT_BUFFER 32

int main(int argc, char ** argv)
{
    const char * client_msg = "Menna";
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

    // sending initial data after connection establishment (client name):
    send(client_socket_fd, client_msg, sizeof(client_msg) , 0);

    while(1)
    {
        int32_t server_response;
        puts("Client:\n");
        char user_int[INPUT_BUFFER];
        int32_t exit_signal = htonl(-1);

        if (!fgets(user_int, INPUT_BUFFER, stdin)) break;
        user_int[strcspn(user_int, "\n")] = 0;

        if (strcmp(user_int, "quit") == 0 || strcmp(user_int, "exit") == 0)
        {
            printf("Connection ending...\n");
            send(client_socket_fd, &exit_signal, sizeof(exit_signal), 0);
            break;
        }
        bool valid_input = true;
        for (int i = 0; i < strlen(user_int); i++)
        {
            //check that the string input is all digits
            if (!isdigit(user_int[i]))
            {
                printf("Invalid input. Try again.\n");
                valid_input = false;
                break;
            }
            if (valid_input == false) continue; // the input isn't a valid integer
        }

        uint32_t network_int = htonl(atoi(user_int));
        send(client_socket_fd, &network_int, sizeof(network_int), 0);

        int valread = recv(client_socket_fd, &server_response, BUFFER_SIZE - 1, 0);

        if (valread > 0)
        {
            int32_t host_response = ntohl(server_response);
            printf("Server calculated sum: %d\n", host_response);
        }
        else
        {
            printf("closing connection...\n");
            break;
        }
    }
    close(client_socket_fd);
    printf("Client socket closed.\n");
    return 0;
}