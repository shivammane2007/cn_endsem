#include <stdio.h>

int main()
{
    int n;
    int outstanding[101] = {0};
    int acknowledge[101] = {0};
    int transmitted[101] = {0};

    float Tt, Tp;
    float currentTime = 0;
    float timer[101];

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

    if (n <= 0 || n > 100 || Tt <= 0 || Tp < 0)
    {
        printf("Invalid input!\n");
        return 1;
    }

    printf("\n--- SENDER SIDE SIMULATION ---\n");

    for (int i = 1; i <= n; i++)
    {
        outstanding[i] = 1;
        transmitted[i] = 1;

        printf("\nTime: %.2f\n", currentTime);
        printf("Frame %d transmitted.\n", i);

        timer[i] = currentTime + Tt + 2 * Tp;

        printf("Timer started for Frame %d.\n", i);
        printf("Timer expiry time: %.2f\n", timer[i]);

        printf("\nSender Window: [%d]\n", i);

        printf("\nFrame Status Table:\n");
        printf("Frame\tOutstanding\tAcknowledge\tTransmitted\n");

        for (int j = 1; j <= n; j++)
        {
            printf("%d\t%d\t\t%d\t\t%d\n",
                   j, outstanding[j],
                   acknowledge[j], transmitted[j]);
        }

        currentTime += Tt + 2 * Tp;

        acknowledge[i] = 1;
        outstanding[i] = 0;

        printf("\nACK %d received at %.2f\n", i, currentTime);
        printf("Timer stopped for Frame %d.\n", i);

        printf("\nUpdated Frame Status Table:\n");
        printf("Frame\tOutstanding\tAcknowledge\tTransmitted\n");

        for (int j = 1; j <= n; j++)
        {
            printf("%d\t%d\t\t%d\t\t%d\n",
                   j, outstanding[j],
                   acknowledge[j], transmitted[j]);
        }

        printf("\nSender window slides forward.\n");
    }

    printf("\nTotal Sender Time: %.2f\n", currentTime);

    printf("\nAll frames transmitted and acknowledged.\n");

    return 0;
}
