#include <stdio.h>

int main()
{
    int n, mode, lostFrame;
    float Tt, Tp;
    float currentTime = 0;
    float timeout, ackTime;

    printf("1. Stop and Wait\n");
    printf("2. Stop and Wait ARQ\n");

    printf("Enter protocol mode: ");
    if (scanf("%d", &mode) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter number of frames: ");
    if (scanf("%d", &n) != 1)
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

    if (mode == 2)
    {
        printf("Enter frame number to simulate loss (0 for no loss): ");
        if (scanf("%d", &lostFrame) != 1)
        {
            printf("Invalid input!\n");
            return 1;
        }
    }
    else
    {
        lostFrame = 0;
    }

    if (n <= 0 || n > 100 || Tt <= 0 || Tp < 0 ||
        (mode != 1 && mode != 2) ||
        lostFrame < 0 || lostFrame > n)
    {
        printf("Invalid input!\n");
        return 1;
    }

    timeout = 2 * Tt + 2 * Tp;

    printf("\n--- SENDER SIDE SIMULATION ---\n");

    for (int i = 1; i <= n; i++)
    {
        printf("\nSender Window: [%d]\n", i);

        printf("Time: %.2f\n", currentTime);
        printf("Frame %d transmitted.\n", i);

        printf("Timer started for Frame %d.\n", i);
        printf("Timer expiry time: %.2f\n",
               currentTime + timeout);

        if (mode == 2 && i == lostFrame)
        {
            printf("\nFrame %d is lost.\n", i);

            currentTime += timeout;

            printf("Time: %.2f\n", currentTime);
            printf("Timeout occurred for Frame %d.\n", i);

            printf("Retransmitting Frame %d.\n", i);
            printf("Timer restarted for Frame %d.\n", i);

            ackTime = currentTime + Tt + 2 * Tp;
        }
        else
        {
            ackTime = currentTime + Tt + 2 * Tp;
        }

        currentTime = ackTime;

        printf("ACK %d received at %.2f\n", i, currentTime);
        printf("Timer stopped for Frame %d.\n", i);
    }

    printf("\nTotal Sender Time: %.2f\n", currentTime);

    printf("\nAll frames transmitted successfully.\n");

    return 0;
}
