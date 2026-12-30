
#include <stdio.h>

int main(void) {
    int n, q, i, time = 0;
    int bt[20], rem[20], wt[20], tat[20];
    int ct[20], queue[20];
    int front = 0, rear = -1, count = 0, p;
    float avgWT = 0, avgTAT = 0;

    printf("Enter number of processes (1-20): ");
    scanf("%d", &n);

    if (n < 1 || n > 20) return 1;

    for (i = 0; i < n; i++) {
        printf("Enter burst time P%d: ", i + 1);
        scanf("%d", &bt[i]);

        if (bt[i] <= 0) return 1;

        rem[i] = bt[i];
        rear = (rear + 1) % n;
        queue[rear] = i;
        count++;
    }

    printf("Enter time quantum: ");
    scanf("%d", &q);

    if (q <= 0) return 1;

    while (count > 0) {
        p = queue[front];
        front = (front + 1) % n;
        count--;

        if (rem[p] > q) {
            time += q;
            rem[p] -= q;
        } else {
            time += rem[p];
            rem[p] = 0;
            ct[p] = time;
            tat[p] = ct[p];
            wt[p] = tat[p] - bt[p];
        }

        if (rem[p] > 0) {
            rear = (rear + 1) % n;
            queue[rear] = p;
            count++;
        }
    }

    printf("\nProcess\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               i + 1, bt[i], wt[i], tat[i]);

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f",
           avgWT / n);

    printf("\nAverage Turnaround Time = %.2f\n",
           avgTAT / n);

    return 0;
}
