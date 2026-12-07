#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int clientsocket;
    struct sockaddr_in serveraddress;
    char serverresponse[256];
    ssize_t bytes;

    clientsocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientsocket < 0)
    {
        printf("Socket is not created\n");
        return 1;
    }
    printf("Socket is created successfully\n");

    memset(&serveraddress, 0, sizeof(serveraddress));
    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientsocket, (struct sockaddr *)&serveraddress,
                sizeof(serveraddress)) < 0)
    {
        printf("There was an error in the connection\n");
        close(clientsocket);
        return 1;
    }
    printf("Connection is established\n");

    bytes = recv(clientsocket, serverresponse, sizeof(serverresponse) - 1, 0);
    if (bytes <= 0)
    {
        printf("Failed to receive reply from the server\n");
        close(clientsocket);
        return 1;
    }
    serverresponse[bytes] = '\0';

    printf("The reply from the server is: %s\n", serverresponse);

    close(clientsocket);

    return 0;
}
