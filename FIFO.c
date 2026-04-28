// #include <stdio.h>

// int main() {
//     int frames[3], pages[50];
//     int n, i, j, k, pos = 0;
//     int faults = 0, flag;

//     printf("Enter number of pages: ");
//     scanf("%d", &n);

//     printf("Enter reference string:\n");
//     for(i = 0; i < n; i++) {
//         scanf("%d", &pages[i]);
//     }

//     for(i = 0; i < 3; i++) {
//         frames[i] = -1;
//     }

//     printf("\n-----------------------------------------------------------\n");
//     printf("| %-6s | %-8s | %-8s | %-8s | %-6s |\n",
//            "Page", "Frame1", "Frame2", "Frame3", "Status");
//     printf("-----------------------------------------------------------\n");

//     for(i = 0; i < n; i++) {
//         flag = 0;

//         for(j = 0; j < 3; j++) {
//             if(frames[j] == pages[i]) {
//                 flag = 1;
//                 break;
//             }
//         }

//         if(flag == 0) {
//             frames[pos] = pages[i];
//             pos = (pos + 1) % 3;
//             faults++;
//         }

//         printf("| %-6d |", pages[i]);

//         for(k = 0; k < 3; k++) {
//             if(frames[k] != -1)
//                 printf(" %-8d |", frames[k]);
//             else
//                 printf(" %-8s |", "-");
//         }

//         if(flag == 0)
//             printf(" %-6s |\n", "Fault");
//         else
//             printf(" %-6s |\n", "Hit");
//     }

//     printf("-----------------------------------------------------------\n");
//     printf("Total Page Faults = %d\n", faults);

//     return 0;
// }

#include <stdio.h>

int main() {
    int frames[3], pages[50];
    int table[3][50];   // To store frame states
    int n, i, j, k, pos = 0;
    int faults = 0, flag;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    // Initialize frames
    for(i = 0; i < 3; i++) {
        frames[i] = -1;
    }

    // Process pages
    for(i = 0; i < n; i++) {
        flag = 0;

        for(j = 0; j < 3; j++) {
            if(frames[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            frames[pos] = pages[i];
            pos = (pos + 1) % 3;
            faults++;
        }

        // Store current frame state in table
        for(j = 0; j < 3; j++) {
            table[j][i] = frames[j];
        }
    }

    // Print header (pages)
    printf("\nPages: ");
    for(i = 0; i < n; i++) {
        printf("%4d", pages[i]);
    }

    printf("\n---------------------------------------------\n");

    // Print frames vertically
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

    return 0;
}