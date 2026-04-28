#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], pr[n];
    int remaining[n], wt[n], tat[n];
    int gantt[100];   // To store process execution order
    int finish_time, k = 0;

    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i+1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);
        printf("Priority: ");
        scanf("%d", &pr[i]);

        remaining[i] = bt[i];
    }

    while(completed < n) {
        int highest = -1;
        int min_priority = 9999;

        for(i = 0; i < n; i++) {
            if(at[i] <= time && remaining[i] > 0) {
                if(pr[i] < min_priority) {
                    min_priority = pr[i];
                    highest = i;
                }
            }
        }

        if(highest == -1) {
            gantt[k++] = -1;   // Idle time
            time++;
        } else {
            gantt[k++] = highest;
            remaining[highest]--;
            time++;

            if(remaining[highest] == 0) {
                completed++;
                finish_time = time;
                tat[highest] = finish_time - at[highest];
                wt[highest] = tat[highest] - bt[highest];

                avg_wt += wt[highest];
                avg_tat += tat[highest];
            }
        }
    }

    // Print Gantt Chart
    printf("\nGantt Chart:\n|");
    for(i = 0; i < k; i++) {
        if(gantt[i] == -1)
            printf(" Idle |");
        else
            printf(" P%d |", gantt[i] + 1);
    }

    printf("\n0");
    for(i = 1; i <= k; i++)
        printf("    %d", i);

    // Print Table
    printf("\n\nProcess\tAT\tBT\tPriority\tWT\tTAT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i+1, at[i], bt[i], pr[i], wt[i], tat[i]);
    }

    avg_wt /= n;
    avg_tat /= n;

    printf("\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}

