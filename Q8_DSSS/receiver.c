#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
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

    char chip[] = "10110111000";

    char *spread;
    char *data;

    uint32_t netLen;
    int spread_len;
    int chip_len;
    int data_len;
    int k = 0;

    chip_len = (int)strlen(chip);

    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9001);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client_socket,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(client_socket);
        return 1;
    }

    if (!recvAll(client_socket, &netLen, sizeof(netLen)))
    {
        printf("Failed to receive spread signal length\n");
        close(client_socket);
        return 1;
    }

    spread_len = (int)ntohl(netLen);
    if (spread_len <= 0 || spread_len % chip_len != 0 || spread_len > 100000)
    {
        printf("Invalid spread signal length\n");
        close(client_socket);
        return 1;
    }

    spread = (char *)calloc((size_t)spread_len + 1, sizeof(char));
    if (spread == NULL)
    {
        printf("Memory allocation failed\n");
        close(client_socket);
        return 1;
    }

    if (!recvAll(client_socket, spread, (size_t)spread_len))
    {
        printf("Failed to receive spread signal\n");
        close(client_socket);
        free(spread);
        return 1;
    }

    spread[spread_len] = '\0';

    printf("\nReceived Spread Signal : %s\n", spread);
    printf("Chip Sequence          : %s\n", chip);

    data_len = spread_len / chip_len;

    data = (char *)calloc((size_t)data_len + 1, sizeof(char));
    if (data == NULL)
    {
        printf("Memory allocation failed\n");
        close(client_socket);
        free(spread);
        return 1;
    }

    for (int i = 0; i < spread_len; i = i + chip_len)
    {
        int ones = 0;

        for (int j = 0; j < chip_len; j++)
        {
            if (spread[i + j] != chip[j])
                ones++;
        }

        if (ones == chip_len)
            data[k++] = '1';
        else
            data[k++] = '0';
    }

    data[k] = '\0';

    printf("\nRecovered Data : %s\n", data);

    close(client_socket);

    free(spread);
    free(data);

    return 0;
}
