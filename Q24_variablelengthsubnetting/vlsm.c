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
    int prefix, n, i, j;
    int hosts[100], bits[100], temp;
    char ip[64];

    unsigned int network, mask;
    unsigned long long current, blockSize;
    unsigned long long endOfNetwork, endOfSubnet;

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

    for (i = 0; i < n; i++)
    {
        printf("Enter Required Hosts for Subnet %d: ", i + 1);
        if (scanf("%d", &hosts[i]) != 1 || hosts[i] < 1)
        {
            printf("Invalid host requirement.\n");
            return 1;
        }

        bits[i] = 0;

        while ((1ULL << bits[i]) <
               (unsigned long long)hosts[i] + 2ULL)
        {
            bits[i]++;

            if (bits[i] >= 31)
            {
                printf("Host requirement is too large.\n");
                return 1;
            }
        }

        bits[i] = 32 - bits[i];
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (hosts[j] > hosts[i])
            {
                temp = hosts[i];
                hosts[i] = hosts[j];
                hosts[j] = temp;

                temp = bits[i];
                bits[i] = bits[j];
                bits[j] = temp;
            }
        }
    }

    current = (unsigned long long)network;

    endOfNetwork = (unsigned long long)network +
                   (1ULL << (32 - prefix));

    for (i = 0; i < n; i++)
    {
        int newPrefix = bits[i];

        if (newPrefix < prefix || newPrefix > 30)
        {
            printf("\nSubnet %d cannot fit in the network.\n",
                   i + 1);
            return 1;
        }

        blockSize = 1ULL << (32 - newPrefix);

        current = (current + blockSize - 1ULL) &
                  ~(blockSize - 1ULL);

        endOfSubnet = current + blockSize;

        if (endOfSubnet > endOfNetwork)
        {
            printf("\nNot enough address space for Subnet %d.\n",
                   i + 1);
            return 1;
        }

        printf("\n--- Subnet %d (Required Hosts: %d) ---\n",
               i + 1, hosts[i]);

        displaySubnet((unsigned int)current, newPrefix);

        current += blockSize;
    }

    return 0;
}
