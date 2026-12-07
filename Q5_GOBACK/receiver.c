#include <stdio.h>

int main()
{
    int n, windowSize;
    int base = 1, nextFrame = 1;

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

    while (base <= n)
    {
        if (nextFrame <= n &&
            nextFrame < base + windowSize &&
            (base == nextFrame || nextSendTime < ackTime[base]))
        {
            receiveTime[nextFrame] =
                nextSendTime + Tt + Tp;

            ackTime[nextFrame] =
                nextSendTime + Tt + 2 * Tp;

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

    printf("\n--- RECEIVER SIDE SIMULATION ---\n");

    for (int i = 1; i <= n; i++)
    {
        printf("\nTime: %.2f\n", receiveTime[i]);

        printf("Receiver Window: [%d]\n", i);

        printf("Frame %d received successfully.\n", i);

        printf("ACK %d sent.\n", i);

        printf("ACK will reach sender at: %.2f\n",
               ackTime[i]);
    }

    printf("\nTotal Receiver Time: %.2f\n",
           receiveTime[n]);

    printf("\nAll frames received successfully.\n");

    return 0;
}
