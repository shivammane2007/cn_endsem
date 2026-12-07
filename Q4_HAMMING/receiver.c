#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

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
    int server_sock, client_sock;
    int opt = 1;
    struct sockaddr_in server, client;
    socklen_t size = sizeof(client);

    char *hamming;
    uint32_t netLength;
    int length;

    int c1, c2, c4, c8, c16;
    int error_position;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    if (listen(server_sock, 1) < 0)
    {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("Waiting for sender...\n");

    client_sock = accept(server_sock, (struct sockaddr *)&client, &size);
    if (client_sock < 0)
    {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }

    if (!recvAll(client_sock, &netLength, sizeof(netLength)))
    {
        printf("Failed to receive length\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    length = (int)ntohl(netLength);
    if (length < 1 || length > 31)
    {
        printf("Invalid length received\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    hamming = (char *)malloc((size_t)length + 1);
    if (hamming == NULL)
    {
        printf("Memory allocation failed\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    if (!recvAll(client_sock, hamming, (size_t)length + 1))
    {
        printf("Failed to receive Hamming code\n");
        close(client_sock);
        close(server_sock);
        free(hamming);
        return 1;
    }
    hamming[length] = '\0';

    c1 = 0;
    c2 = 0;
    c4 = 0;
    c8 = 0;
    c16 = 0;

    for (int i = 0; i < length; i++)
    {
        if (hamming[i] != '0' && hamming[i] != '1')
        {
            printf("Invalid Hamming code received\n");
            close(client_sock);
            close(server_sock);
            free(hamming);
            return 1;
        }

        int bit = hamming[i] - '0';
        int position = i + 1;

        if (position & 1)
            c1 ^= bit;

        if (position & 2)
            c2 ^= bit;

        if (position & 4)
            c4 ^= bit;

        if (position & 8)
            c8 ^= bit;

        if (position & 16)
            c16 ^= bit;
    }

    printf("\nReceived Hamming code: %s\n", hamming);

    printf("C1  = %d\n", c1);
    printf("C2  = %d\n", c2);
    printf("C4  = %d\n", c4);
    printf("C8  = %d\n", c8);
    printf("C16 = %d\n", c16);

    error_position = c1 + (2 * c2) + (4 * c4)
                         + (8 * c8) + (16 * c16);

    if (error_position == 0)
    {
        printf("\nNo error detected\n");
    }
    else if (error_position <= length)
    {
        printf("\nError detected at position: %d\n",
               error_position);

        if (hamming[error_position - 1] == '0')
            hamming[error_position - 1] = '1';
        else
            hamming[error_position - 1] = '0';

        printf("Corrected Hamming code: %s\n", hamming);
    }
    else
    {
        printf("\nInvalid error position\n");
    }

    close(client_sock);
    close(server_sock);
    free(hamming);

    return 0;
}
