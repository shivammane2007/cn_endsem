#include <stdio.h>

int main()
{
    int n, windowSize;
    int acked[101] = {0};

    float Tt, Tp;
    float sendTime[101], ackTime[101];
    float nextSendTime = 0, currentTime = 0;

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

    printf("\n--- SELECTIVE REPEAT SENDER SIMULATION ---\n");

    int base = 1;
    int nextFrame = 1;

    while (base <= n)
    {
        if (nextFrame <= n &&
            nextFrame < base + windowSize &&
            (base == nextFrame || nextSendTime < ackTime[base]))
        {
            currentTime = nextSendTime;
            sendTime[nextFrame] = currentTime;
            ackTime[nextFrame] = currentTime + Tt + 2 * Tp;

            printf("\nTime: %.2f\n", currentTime);
            printf("Sender Window: ");

            for (int i = base;
                 i < base + windowSize && i <= n; i++)
            {
                printf("[%d] ", i);
            }

            printf("\nFrame %d transmitted at %.2f\n",
                   nextFrame, sendTime[nextFrame]);

            printf("Timer started for Frame %d\n", nextFrame);
            printf("Timer expiry time: %.2f\n", ackTime[nextFrame]);

            nextSendTime += Tt;
            nextFrame++;
        }
        else
        {
            currentTime = ackTime[base];
            acked[base] = 1;

            printf("\nTime: %.2f\n", currentTime);
            printf("ACK %d received at %.2f\n",
                   base, currentTime);

            printf("Timer stopped for Frame %d\n", base);

            while (base <= n && acked[base])
            {
                base++;
            }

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
            }

            if (nextSendTime < currentTime)
                nextSendTime = currentTime;
        }
    }

    printf("\nTotal Sender Time: %.2f\n", ackTime[n]);

    printf("\nAll frames acknowledged successfully.\n");

    return 0;
}
