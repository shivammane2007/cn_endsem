#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/stat.h>

#define PORT 9000
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 4096
#define SOURCE_DIR "source_files"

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

void encodeUint64(uint64_t value, uint8_t buf[8])
{
    for (int i = 7; i >= 0; i--)
    {
        buf[i] = (uint8_t)(value & 0xFFU);
        value >>= 8;
    }
}

int hasExtension(const char *name, const char *extension)
{
    size_t nameLen = strlen(name);
    size_t extLen = strlen(extension);

    if (nameLen < extLen)
        return 0;

    return strcasecmp(name + nameLen - extLen, extension) == 0;
}

int supportedFile(const char *name)
{
    return hasExtension(name, ".txt") ||
           hasExtension(name, ".mp3") ||
           hasExtension(name, ".mp4");
}

int sendFile(int sock, const char *filename)
{
    char path[512];
    char buffer[BUFFER_SIZE];
    struct stat st;

    snprintf(path, sizeof(path), "%s/%s",
             SOURCE_DIR, filename);

    FILE *fp = fopen(path, "rb");

    if (fp == NULL)
    {
        printf("Cannot open file: %s\n", path);
        return 0;
    }

    if (fstat(fileno(fp), &st) != 0 || !S_ISREG(st.st_mode))
    {
        fclose(fp);
        return 0;
    }

    uint64_t length = (uint64_t)st.st_size;
    size_t nameLength = strlen(filename);

    if (nameLength == 0 || nameLength > 255)
    {
        printf("Invalid filename.\n");
        fclose(fp);
        return 0;
    }

    uint16_t netNameLength = htons((uint16_t)nameLength);
    uint8_t netFileSize[8];
    encodeUint64(length, netFileSize);

    if (!sendAll(sock, &netNameLength, sizeof(netNameLength)) ||
        !sendAll(sock, netFileSize, sizeof(netFileSize)) ||
        !sendAll(sock, filename, nameLength))
    {
        printf("Failed to send file information.\n");
        fclose(fp);
        return 0;
    }

    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        if (!sendAll(sock, buffer, bytesRead))
        {
            printf("File transfer failed.\n");
            fclose(fp);
            return 0;
        }
    }

    if (ferror(fp))
    {
        printf("Error reading file.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);

    printf("Sent: %s (%llu bytes)\n", filename, (unsigned long long)length);

    return 1;
}

int main(void)
{
    int sock;
    struct sockaddr_in serverAddress;
    int choice;
    char filename[256];
    char fullPath[512];
    char extension[5] = "";
    int success = 1;
    DIR *dir = NULL;

    if (mkdir(SOURCE_DIR, 0777) != 0 && errno != EEXIST)
    {
        perror("Cannot create source folder");
        return 1;
    }

    printf("1. Send a TXT file\n");
    printf("2. Send an MP3 file\n");
    printf("3. Send an MP4 file\n");
    printf("4. Send ALL supported files\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice.\n");
        return 1;
    }

    switch (choice)
    {
        case 1:
            strcpy(extension, ".txt");
            break;

        case 2:
            strcpy(extension, ".mp3");
            break;

        case 3:
            strcpy(extension, ".mp4");
            break;

        case 4:
            break;

        default:
            printf("Invalid choice.\n");
            return 1;
    }

    if (choice >= 1 && choice <= 3)
    {
        printf("Files must be inside '%s'.\n", SOURCE_DIR);
        printf("Enter filename (including extension): ");

        if (scanf("%255s", filename) != 1)
        {
            printf("Invalid filename.\n");
            return 1;
        }

        if (strchr(filename, '/') != NULL ||
            strchr(filename, '\\') != NULL ||
            !hasExtension(filename, extension))
        {
            printf("Invalid filename or file type.\n");
            return 1;
        }

        snprintf(fullPath, sizeof(fullPath), "%s/%s",
                 SOURCE_DIR, filename);

        FILE *check = fopen(fullPath, "rb");

        if (check == NULL)
        {
            printf("File not found: %s\n", fullPath);
            return 1;
        }

        fclose(check);
    }
    else
    {
        dir = opendir(SOURCE_DIR);
        if (dir == NULL)
        {
            perror("Cannot open source folder");
            return 1;
        }
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        if (dir != NULL)
            closedir(dir);
        return 1;
    }

    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP,
                  &serverAddress.sin_addr) != 1)
    {
        printf("Invalid server IP address.\n");
        if (dir != NULL)
            closedir(dir);
        close(sock);
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0)
    {
        perror("Connection failed. Start the receiver first");
        if (dir != NULL)
            closedir(dir);
        close(sock);
        return 1;
    }

    if (choice >= 1 && choice <= 3)
    {
        success = sendFile(sock, filename);
    }
    else
    {
        struct dirent *entry;
        int count = 0;

        while ((entry = readdir(dir)) != NULL)
        {
            if (!supportedFile(entry->d_name))
                continue;

            snprintf(fullPath, sizeof(fullPath), "%s/%s",
                     SOURCE_DIR, entry->d_name);

            struct stat fileInfo;

            if (stat(fullPath, &fileInfo) != 0 ||
                !S_ISREG(fileInfo.st_mode))
                continue;

            if (!sendFile(sock, entry->d_name))
            {
                success = 0;
                break;
            }

            count++;
        }

        closedir(dir);

        printf("Total files sent: %d\n", count);
    }

    if (success)
    {
        uint16_t endMarker = 0;
        success = sendAll(sock, &endMarker, sizeof(endMarker));
    }

    if (success)
        printf("Transfer completed.\n");
    else
        printf("Transfer did not complete successfully.\n");

    close(sock);

    return success ? 0 : 1;
}
