#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int isBinary(const char *s)
{
    if (s[0] == '\0')
        return 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] != '0' && s[i] != '1')
            return 0;
    }
    return 1;
}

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

    char data[100];
    char chip[] = "10110111000";

    char *spread;

    int data_len;
    int chip_len;
    int spread_len;
    int k = 0;

    printf("Enter data bits: ");
    if (scanf("%99s", data) != 1 || !isBinary(data))
    {
        printf("Invalid binary data\n");
        return 1;
    }

    data_len = (int)strlen(data);
    chip_len = (int)strlen(chip);

    spread_len = data_len * chip_len;

    spread = (char *)calloc((size_t)spread_len + 1, sizeof(char));
    if (spread == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < data_len; i++)
    {
        for (int j = 0; j < chip_len; j++)
        {
            if (data[i] == chip[j])
                spread[k] = '0';
            else
                spread[k] = '1';

            k++;
        }
    }

    spread[k] = '\0';

    printf("\nOriginal Data : %s", data);
    printf("\nChip Sequence : %s", chip);
    printf("\nSpread Signal : %s\n", spread);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
    {
        perror("Socket creation failed");
        free(spread);
        return 1;
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9001);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_socket);
        free(spread);
        return 1;
    }

    if (listen(server_socket, 5) < 0)
    {
        perror("Listen failed");
        close(server_socket);
        free(spread);
        return 1;
    }

    printf("\nWaiting for receiver...\n");

    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0)
    {
        perror("Accept failed");
        close(server_socket);
        free(spread);
        return 1;
    }

    uint32_t netLen = htonl((uint32_t)spread_len);
    if (!sendAll(client_socket, &netLen, sizeof(netLen)) ||
        !sendAll(client_socket, spread, (size_t)spread_len))
    {
        printf("Failed to send spread signal.\n");
        close(client_socket);
        close(server_socket);
        free(spread);
        return 1;
    }

    printf("Spread signal sent successfully.\n");

    close(client_socket);
    close(server_socket);

    free(spread);

    return 0;
}
