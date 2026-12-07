#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main()
{
    int serversocket, client_socket;
    int opt = 1;
    char servermessage[256] = "Hello Client and we are connected now";
    struct sockaddr_in serveraddress;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serversocket < 0)
    {
        printf("Socket failed\n");
        return 1;
    }

    setsockopt(serversocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&serveraddress, 0, sizeof(serveraddress));
    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serversocket, (struct sockaddr *)&serveraddress,
             sizeof(serveraddress)) < 0)
    {
        printf("Binding failed\n");
        close(serversocket);
        return 1;
    }
    printf("Binding is successful\n");

    if (listen(serversocket, 3) < 0)
    {
        printf("Listening failed\n");
        close(serversocket);
        return 1;
    }
    printf("Waiting for client connection...\n");

    client_socket = accept(serversocket, NULL, NULL);
    if (client_socket < 0)
    {
        printf("Connection is rejected by server\n");
        close(serversocket);
        return 1;
    }
    printf("Connection is accepted by server\n");

    if (send(client_socket, servermessage, strlen(servermessage) + 1, 0) < 0)
    {
        printf("Failed to send message\n");
        close(client_socket);
        close(serversocket);
        return 1;
    }

    close(client_socket);
    close(serversocket);
    return 0;
}
