#include <stdio.h>

int main()
{
    int n, windowSize;
    int received[101] = {0};

    float Tt, Tp;
    float receiveTime[101];
    float ackTime[101];
    float nextSendTime = 0, currentTime;

    printf("Enter number of frames: ");
    if (scanf("%d", &n) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter window size: ");
    if (scanf("%d", &windowSize) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter transmission time (Tt): ");
    if (scanf("%f", &Tt) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter propagation time (Tp): ");
    if (scanf("%f", &Tp) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    if (n <= 0 || n > 100 || windowSize <= 0 ||
        Tt <= 0 || Tp < 0)
    {
        printf("Invalid input!\n");
        return 1;
    }

    int base = 1;
    int nextFrame = 1;

    while (base <= n)
    {
        if (nextFrame <= n &&
            nextFrame < base + windowSize &&
            (base == nextFrame || nextSendTime < ackTime[base]))
        {
            receiveTime[nextFrame] = nextSendTime + Tt + Tp;
            ackTime[nextFrame] = nextSendTime + Tt + 2 * Tp;

            nextSendTime += Tt;
            nextFrame++;
        }
        else
        {
            currentTime = ackTime[base];
            base++;

            if (nextSendTime < currentTime)
                nextSendTime = currentTime;
        }
    }

    printf("\n--- SELECTIVE REPEAT RECEIVER SIMULATION ---\n");

    base = 1;

    for (int i = 1; i <= n; i++)
    {
        printf("\nTime: %.2f\n", receiveTime[i]);

        printf("Receiver Window: ");

        for (int j = base;
             j < base + windowSize && j <= n; j++)
        {
            printf("[%d] ", j);
        }

        printf("\n");

        received[i] = 1;

        printf("Frame %d received successfully.\n", i);

        printf("ACK %d sent at %.2f\n",
               i, receiveTime[i]);

        printf("ACK will reach sender at %.2f\n",
               ackTime[i]);

        while (base <= n && received[base])
        {
            base++;
        }
    }

    printf("\nTotal Receiver Time: %.2f\n",
           receiveTime[n]);

    printf("\nAll frames received successfully.\n");

    return 0;
}
