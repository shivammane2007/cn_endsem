#include <stdio.h>

int main()
{
    int n, mode, lostFrame;
    float Tt, Tp;
    float currentTime = 0;
    float timeout, receiveTime;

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

    printf("\n--- RECEIVER SIDE SIMULATION ---\n");

    for (int i = 1; i <= n; i++)
    {
        printf("\nReceiver Window: [%d]\n", i);

        if (mode == 2 && i == lostFrame)
        {
            printf("Frame %d was lost during transmission.\n", i);
            printf("Receiver is waiting for Frame %d.\n", i);

            currentTime += timeout;

            receiveTime = currentTime + Tt + Tp;

            printf("\nTime: %.2f\n", receiveTime);
            printf("Retransmitted Frame %d received successfully.\n", i);
        }
        else
        {
            receiveTime = currentTime + Tt + Tp;

            printf("\nTime: %.2f\n", receiveTime);
            printf("Frame %d received successfully.\n", i);
        }

        printf("ACK %d sent.\n", i);

        currentTime = receiveTime + Tp;

        printf("ACK %d reaches sender at %.2f\n", i, currentTime);
    }

    printf("\nTotal Receiver Time: %.2f\n",
           currentTime - Tp);

    printf("\nAll frames received successfully.\n");

    return 0;
}
