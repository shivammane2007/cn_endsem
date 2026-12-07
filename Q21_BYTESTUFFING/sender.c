#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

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
    int sock;
    struct sockaddr_in receiver;

    char data[100];
    char frame[256] = "";
    int i, j = 0;

    printf("Enter data: ");
    if (scanf("%99s", data) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    frame[j++] = 'F';

    for (i = 0; data[i] != '\0'; i++)
    {
        if (data[i] == 'F' || data[i] == 'E')
        {
            frame[j++] = 'E';
        }
        frame[j++] = data[i];
    }

    frame[j++] = 'F';
    frame[j] = '\0';

    printf("\nOriginal Data: %s\n", data);
    printf("Stuffed Frame: %s\n", frame);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&receiver, 0, sizeof(receiver));
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock,
                (struct sockaddr *)&receiver,
                sizeof(receiver)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    if (!sendAll(sock, frame, strlen(frame) + 1))
    {
        printf("Failed to send frame.\n");
        close(sock);
        return 1;
    }

    printf("Frame sent to receiver.\n");

    close(sock);

    return 0;
}
