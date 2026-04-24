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

#define PORT 8000
#define SERVER_IP "127.0.0.1" 
#define BUFFER_SIZE 1024


int main(int argc, char ** argv)
{
    const char * client_msg = "Client of Menna";
    int user_int = 1;
    // take the integer input
    scanf ("%d", &user_int);
    if (user_int < 1 || user_int > 100)
    {
        exit(-1);
    }
    // Create the TCP socket for client
    struct sockaddr_in serv_addr;
    int client_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket_fd == SOCKET_ERROR)
    {
        fprintf(stderr, "Socket creation failed: %d\n", errno);
        exit(EXIT_FAILURE);
    }

    if ( connect(client_socket_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
    {
        fprintf(stderr, "Connection failed: %d\n", errno);
        close(client_socket_fd);
    }
    printf("Connection is established with %s at port %d", SERVER_IP, PORT);

    // sending data:
    send(client_socket_fd, client_msg, (int)strlen(client_msg) , 0);

    send(client_socket_fd, "\n", 1, 0); // delimiter

    send(client_socket_fd, user_int, 1, 0);

    int close(client_socket_fd);
    printf("Client socket closed.\n");

    return 0;
}