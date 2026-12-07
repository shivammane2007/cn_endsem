#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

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

void crc(char data[], char divisor[], char remainder[])
{
    char temp[256];
    int i, j;
    int n = (int)strlen(data);
    int m = (int)strlen(divisor);

    if (m <= 0 || n < m)
    {
        remainder[0] = '\0';
        return;
    }

    strcpy(temp, data);

    for (i = 0; i <= n - m; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < m; j++)
                temp[i + j] = (temp[i + j] == divisor[j]) ? '0' : '1';
        }
    }

    strcpy(remainder, temp + n - m + 1);
}

int main()
{
    int sock;
    struct sockaddr_in server;

    char dividend[128];
    char divisor[128];
    char remainder[128];
    char data[256];
    char codeword[256];

    printf("Enter 16-bit data: ");
    if (scanf("%64s", dividend) != 1 || !isBinary(dividend))
    {
        printf("Invalid binary data.\n");
        return 1;
    }

    printf("Enter divisor: ");
    if (scanf("%64s", divisor) != 1 || !isBinary(divisor) ||
        strlen(divisor) < 2 || divisor[0] != '1')
    {
        printf("Invalid divisor.\n");
        return 1;
    }

    int n = (int)strlen(dividend);
    int m = (int)strlen(divisor);

    strcpy(data, dividend);

    for (int i = 0; i < m - 1; i++)
        data[n + i] = '0';

    data[n + m - 1] = '\0';

    crc(data, divisor, remainder);

    printf("\nResulting remainder: %s\n", remainder);

    strcpy(codeword, dividend);
    strcat(codeword, remainder);

    printf("Transmitted CRC Codeword: %s\n", codeword);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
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
        return 1;
    }

    if (!sendAll(sock, codeword, strlen(codeword) + 1))
    {
        printf("Failed to send codeword.\n");
        close(sock);
        return 1;
    }

    close(sock);

    return 0;
}
