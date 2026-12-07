#include <stdio.h>
#include <ctype.h>

int parseIP(const char *ip, unsigned int *out)
{
    unsigned int octets[4] = {0};
    int idx = 0;
    int digits = 0;

    for (int i = 0; ip[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)ip[i];

        if (isdigit(ch))
        {
            octets[idx] = octets[idx] * 10 + (unsigned int)(ch - '0');
            if (octets[idx] > 255U)
                return 0;
            digits++;
        }
        else if (ch == '.')
        {
            if (digits == 0 || idx == 3)
                return 0;
            idx++;
            digits = 0;
        }
        else
        {
            return 0;
        }
    }

    if (idx != 3 || digits == 0)
        return 0;

    *out = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
    return 1;
}

void intToIP(unsigned int ip, char str[])
{
    sprintf(str, "%u.%u.%u.%u",
            (ip >> 24) & 255,
            (ip >> 16) & 255,
            (ip >> 8) & 255,
            ip & 255);
}

void displaySubnet(unsigned int network, int prefix)
{
    unsigned int mask, broadcast;
    char netIP[20], maskIP[20];
    char firstIP[20], lastIP[20], broadIP[20];

    if (prefix == 0)
        mask = 0;
    else
        mask = 0xFFFFFFFFU << (32 - prefix);

    broadcast = network | ~mask;

    intToIP(network, netIP);
    intToIP(mask, maskIP);
    intToIP(broadcast, broadIP);

    printf("Network Address: %s/%d\n", netIP, prefix);
    printf("Subnet Mask: %s\n", maskIP);

    if (prefix <= 30)
    {
        intToIP(network + 1, firstIP);
        intToIP(broadcast - 1, lastIP);

        printf("Usable Host Range: %s - %s\n",
               firstIP, lastIP);
    }
    else
    {
        printf("No conventional usable host range\n");
    }

    printf("Broadcast Address: %s\n", broadIP);
}

int main()
{
    int prefix, n, i;
    int borrowed = 0;
    int newPrefix;

    unsigned int network, mask;
    unsigned long long current, blockSize;

    char ip[64];

    printf("Enter Network IP Address: ");
    if (scanf("%63s", ip) != 1 || !parseIP(ip, &network))
    {
        printf("Invalid IP address.\n");
        return 1;
    }

    printf("Enter CIDR Prefix (e.g. 24 for /24): ");
    if (scanf("%d", &prefix) != 1 || prefix < 1 || prefix > 30)
    {
        printf("Enter a CIDR prefix between 1 and 30.\n");
        return 1;
    }

    mask = 0xFFFFFFFFU << (32 - prefix);

    network = network & mask;

    printf("Enter Number of Subnets: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        printf("Invalid number of subnets.\n");
        return 1;
    }

    while ((1U << borrowed) < (unsigned int)n)
        borrowed++;

    newPrefix = prefix + borrowed;

    if (newPrefix > 30)
    {
        printf("Too many subnets for usable host allocation.\n");
        return 1;
    }

    blockSize = 1ULL << (32 - newPrefix);
    current = (unsigned long long)network;

    for (i = 0; i < n; i++)
    {
        printf("\n--- Subnet %d ---\n", i + 1);

        displaySubnet((unsigned int)current, newPrefix);

        current += blockSize;
    }

    return 0;
}
