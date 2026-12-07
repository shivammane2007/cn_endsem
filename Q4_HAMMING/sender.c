#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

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

int main()
{
    int sock;
    struct sockaddr_in server;
    char *hamming;
    char inputBuf[64];
    int length;

    printf("Enter length of Hamming code: ");
    if (scanf("%d", &length) != 1 || length < 1 || length > 31)
    {
        printf("Invalid length (must be between 1 and 31)\n");
        return 1;
    }

    printf("Enter Hamming code: ");
    if (scanf("%63s", inputBuf) != 1 || !isBinary(inputBuf) ||
        (int)strlen(inputBuf) != length)
    {
        printf("Invalid Hamming code\n");
        return 1;
    }

    hamming = (char *)malloc((size_t)length + 1);
    if (hamming == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }
    strcpy(hamming, inputBuf);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        free(hamming);
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Connection failed");
        close(sock);
        free(hamming);
        return 1;
    }

    uint32_t netLength = htonl((uint32_t)length);
    if (!sendAll(sock, &netLength, sizeof(netLength)) ||
        !sendAll(sock, hamming, (size_t)length + 1))
    {
        printf("Failed to send Hamming code\n");
        close(sock);
        free(hamming);
        return 1;
    }

    printf("Hamming code sent: %s\n", hamming);

    close(sock);
    free(hamming);

    return 0;
}
