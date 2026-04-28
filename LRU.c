#include <stdio.h>

int main() {
    int frames[3], pages[50];
    int table[3][50];   // To store frame states
    int time[3];        // To track recent use (LRU)
    int n, i, j, k;
    int faults = 0, hits = 0, flag;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    // Initialize
    for(i = 0; i < 3; i++) {
        frames[i] = -1;
        time[i] = -1;
    }

    // Process pages
    for(i = 0; i < n; i++) {
        flag = 0;

        // Check HIT
        for(j = 0; j < 3; j++) {
            if(frames[j] == pages[i]) {
                flag = 1;
                time[j] = i;   // update recent use
                hits++;
                break;
            }
        }

        // FAULT
        if(flag == 0) {
            int idx = -1;

            // Check empty frame
            for(j = 0; j < 3; j++) {
                if(frames[j] == -1) {
                    idx = j;
                    break;
                }
            }

            // If no empty → find LRU
            if(idx == -1) {
                idx = 0;
                for(j = 1; j < 3; j++) {
                    if(time[j] < time[idx]) {
                        idx = j;
                    }
                }
            }

            frames[idx] = pages[i];
            time[idx] = i;
            faults++;
        }

        // Store frame state
        for(j = 0; j < 3; j++) {
            table[j][i] = frames[j];
        }
    }

    // Print Pages row
    printf("\nPages: ");
    for(i = 0; i < n; i++) {
        printf("%4d", pages[i]);
    }

    printf("\n---------------------------------------------\n");

    // Print frames
    for(i = 0; i < 3; i++) {
        printf("Frame %d: ", i + 1);
        for(j = 0; j < n; j++) {
            if(table[i][j] != -1)
                printf("%4d", table[i][j]);
            else
                printf("%4s", "-");
        }
        printf("\n");
    }

    printf("---------------------------------------------\n");
    printf("Total Page Faults = %d\n", faults);
    printf("Total Hits = %d\n", hits);

    return 0;
}