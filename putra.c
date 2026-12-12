#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUS 50
#define MAX_SEATS 10

struct Seat {
    char code[20];
    int available;
};

struct BusSeat {
    char busCode[20];
    struct Seat seats[MAX_SEATS];
};

struct SalesRecord {
    char busCode[20];
    int soldTickets;
    int ticketPrice;
};

struct BusSchedule {
    char busCode[20];
    char origin[30];
    char destination[30];
    int departHour;
    int departMinute;
    int price;
};

void clearInputBuffer(void);
int isAllDigits(const char text[]);
int stringToInt(const char text[]);
int indexToSeatCode(int index, char outCode[], int outSize);
int parseTimeToken(const char token[], FILE *fp, int *hour, int *minute);

int loadSeats(struct BusSeat buses[]);
int loadSales(struct SalesRecord list[]);
int loadSchedules(struct BusSchedule schedules[]);
int saveSchedules(struct BusSchedule schedules[], int total);

void viewSeatLayout(void);
void ticketSalesReport(void);
void sortBusSchedules(void);

int main(void) {
    char menuInput[32];
    size_t len;
    int menu;

    do {
        printf("\n=== BUS MENU ===\n");
        printf("1. View Seat Layout\n");
        printf("2. Ticket Sales Report\n");
        printf("3. Sort Bus Schedules\n");
        printf("0. Exit\n");
        printf("Choose option: ");

        if (fgets(menuInput, sizeof(menuInput), stdin) == NULL) {
            printf("Gagal membaca input menu.\n");
            menu = -1;
            continue;
        }

        len = strcspn(menuInput, "\n");
        if (menuInput[len] == '\n') {
            menuInput[len] = '\0';
        } else {
            clearInputBuffer();
        }

        if (menuInput[0] == '\0' || isAllDigits(menuInput) == 0) {
            printf("Not a valid menu option.\n");
            menu = -1;
            continue;
        }

        menu = stringToInt(menuInput);

        if (menu == 1) {
            viewSeatLayout();
        } else if (menu == 2) {
            ticketSalesReport();
        } else if (menu == 3) {
            sortBusSchedules();
        } else if (menu == 0) {
            printf("Program finished.\n");
        } else {
            printf("Not a valid menu option.\n");
        }
    } while (menu != 0);

    return 0;
}

void clearInputBuffer(void) {
    int ch;
    while (1) {
        ch = getchar();
        if (ch == '\n' || ch == EOF) {
            break;
        }
    }
}

int isAllDigits(const char text[]) {
    int i;
    if (text[0] == '\0') {
        return 0;
    }
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            continue;
        } else {
            return 0;
        }
    }
    return 1;
}

int stringToInt(const char text[]) {
    int i;
    int result = 0;

    if (isAllDigits(text) == 0) {
        return 0;
    }

    for (i = 0; text[i] != '\0'; i++) {
        result = result * 10 + (text[i] - '0');
    }

    return result;
}

int indexToSeatCode(int index, char outCode[], int outSize) {
    char rowChar;
    int seatNum;

    if (index < 0 || index >= MAX_SEATS || outCode == NULL || outSize < 3) {
        return 0;
    }

    if (index < 5) {
        rowChar = 'A';
        seatNum = index + 1;
    } else {
        rowChar = 'B';
        seatNum = index - 4;
    }

    outCode[0] = rowChar;
    outCode[1] = (char)('0' + seatNum);
    outCode[2] = '\0';
    return 1;
}

int parseTimeToken(const char token[], FILE *fp, int *hour, int *minute) {
    int i = 0;
    int colonPos = -1;
    int h = 0;
    int m = 0;

    while (token[i] != '\0') {
        if (token[i] == ':') {
            colonPos = i;
            break;
        }
        i++;
    }

    if (colonPos > 0) {
        char leftPart[16];
        char rightPart[16];
        int j;
        int k = 0;

        if (colonPos >= 16) {
            return 0;
        }
        for (j = 0; j < colonPos; j++) {
            leftPart[j] = token[j];
        }
        leftPart[colonPos] = '\0';

        j = colonPos + 1;
        while (token[j] != '\0' && k < 15) {
            rightPart[k] = token[j];
            j++;
            k++;
        }
        rightPart[k] = '\0';

        if (isAllDigits(leftPart) == 1 && isAllDigits(rightPart) == 1) {
            h = stringToInt(leftPart);
            m = stringToInt(rightPart);
            if (h >= 0 && h <= 23 && m >= 0 && m <= 59) {
                *hour = h;
                *minute = m;
                return 1;
            }
        }
        return 0;
    }

    if (isAllDigits(token) == 1) {
        int val = stringToInt(token);
        if (val >= 0 && val <= 23) {
            if (fscanf(fp, "%d", &m) == 1 && m >= 0 && m <= 59) {
                *hour = val;
                *minute = m;
                return 1;
            }
        } else if (val >= 0 && val <= 2359) {
            h = val / 100;
            m = val % 100;
            if (h >= 0 && h <= 23 && m >= 0 && m <= 59) {
                *hour = h;
                *minute = m;
                return 1;
            }
        }
    }

    return 0;
}

int loadSeats(struct BusSeat buses[]) {
    FILE *f_seat;
    int totalBus = 0;
    int seatCount;
    int j;
    char expectedCode[20];

    f_seat = fopen("seat_layout.txt", "r");
    if (f_seat == NULL) {
        f_seat = fopen("seat_layout.txt", "w");
        if (f_seat == NULL) {
            printf("Failed to open or create seat_layout.txt\n");
            return 0;
        }
        fprintf(f_seat, "BUS01 10 A1 1 A2 0 A3 1 A4 1 A5 0 B1 1 B2 0 B3 1 B4 1 B5 1\n");
        fprintf(f_seat, "BUS02 10 A1 1 A2 1 A3 0 A4 1 A5 1 B1 0 B2 1 B3 1 B4 1 B5 1\n");
        fclose(f_seat);

        f_seat = fopen("seat_layout.txt", "r");
        if (f_seat == NULL) {
            printf("Failed to open seat_layout.txt\n");
            return 0;
        }
    }

    while (totalBus < MAX_BUS && fscanf(f_seat, "%s %d", buses[totalBus].busCode, &seatCount) == 2) {
        int valid = 1;
        if (seatCount != MAX_SEATS) {
            valid = 0;
        }
        for (j = 0; j < MAX_SEATS && valid == 1; j++) {
            if (fscanf(f_seat, "%s %d", buses[totalBus].seats[j].code,
                       &buses[totalBus].seats[j].available) != 2) {
                valid = 0;
                break;
            }
            if (indexToSeatCode(j, expectedCode, sizeof(expectedCode)) == 1) {
                if (strcmp(buses[totalBus].seats[j].code, expectedCode) != 0) {
                    strcpy(buses[totalBus].seats[j].code, expectedCode);
                }
            }
        }
        if (valid == 0) {
            break;
        }
        totalBus++;
    }

    fclose(f_seat);
    return totalBus;
}

int loadSales(struct SalesRecord list[]) {
    FILE *f_sales;
    int total = 0;

    f_sales = fopen("ticket_sales.txt", "r");
    if (f_sales == NULL) {
        f_sales = fopen("ticket_sales.txt", "w");
        if (f_sales == NULL) {
            printf("Failed to open or create ticket_sales.txt\n");
            return 0;
        }
        fprintf(f_sales, "BUS01 3 150000\n");
        fprintf(f_sales, "BUS02 2 120000\n");
        fclose(f_sales);

        f_sales = fopen("ticket_sales.txt", "r");
        if (f_sales == NULL) {
            printf("Failed to open ticket_sales.txt\n");
            return 0;
        }
    }

    while (total < MAX_BUS && fscanf(f_sales, "%s %d %d",
                                      list[total].busCode,
                                      &list[total].soldTickets,
                                      &list[total].ticketPrice) == 3) {
        total++;
    }

    fclose(f_sales);
    return total;
}

int loadSchedules(struct BusSchedule schedules[]) {
    FILE *f_sched;
    int total = 0;
    char timeToken[32];

    f_sched = fopen("bus_schedules.txt", "r");
    if (f_sched == NULL) {
        f_sched = fopen("bus_schedules.txt", "w");
        if (f_sched == NULL) {
            printf("Failed to open or create bus_schedules.txt\n");
            return 0;
        }
        fprintf(f_sched, "BUS01 Bandung Jakarta 14 0 150000\n");
        fprintf(f_sched, "BUS02 Bandung Surabaya 8 0 250000\n");
        fprintf(f_sched, "BUS03 Bandung Semarang 10 30 180000\n");
        fclose(f_sched);

        f_sched = fopen("bus_schedules.txt", "r");
        if (f_sched == NULL) {
            printf("Failed to open bus_schedules.txt\n");
            return 0;
        }
    }

    while (total < MAX_BUS &&
           fscanf(f_sched, "%s %s %s %s",
                  schedules[total].busCode,
                  schedules[total].origin,
                  schedules[total].destination,
                  timeToken) == 4) {
        if (parseTimeToken(timeToken, f_sched,
                           &schedules[total].departHour,
                           &schedules[total].departMinute) == 1 &&
            fscanf(f_sched, "%d", &schedules[total].price) == 1) {
            total++;
        } else {
            break;
        }
    }

    fclose(f_sched);

    if (total == 0) {
        f_sched = fopen("bus_schedules.txt", "w");
        if (f_sched != NULL) {
            fprintf(f_sched, "BUS01 Bandung Jakarta 14 0 150000\n");
            fprintf(f_sched, "BUS02 Bandung Surabaya 8 0 250000\n");
            fprintf(f_sched, "BUS03 Bandung Semarang 10 30 180000\n");
            fclose(f_sched);

            f_sched = fopen("bus_schedules.txt", "r");
            if (f_sched != NULL) {
                while (total < MAX_BUS &&
                       fscanf(f_sched, "%s %s %s %d %d %d",
                              schedules[total].busCode,
                              schedules[total].origin,
                              schedules[total].destination,
                              &schedules[total].departHour,
                              &schedules[total].departMinute,
                              &schedules[total].price) == 6) {
                    total++;
                }
                fclose(f_sched);
            }
        }
    }

    return total;
}

int saveSchedules(struct BusSchedule schedules[], int total) {
    FILE *f_sched;
    int i;

    f_sched = fopen("bus_schedules.txt", "w");
    if (f_sched == NULL) {
        printf("Failed to save bus_schedules.txt\n");
        return 0;
    }

    for (i = 0; i < total; i++) {
        fprintf(f_sched, "%s %s %s %d %d %d\n",
                schedules[i].busCode,
                schedules[i].origin,
                schedules[i].destination,
                schedules[i].departHour,
                schedules[i].departMinute,
                schedules[i].price);
    }

    fclose(f_sched);
    return 1;
}

void viewSeatLayout(void) {
    struct BusSeat buses[MAX_BUS];
    int totalBus;
    int i, j;

    totalBus = loadSeats(buses);
    if (totalBus == 0) {
        printf("\nNo seat layout data found in seat_layout.txt.\n");
        return;
    }

    printf("\n================ VIEW SEAT LAYOUT ================\n");
    for (i = 0; i < totalBus; i++) {
        printf("Bus: %s\n", buses[i].busCode);

        printf("  Available seats  : ");
        for (j = 0; j < MAX_SEATS; j++) {
            if (buses[i].seats[j].available == 1) {
                printf("%s ", buses[i].seats[j].code);
            }
        }
        printf("\n");

        printf("  Unavailable seats: ");
        for (j = 0; j < MAX_SEATS; j++) {
            if (buses[i].seats[j].available != 1) {
                printf("%s ", buses[i].seats[j].code);
            }
        }
        printf("\n--------------------------------------------------\n");
    }
}

void ticketSalesReport(void) {
    struct SalesRecord list[MAX_BUS];
    int total;
    int totalTickets = 0;
    int totalRevenue = 0;
    int activeTransactions = 0;
    int transactionTotal;
    int i;

    total = loadSales(list);
    printf("\n================ TICKET SALES REPORT ================\n");
    for (i = 0; i < total; i++) {
        transactionTotal = list[i].soldTickets * list[i].ticketPrice;
        totalRevenue = totalRevenue + transactionTotal;
        totalTickets = totalTickets + list[i].soldTickets;
        if (list[i].soldTickets > 0) {
            activeTransactions++;
        }
        printf("%s | Sold: %d | Price: Rp %d | Subtotal: Rp %d\n",
               list[i].busCode,
               list[i].soldTickets,
               list[i].ticketPrice,
               transactionTotal);
    }

    printf("-----------------------------------------------------\n");
    printf("Total Sold Tickets  : %d\n", totalTickets);
    printf("Total Revenue       : Rp %d\n", totalRevenue);
    printf("Active Transactions : %d\n", activeTransactions);
    printf("=====================================================\n");
}

void sortBusSchedules(void) {
    struct BusSchedule buses[MAX_BUS];
    struct BusSchedule temp;
    char inputBuf[32];
    size_t len;
    int total = 0;
    int criteria = 0;
    int order = 0;
    int validInput = 0;
    int i, j;

    total = loadSchedules(buses);
    if (total == 0) {
        printf("No bus schedule data to sort.\n");
        return;
    }

    while (validInput == 0) {
        printf("\nSort by: 1. Time | 2. Price -> ");
        if (fgets(inputBuf, sizeof(inputBuf), stdin) != NULL) {
            len = strcspn(inputBuf, "\n");
            if (inputBuf[len] == '\n') {
                inputBuf[len] = '\0';
            } else {
                clearInputBuffer();
            }
            if (isAllDigits(inputBuf) == 1) {
                criteria = stringToInt(inputBuf);
            } else {
                criteria = 0;
            }
        }

        printf("Order  : 1. Ascending | 2. Descending -> ");
        if (fgets(inputBuf, sizeof(inputBuf), stdin) != NULL) {
            len = strcspn(inputBuf, "\n");
            if (inputBuf[len] == '\n') {
                inputBuf[len] = '\0';
            } else {
                clearInputBuffer();
            }
            if (isAllDigits(inputBuf) == 1) {
                order = stringToInt(inputBuf);
            } else {
                order = 0;
            }
        }

        if ((criteria == 1 || criteria == 2) && (order == 1 || order == 2)) {
            validInput = 1;
        } else {
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }

    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - 1 - i; j++) {
            int shouldSwap = 0;
            int timeA = buses[j].departHour * 60 + buses[j].departMinute;
            int timeB = buses[j + 1].departHour * 60 + buses[j + 1].departMinute;

            if (criteria == 1) {
                if (order == 1 && timeA > timeB) {
                    shouldSwap = 1;
                } else if (order == 2 && timeA < timeB) {
                    shouldSwap = 1;
                }
            } else {
                if (order == 1 && buses[j].price > buses[j + 1].price) {
                    shouldSwap = 1;
                } else if (order == 2 && buses[j].price < buses[j + 1].price) {
                    shouldSwap = 1;
                }
            }

            if (shouldSwap == 1) {
                temp = buses[j];
                buses[j] = buses[j + 1];
                buses[j + 1] = temp;
            }
        }
    }

    saveSchedules(buses, total);

    printf("\n================ SORTED BUS SCHEDULES ================\n");
    for (i = 0; i < total; i++) {
        printf("%d. %s | %s -> %s | Time: %02d:%02d | Price: Rp %d\n",
               i + 1,
               buses[i].busCode,
               buses[i].origin,
               buses[i].destination,
               buses[i].departHour,
               buses[i].departMinute,
               buses[i].price);
    }
}