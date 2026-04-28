#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0, tq;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], rt[n], ct[n], wt[n], tat[n];
    int queue[100], front = 0, rear = 0;
    int visited[n];
    int gantt[200], k = 0;

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i+1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        rt[i] = bt[i];
        visited[i] = 0;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    // Sort by Arrival Time
    for(i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(at[i] > at[j]) {
                int temp;

                temp = at[i]; at[i] = at[j]; at[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = rt[i]; rt[i] = rt[j]; rt[j] = temp;
            }
        }
    }

    time = at[0];
    queue[rear++] = 0;
    visited[0] = 1;

    while(completed < n) {

        // If queue empty → jump to next process
        if(front == rear) {
            for(i = 0; i < n; i++) {
                if(!visited[i] && rt[i] > 0) {
                    time = at[i];
                    queue[rear++] = i;
                    visited[i] = 1;
                    break;
                }
            }
        }

        int idx = queue[front++];

        int exec = (rt[idx] < tq) ? rt[idx] : tq;

        gantt[k++] = idx;   // store execution
        time += exec;
        rt[idx] -= exec;

        // Add newly arrived processes
        for(i = 0; i < n; i++) {
            if(!visited[i] && at[i] <= time) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        // If not finished → push again
        if(rt[idx] > 0) {
            queue[rear++] = idx;
        } else {
            ct[idx] = time;
            completed++;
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