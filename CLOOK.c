#include <stdio.h>
#include <stdlib.h>

int main() {
    int req[50], n, head, i, j, temp;
    int total_movement = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    // Sort the request queue
    for(i = 0; i < n; i++) {
        for(j = i + 1; j < n; j++) {
            if(req[i] > req[j]) {
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }
        }
    }

    int index;
    for(i = 0; i < n; i++) {
        if(head <= req[i]) {
            index = i;
            break;
        }
    }

    printf("\nOrder of servicing:\n");

    // Move towards right
    for(i = index; i < n; i++) {
        printf("%d -> ", req[i]);
        total_movement += abs(head - req[i]);
        head = req[i];
    }

    // Jump to beginning (C-LOOK behavior)
    for(i = 0; i < index; i++) {
        printf("%d -> ", req[i]);
        total_movement += abs(head - req[i]);
        head = req[i];
    }

    printf("End\n");

    printf("\nTotal Head Movement = %d\n", total_movement);

    return 0;
}