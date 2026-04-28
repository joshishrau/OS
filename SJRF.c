#include <stdio.h>
#include <limits.h>

int main() {
    int n, i, time = 0, completed = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], rt[n], wt[n], tat[n], ct[n];
    int gantt[200], k = 0;

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i+1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        rt[i] = bt[i];
    }

    while(completed < n) {
        int idx = -1;
        int min_rt = INT_MAX;

        // Find process with shortest remaining time
        for(i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0) {
                if(rt[i] < min_rt) {
                    min_rt = rt[i];
                    idx = i;
                }
            }
        }

        // If no process is ready → CPU Idle
        if(idx == -1) {
            gantt[k++] = -1;
            time++;
        } 
        else {
            gantt[k++] = idx;

            rt[idx]--;   // execute for 1 unit
            time++;

            // If process finishes
            if(rt[idx] == 0) {
                ct[idx] = time;
                completed++;
            }
        }
    }

    // Calculate WT and TAT
    for(i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    // Gantt Chart
    printf("\nGantt Chart:\n");
    for(i = 0; i < k; i++) {
        if(gantt[i] == -1)
            printf("| Idle ");
        else
            printf("| P%d ", gantt[i] + 1);
    }
    printf("|\n");

    // Output Table
    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat / n);

    return 0;
}