#include <stdio.h>

int main()
{
    int n, windowSize;
    int base = 1, nextFrame = 1;

    float Tt, Tp;
    float ackTime[101];
    float nextSendTime = 0, currentTime;

    printf("Enter number of frames: ");
    if (scanf("%d", &n) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter sender window size: ");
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

    printf("\n--- SENDER SIDE SIMULATION ---\n");

    while (base <= n)
    {
        if (nextFrame <= n &&
            nextFrame < base + windowSize &&
            (base == nextFrame || nextSendTime < ackTime[base]))
        {
            currentTime = nextSendTime;

            ackTime[nextFrame] = currentTime + Tt + 2 * Tp;

            printf("\nTime: %.2f\n", currentTime);
            printf("Sender Window: ");

            for (int i = base;
                 i < base + windowSize && i <= n; i++)
            {
                printf("[%d] ", i);
            }

            printf("\nFrame %d transmitted.\n", nextFrame);

            if (nextFrame == base)
            {
                printf("Timer started for Frame %d.\n", base);
                printf("Timer expiry time: %.2f\n", ackTime[base]);
            }

            nextSendTime += Tt;
            nextFrame++;
        }
        else
        {
            currentTime = ackTime[base];

            printf("\nTime: %.2f\n", currentTime);
            printf("ACK %d received.\n", base);
            printf("Timer stopped for Frame %d.\n", base);

            base++;

            if (base <= n)
            {
                printf("Sender window slides forward.\n");
                printf("New Sender Window: ");

                for (int i = base;
                     i < base + windowSize && i <= n; i++)
                {
                    printf("[%d] ", i);
                }

                printf("\n");

                printf("Timer started for Frame %d.\n", base);
                printf("Timer expiry time: %.2f\n", ackTime[base]);
            }

            if (nextSendTime < currentTime)
                nextSendTime = currentTime;
        }
    }

    printf("\nTotal Sender Time: %.2f\n", ackTime[n]);

    printf("\nAll frames acknowledged successfully.\n");

    return 0;
}
