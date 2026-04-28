#include <stdio.h>
#include <limits.h>

int main() {
    int n, i, time = 0, completed = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], wt[n], tat[n];
    int done[n],gantt[100],k=0;

    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i+1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        done[i] = 0;
    }

    while(completed < n) {
        int idx = -1;
        int min_bt = INT_MAX;

        // Find shortest job among arrived processes
        for(i = 0; i < n; i++) {
            if(at[i] <= time && done[i] == 0) {
                if(bt[i] < min_bt) {
                    min_bt = bt[i];
                    idx = i;
                }
            }
        }

        // If no process is ready
        if(idx == -1) {
            gantt[k++]=-1;

            time++;
        } else {
            gantt[k++]=idx;
            time += bt[idx];

            tat[idx] = time - at[idx];
            wt[idx] = tat[idx] - bt[idx];

            avg_wt += wt[idx];
            avg_tat += tat[idx];

            done[idx] = 1;
            completed++;
        }
    }

    printf("\nGantt Chart:\n");
    for(i = 0; i < k; i++) {
        if(gantt[i] == -1) {
            printf("| Idle ");
        } else {
            printf("| P%d ", gantt[i]+1);
        }
    }
    printf("|\n");
    // Output
    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat / n);

    return 0;
}