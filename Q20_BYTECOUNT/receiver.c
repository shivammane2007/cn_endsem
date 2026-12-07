#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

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

int main()
{
    int sock, client;
    int opt = 1;
    struct sockaddr_in receiver;

    char frame[600];
    char data[600] = "";

    size_t i = 0;
    size_t frameLen;
    size_t dataPos = 0;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&receiver, 0, sizeof(receiver));
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock,
             (struct sockaddr *)&receiver,
             sizeof(receiver)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    if (listen(sock, 5) < 0)
    {
        perror("Listen failed");
        close(sock);
        return 1;
    }

    printf("Waiting for sender...\n");

    client = accept(sock, NULL, NULL);
    if (client < 0)
    {
        perror("Accept failed");
        close(sock);
        return 1;
    }

    if (!recvString(client, frame, sizeof(frame)))
    {
        printf("Failed to receive frame.\n");
        close(client);
        close(sock);
        return 1;
    }

    printf("\nReceived Frame: %s\n", frame);

    frameLen = strlen(frame);

    while (i + 1 < frameLen)
    {
        if (!isdigit((unsigned char)frame[i]) ||
            !isdigit((unsigned char)frame[i + 1]))
        {
            printf("Invalid byte-count header.\n");
            close(client);
            close(sock);
            return 1;
        }

        size_t len = (size_t)((frame[i] - '0') * 10 + (frame[i + 1] - '0'));
        i += 2;

        if (i + len > frameLen || dataPos + len >= sizeof(data))
        {
            printf("Invalid frame length.\n");
            close(client);
            close(sock);
            return 1;
        }

        for (size_t j = 0; j < len; j++)
        {
            data[dataPos++] = frame[i++];
        }
    }

    if (i != frameLen)
    {
        printf("Corrupted byte-count frame.\n");
        close(client);
        close(sock);
        return 1;
    }

    data[dataPos] = '\0';

    printf("\nOriginal Data: %s\n", data);

    close(client);
    close(sock);

    return 0;
}
