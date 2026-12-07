#include <stdio.h>
#include <string.h>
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

    char frame[300];
    char data[200];

    int i, j = 0;
    int count = 0;
    int length;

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

    printf("\nReceived Stuffed Frame: %s\n", frame);

    length = (int)strlen(frame);
    if (length < 16 ||
        strncmp(frame, "01111110", 8) != 0 ||
        strcmp(frame + length - 8, "01111110") != 0)
    {
        printf("Invalid frame flags.\n");
        close(client);
        close(sock);
        return 1;
    }

    i = 8;

    while (i < length - 8 && j < (int)sizeof(data) - 1)
    {
        data[j++] = frame[i];

        if (frame[i] == '1')
        {
            count++;

            if (count == 5)
            {
                if (i + 1 < length - 8 && frame[i + 1] == '0')
                {
                    i++;
                }
                count = 0;
            }
        }
        else
        {
            count = 0;
        }

        i++;
    }

    data[j] = '\0';

    printf("Original Data: %s\n", data);

    close(client);
    close(sock);

    return 0;
}
