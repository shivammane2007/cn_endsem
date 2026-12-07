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

int recvString(int sock, char *buf, size_t maxLen)
{
    size_t pos = 0;
    while (pos < maxLen - 1)
    {
        char ch;
        ssize_t n = recv(sock, &ch, 1, 0);
        if (n <= 0)
            return 0;
        buf[pos++] = ch;
        if (ch == '\0')
            return 1;
    }
    buf[pos] = '\0';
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
    int server_sock, client_sock;
    int opt = 1;
    struct sockaddr_in server, client;
    socklen_t size = sizeof(client);

    char codeword[256];
    char divisor[128];
    char remainder[128];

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

    if (!recvString(client_sock, codeword, sizeof(codeword)) || !isBinary(codeword))
    {
        printf("Failed to receive valid CRC codeword.\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    printf("\nReceived CRC Codeword: %s\n", codeword);

    printf("Enter divisor: ");
    if (scanf("%64s", divisor) != 1 || !isBinary(divisor) ||
        strlen(divisor) < 2 || divisor[0] != '1' ||
        strlen(divisor) > strlen(codeword))
    {
        printf("Invalid divisor.\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    crc(codeword, divisor, remainder);

    printf("\nReceiver Remainder: %s\n", remainder);

    int error = 0;

    for (int i = 0; remainder[i] != '\0'; i++)
    {
        if (remainder[i] == '1')
        {
            error = 1;
            break;
        }
    }

    if (error == 0)
        printf("No error detected\n");
    else
        printf("Error detected\n");

    close(client_sock);
    close(server_sock);

    return 0;
}
