#include <stdio.h>
#include <ctype.h>

#define MAX 100

int parseIP(const char *str, int *a, int *b, int *c, int *d)
{
    int octets[4] = {0};
    int idx = 0;
    int digits = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];

        if (isdigit(ch))
        {
            octets[idx] = octets[idx] * 10 + (ch - '0');
            if (octets[idx] > 255)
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

    *a = octets[0];
    *b = octets[1];
    *c = octets[2];
    *d = octets[3];
    return 1;
}

int main()
{
    int n, i;
    int a[MAX], b[MAX], c[MAX], d[MAX];

    char raw[64];
    char ip[MAX][20];
    char className[MAX][10];
    char noOfNW[MAX][20];
    char noOfHost[MAX][20];
    char lba[MAX][20];
    char dba[MAX][20];

    printf("Enter number of IP addresses: ");

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
    {
        printf("Invalid number of IP addresses.\n");
        return 1;
    }

    printf("\nEnter %d IP addresses:\n\n", n);

    for (i = 0; i < n; i++)
    {
        printf("IP %d: ", i + 1);

        if (scanf("%63s", raw) != 1 ||
            !parseIP(raw, &a[i], &b[i], &c[i], &d[i]))
        {
            printf("Invalid IP address format.\n");
            return 1;
        }

        snprintf(ip[i], sizeof(ip[i]), "%d.%d.%d.%d",
                 a[i], b[i], c[i], d[i]);
    }

    for (i = 0; i < n; i++)
    {
        if (a[i] >= 1 && a[i] <= 126)
        {
            snprintf(className[i], sizeof(className[i]), "A");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "126");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "16777214");
            snprintf(lba[i], sizeof(lba[i]), "255.255.255.255");
            snprintf(dba[i], sizeof(dba[i]),
                     "%d.255.255.255", a[i]);
        }
        else if (a[i] >= 128 && a[i] <= 191)
        {
            snprintf(className[i], sizeof(className[i]), "B");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "16384");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "65534");
            snprintf(lba[i], sizeof(lba[i]), "255.255.255.255");
            snprintf(dba[i], sizeof(dba[i]),
                     "%d.%d.255.255", a[i], b[i]);
        }
        else if (a[i] >= 192 && a[i] <= 223)
        {
            snprintf(className[i], sizeof(className[i]), "C");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "2097152");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "254");
            snprintf(lba[i], sizeof(lba[i]), "255.255.255.255");
            snprintf(dba[i], sizeof(dba[i]),
                     "%d.%d.%d.255", a[i], b[i], c[i]);
        }
        else if (a[i] >= 224 && a[i] <= 239)
        {
            snprintf(className[i], sizeof(className[i]), "D");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "N/A");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "N/A");
            snprintf(lba[i], sizeof(lba[i]), "N/A");
            snprintf(dba[i], sizeof(dba[i]), "N/A");
        }
        else if (a[i] >= 240 && a[i] <= 255)
        {
            snprintf(className[i], sizeof(className[i]), "E");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "N/A");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "N/A");
            snprintf(lba[i], sizeof(lba[i]), "N/A");
            snprintf(dba[i], sizeof(dba[i]), "N/A");
        }
        else
        {
            snprintf(className[i], sizeof(className[i]), "Special");
            snprintf(noOfNW[i], sizeof(noOfNW[i]), "-");
            snprintf(noOfHost[i], sizeof(noOfHost[i]), "-");
            snprintf(lba[i], sizeof(lba[i]), "-");
            snprintf(dba[i], sizeof(dba[i]), "-");
        }
    }

    printf("\n");
    printf("+-----------------+---------+---------------+---------------+-----------------+-----------------+\n");
    printf("| IP Address      | Class   | No. of NW     | No. of Host   | LBA             | DBA             |\n");
    printf("+-----------------+---------+---------------+---------------+-----------------+-----------------+\n");

    for (i = 0; i < n; i++)
    {
        printf("| %-15s | %-7s | %-13s | %-13s | %-15s | %-15s |\n",
               ip[i], className[i], noOfNW[i], noOfHost[i],
               lba[i], dba[i]);

        printf("+-----------------+---------+---------------+---------------+-----------------+-----------------+\n");
    }

    return 0;
}
