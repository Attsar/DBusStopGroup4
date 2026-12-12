#include <stdio.h>
#include <string.h>

// make a lowercase copy of text (for case-insensitive search)
void toLower(char *src, char *dst) {
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dst[i] = src[i] + 32;
        } else {
            dst[i] = src[i];
        }
    }
    dst[i] = '\0';
}

int main() {
    char code[50][10], origin[50][30], destination[50][30];
    char depTime[50][6], seats[50][25], input[10];
    char fromIn[30], toIn[30], fromLow[30], toLow[30], busLow[30];
    char answer;
    int price[50];
    int n = 0, i, j, left, pick, seatNo, found, ch;
    int choice = -1, book;
    FILE *fp;

    // 1. read all buses from file
    fp = fopen("buses.txt", "r");
    if (fp == NULL) {
        printf("Cannot open buses.txt. Put it in the same folder as the program.\n");
        return 1;
    }
    while (n < 50 && fscanf(fp, "%9s %29s %29s %5s %d %24s",
                            code[n], origin[n], destination[n],
                            depTime[n], &price[n], seats[n]) == 6) {
        n++;
    }
    fclose(fp);

    do {
        book = 0;

        // 2. menu
        printf("\n===== DBUSSTOP =====\n");
        printf("1. View bus schedule\n");
        printf("2. Search bus schedule\n");
        printf("3. Book ticket\n");
        printf("0. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                break;
            }
            while ((ch = getchar()) != '\n' && ch != EOF);   // throw away bad input
            choice = -1;
        }

        if (choice < 0 || choice > 3) {
            printf("Invalid choice.\n");
            continue;
        }
        if (choice == 0) {
            printf("Thank you!\n");
            break;
        }

        // 3. view bus schedule (also shown before booking)
        if (choice == 1 || choice == 3) {
            if (n == 0) {
                printf("\nNo buses yet.\n");
                continue;
            }
            printf("\n%-6s %-12s %-12s %-6s %-9s %s\n",
                   "Code", "Origin", "Destination", "Time", "Price", "Seats left");
            printf("---------------------------------------------------------\n");
            for (i = 0; i < n; i++) {
                left = 0;
                for (j = 0; seats[i][j] != '\0'; j++) {
                    if (seats[i][j] == '0') {
                        left++;
                    }
                }
                printf("%-6s %-12s %-12s %-6s %-9d %d\n",
                       code[i], origin[i], destination[i], depTime[i], price[i], left);
            }
        }

        // 4. search bus schedule
        if (choice == 2) {
            printf("\nOrigin (type - for any)      : ");
            scanf("%29s", fromIn);
            printf("Destination (type - for any) : ");
            scanf("%29s", toIn);
            toLower(fromIn, fromLow);
            toLower(toIn, toLow);

            found = 0;
            for (i = 0; i < n; i++) {
                // skip this bus if origin does not match
                toLower(origin[i], busLow);
                if (strcmp(fromLow, "-") != 0 && strstr(busLow, fromLow) == NULL) {
                    continue;
                }
                // skip this bus if destination does not match
                toLower(destination[i], busLow);
                if (strcmp(toLow, "-") != 0 && strstr(busLow, toLow) == NULL) {
                    continue;
                }

                left = 0;
                for (j = 0; seats[i][j] != '\0'; j++) {
                    if (seats[i][j] == '0') {
                        left++;
                    }
                }
                if (found == 0) {
                    printf("\n%-6s %-12s %-12s %-6s %-9s %s\n",
                           "Code", "Origin", "Destination", "Time", "Price", "Seats left");
                    printf("---------------------------------------------------------\n");
                }
                printf("%-6s %-12s %-12s %-6s %-9d %d\n",
                       code[i], origin[i], destination[i], depTime[i], price[i], left);
                found++;
            }

            if (found == 0) {
                printf("\nThere is no matching schedule.\n");
                continue;
            }
            printf("\n%d schedule(s) found. Book a ticket now? (y/n): ", found);
            scanf(" %c", &answer);
            if (answer == 'y' || answer == 'Y') {
                book = 1;
            }
        }

        if (choice == 3) {
            book = 1;
        }

        // 5. book ticket
        if (book == 1) {
            printf("\nBus code: ");
            scanf("%9s", input);
            pick = -1;
            for (i = 0; i < n; i++) {
                if (strcmp(input, code[i]) == 0) {
                    pick = i;
                }
            }
            if (pick == -1) {
                printf("Bus not found.\n");
                continue;
            }

            left = 0;
            for (j = 0; seats[pick][j] != '\0'; j++) {
                if (seats[pick][j] == '0') {
                    left++;
                }
            }
            if (left == 0) {
                printf("Sorry, this bus is full.\n");
                continue;
            }

            printf("\nSeats (XX = booked):\n");
            for (j = 0; seats[pick][j] != '\0'; j++) {
                if (seats[pick][j] == '0') {
                    printf("%2d ", j + 1);
                } else {
                    printf("XX ");
                }
                if ((j + 1) % 4 == 0) {
                    printf("\n");
                }
            }

            printf("\nSeat number: ");
            if (scanf("%d", &seatNo) != 1 || seatNo < 1 || seatNo > (int)strlen(seats[pick])) {
                printf("Invalid seat number.\n");
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }
            if (seats[pick][seatNo - 1] == '1') {
                printf("Seat %d is already booked.\n", seatNo);
                continue;
            }
            seats[pick][seatNo - 1] = '1';

            // save all buses back to file
            fp = fopen("buses.txt", "w");
            if (fp == NULL) {
                printf("Cannot save buses.txt.\n");
                seats[pick][seatNo - 1] = '0';
                continue;
            }
            for (i = 0; i < n; i++) {
                fprintf(fp, "%s %s %s %s %d %s\n",
                        code[i], origin[i], destination[i], depTime[i], price[i], seats[i]);
            }
            fclose(fp);

            // ticket
            printf("\n===== TICKET =====\n");
            printf("Bus   : %s\n", code[pick]);
            printf("Route : %s -> %s\n", origin[pick], destination[pick]);
            printf("Time  : %s\n", depTime[pick]);
            printf("Seat  : %d\n", seatNo);
            printf("Price : %d\n", price[pick]);
            printf("==================\n");
        }
    } while (choice != 0);

    return 0;
}