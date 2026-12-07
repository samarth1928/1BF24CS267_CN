
#include <stdio.h>

int min(int x, int y)
{
    return (x < y) ? x : y;
}

int main(void)
{
    int drop = 0;
    int mini;
    int nsec;
    int cap;
    int count = 0;
    int i;
    int inp[25];
    int process;

    printf("Enter the bucket size:\n");
    if (scanf("%d", &cap) != 1 || cap < 0)
    {
        printf("Invalid bucket size.\n");
        return 1;
    }

    printf("Enter the processing rate:\n");
    if (scanf("%d", &process) != 1 || process < 0)
    {
        printf("Invalid processing rate.\n");
        return 1;
    }

    printf("Enter the number of seconds you want to simulate:\n");
    if (scanf("%d", &nsec) != 1 || nsec < 0 || nsec > 25)
    {
        printf("Number of seconds must be between 0 and 25.\n");
        return 1;
    }

    for (i = 0; i < nsec; i++)
    {
        printf("Enter the size of the packet entering at %d sec:\n", i + 1);

        if (scanf("%d", &inp[i]) != 1 || inp[i] < 0)
        {
            printf("Invalid packet size.\n");
            return 1;
        }
    }

    printf("\nSecond | Packet Received | Packet Sent | Packet Left | Dropped\n");
    printf("--------------------------------------------------------------\n");

    for (i = 0; i < nsec; i++)
    {
        drop = 0;
        count += inp[i];

        if (count > cap)
        {
            drop = count - cap;
            count = cap;
        }

        mini = min(count, process);
        count -= mini;

        printf("%d\t %d\t\t %d\t\t %d\t\t %d\n",
               i + 1, inp[i], mini, count, drop);
    }

    while (count > 0)
    {
        drop = 0;
        mini = min(count, process);
        count -= mini;

        printf("%d\t 0\t\t %d\t\t %d\t\t %d\n",
               i + 1, mini, count, drop);
        i++;
    }

    return 0;
}
