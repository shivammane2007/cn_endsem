#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int sendAll(int sock, const void *data, size_t size)
{
    size_t sent = 0;
    const char *ptr = (const char *)data;

    while (sent < size)
    {
        ssize_t n = send(sock, ptr + sent, size - sent, 0);
        if (n <= 0)
            return 0;
        sent += (size_t)n;
    }
    return 1;
}

int main()
{
    int server_socket, client_socket;
    int opt = 1;
    struct sockaddr_in server_addr;

    char data[] = "HELLOWORLD";
    int hop[] = {2, 0, 3, 1};
    char msg[50];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) < 0)
    {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }

    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0)
    {
        perror("Accept failed");
        close(server_socket);
        return 1;
    }

    printf("Sender:\n\n");

    size_t len = strlen(data);
    for (size_t i = 0; i < len; i++)
    {
        memset(msg, 0, sizeof(msg));
        snprintf(msg, sizeof(msg), "Freq F%d -> %c",
                 hop[i % 4],
                 data[i]);

        printf("%s\n", msg);

        if (!sendAll(client_socket, msg, sizeof(msg)))
        {
            printf("Send failed\n");
            close(client_socket);
            close(server_socket);
            return 1;
        }

        sleep(1);
    }

    close(client_socket);
    close(server_socket);

    return 0;
}
