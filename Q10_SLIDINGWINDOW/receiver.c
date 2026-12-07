#include <stdio.h>

int main()
{
    int n;
    int outstanding[101] = {0};
    int acknowledge[101] = {0};
    int transmitted[101] = {0};

    float Tt, Tp;
    float currentTime = 0;
    float receiveTime[101];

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

    printf("\n--- RECEIVER SIDE SIMULATION ---\n");

    for (int i = 1; i <= n; i++)
    {
        transmitted[i] = 1;
        outstanding[i] = 1;

        receiveTime[i] = currentTime + Tt + Tp;

        printf("\nTime: %.2f\n", receiveTime[i]);
        printf("Frame %d received successfully.\n", i);

        acknowledge[i] = 1;
        outstanding[i] = 0;

        printf("ACK %d sent to sender.\n", i);

        printf("\nReceiver Window: [%d]\n", i);

        printf("\nFrame Status Table:\n");
        printf("Frame\tOutstanding\tAcknowledge\tTransmitted\n");

        for (int j = 1; j <= n; j++)
        {
            printf("%d\t%d\t\t%d\t\t%d\n",
                   j, outstanding[j],
                   acknowledge[j], transmitted[j]);
        }

        currentTime += Tt + 2 * Tp;

        printf("\nReceiver window slides forward.\n");
    }

    printf("\nTotal Receiver Time: %.2f\n",
           receiveTime[n]);

    printf("\nAll frames received successfully.\n");

    return 0;
}
