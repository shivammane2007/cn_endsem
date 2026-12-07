#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int recvAll(int sock, void *data, size_t size)
{
    size_t received = 0;
    char *ptr = (char *)data;

    while (received < size)
    {
        ssize_t n = recv(sock, ptr + received, size - received, 0);
        if (n <= 0)
            return 0;
        received += (size_t)n;
    }
    return 1;
}

int main()
{
    int client_socket;
    struct sockaddr_in server_addr;

    char msg[50];
    int hop[] = {2, 0, 3, 1};

    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client_socket,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(client_socket);
        return 1;
    }

    printf("Receiver:\n\n");

    for (int i = 0; i < 10; i++)
    {
        if (!recvAll(client_socket, msg, sizeof(msg)))
        {
            printf("Connection closed or receive failed\n");
            close(client_socket);
            return 1;
        }
        msg[sizeof(msg) - 1] = '\0';

        printf("Listening on F%d : %s\n",
               hop[i % 4],
               msg);
    }

    close(client_socket);

    return 0;
}
