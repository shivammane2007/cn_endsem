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

    char data[10][50];
    char frame[600] = "";
    char count[16];

    int n, i;

    printf("Enter number of frames (1 to 10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10)
    {
        printf("Invalid number of frames.\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter data for frame %d: ", i + 1);
        if (scanf("%49s", data[i]) != 1)
        {
            printf("Invalid frame data.\n");
            return 1;
        }
    }

    for (i = 0; i < n; i++)
    {
        snprintf(count, sizeof(count), "%02zu", strlen(data[i]));
        strcat(frame, count);
        strcat(frame, data[i]);
    }

    printf("\nTransmitted Frame: %s\n", frame);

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
