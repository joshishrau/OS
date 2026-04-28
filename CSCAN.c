#include <stdio.h>
#include <stdlib.h>

int main() {
    int req[50], n, head, size, i, j, temp;
    int total_movement = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &size);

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
        if(head < req[i]) {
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


    // Move to end (print 199)
    printf("%d -> ", size - 1);
    total_movement += abs(head - (size - 1));
    head = size - 1;

    // Jump to start (print 0)
    printf("%d -> ", 0);
    total_movement += abs(head - 0);
    head = 0;

    // Continue from beginning
    for(i = 0; i < index; i++) {
        printf("%d -> ", req[i]);
        total_movement += abs(head - req[i]);
        head = req[i];
    }

    printf("End\n");

    printf("\nTotal Head Movement = %d\n", total_movement);

    return 0;
}
