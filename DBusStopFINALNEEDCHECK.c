#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 10
#define MAX_DATA 100
#define ADMIN_FEE 5000
#define ADMINPASS "admin"
#define ADMINUSER "admin"

char seatList[10][5] = {
    "A1", "A2", "A3", "A4", "A5",
    "B1", "B2", "B3", "B4", "B5"
};

struct User {
    char username[50];
    char password[50];
    char fullName[100];
    char phone[20];
    char email[100];
};

struct Schedule {
    char busCode[15];
    char originCity[50];
    char destinationCity[50];
    int depHour;
    int depMinute;
    int ticketPrice;
    int seats[10]; // 0 = available, 1 = booked
};

struct Booking {
    char bookingId[20];
    char username[50];
    char busCode[15];
    char seatCode[5];
    int ticketPrice;
    char status[15]; // "ACTIVE" or "CANCELLED"
};

//=============== Function prototypes ===============
//=== int main functions ===
int isUsernameTaken(char username[]);
void registerUser();
void loginUser();
void loginAdmin();
void userMenu(struct User currentUser);
void adminMenu();
//=======================================

//=== file functions ===
int loadSchedules(struct Schedule list[]);
void saveSchedules(struct Schedule list[], int count);
int loadBookings(struct Booking list[]);
void saveBookings(struct Booking list[], int count);
int isBusCodeTaken(char busCode[]);
int countAvailableSeats(struct Schedule s);
void displayScheduleTable(struct Schedule list[], int count);
//=======================================

//=== shared functions ===
void viewSchedules();
void searchBusSchedule();
//=======================================

//=== user menu functions ===
void bookTicket(struct User currentUser);
void bookingHistory(struct User currentUser);
void cancelBookingUser(struct User currentUser);
//=======================================

//=== admin menu functions ===
void manageBusSchedule();
    void addSchedule();
    void editSchedule();
    void deleteSchedule();
void viewSeatLayout();
    int releaseSeat(char targetBusCode[], char targetSeatCode[]);
void cancelPassengerBooking();
void ticketSalesReport();
void sortBusSchedules();
//=======================================

int main() {
    int mainChoice;
    do {
        printf("===== Bus Stop Menu =====\n");
        printf("1. Register New User\n"
               "2. Login As User\n"
               "3. Login As Admin\n"
               "0. Exit\n");
        printf("Select a menu: ");
        scanf("%d", &mainChoice);
        getchar();

        switch (mainChoice) {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                loginAdmin();
                break;

            case 0:
                break;

            default:
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }

    } while (mainChoice != 0);

    return 0;
}

void userMenu(struct User currentUser) {
    int userMenuChoice;
    do {
        printf("===== User Menu =====\n");
        printf("Logged in as: %s\n", currentUser.fullName);
        printf("1. Search Bus Schedule\n"
               "2. View Bus Schedule\n"
               "3. Book Ticket\n"
               "4. Booking History\n"
               "5. Cancel Booking\n"
               "0. Log Out\n");
        printf("Select a menu: ");
        scanf("%d", &userMenuChoice);
        getchar();

        switch (userMenuChoice) {
            case 1:
                searchBusSchedule();
                break;

            case 2:
                viewSchedules();
                break;

            case 3:
                bookTicket(currentUser);
                break;

            case 4:
                bookingHistory(currentUser);
                break;

            case 5:
                cancelBookingUser(currentUser);
                break;

            case 0:
                break;

            default:
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }

    } while (userMenuChoice != 0);
}

int isUsernameTaken(char username[]) {
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    struct User existingUser;
    while (fgets(existingUser.username, sizeof(existingUser.username), fp) != NULL) {
        existingUser.username[strcspn(existingUser.username, "\n")] = '\0';

        fgets(existingUser.password, sizeof(existingUser.password), fp);
        existingUser.password[strcspn(existingUser.password, "\n")] = '\0';

        fgets(existingUser.fullName, sizeof(existingUser.fullName), fp);
        existingUser.fullName[strcspn(existingUser.fullName, "\n")] = '\0';

        fgets(existingUser.phone, sizeof(existingUser.phone), fp);
        existingUser.phone[strcspn(existingUser.phone, "\n")] = '\0';

        fgets(existingUser.email, sizeof(existingUser.email), fp);
        existingUser.email[strcspn(existingUser.email, "\n")] = '\0';

        if (strcmp(existingUser.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void registerUser() {
    struct User newUser;

    system("cls");
    printf("===== Register New User =====\n");

    printf("Enter Username     : ");
    fgets(newUser.username, sizeof(newUser.username), stdin);
    newUser.username[strcspn(newUser.username, "\n")] = '\0';

    if (strlen(newUser.username) == 0) {
        printf("\n***Username cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    if (isUsernameTaken(newUser.username)) {
        printf("\n***Username '%s' is already taken***\n"
               "-Press enter to continue-\n", newUser.username);
        getchar();
        system("cls");
        return;
    }

    printf("Enter Password     : ");
    fgets(newUser.password, sizeof(newUser.password), stdin);
    newUser.password[strcspn(newUser.password, "\n")] = '\0';

    printf("Enter Full Name    : ");
    fgets(newUser.fullName, sizeof(newUser.fullName), stdin);
    newUser.fullName[strcspn(newUser.fullName, "\n")] = '\0';

    printf("Enter Phone Number : ");
    fgets(newUser.phone, sizeof(newUser.phone), stdin);
    newUser.phone[strcspn(newUser.phone, "\n")] = '\0';

    printf("Enter Email        : ");
    fgets(newUser.email, sizeof(newUser.email), stdin);
    newUser.email[strcspn(newUser.email, "\n")] = '\0';

    if (strlen(newUser.password) == 0 || strlen(newUser.fullName) == 0 ||
        strlen(newUser.phone) == 0 || strlen(newUser.email) == 0) {
        printf("\n***All fields are required and cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    FILE *fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("\n***Error: Could not open user database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    fprintf(fp, "%s\n%s\n%s\n%s\n%s\n",
            newUser.username,
            newUser.password,
            newUser.fullName,
            newUser.phone,
            newUser.email);
    fclose(fp);

    printf("\n***Registration successful for %s!***\n"
           "-Press enter to continue-\n", newUser.fullName);
    getchar();
    system("cls");
}

void loginUser() {
    char inputUsername[50];
    char inputPassword[50];
    struct User tempUser;
    struct User loggedInUser;
    int isAuthenticated = 0;
    int attempts = 3;

    while (attempts > 0 && isAuthenticated == 0) {
        system("cls");
        printf("===== Login As User =====\n");

        printf("Enter Username : ");
        fgets(inputUsername, sizeof(inputUsername), stdin);
        inputUsername[strcspn(inputUsername, "\n")] = '\0';

        printf("Enter Password : ");
        fgets(inputPassword, sizeof(inputPassword), stdin);
        inputPassword[strcspn(inputPassword, "\n")] = '\0';

        FILE *fp = fopen("users.txt", "r");
        if (fp == NULL) {
            printf("\n***No registered users found. Please register first***\n"
                   "-Press enter to continue-\n");
            getchar();
            system("cls");
            return;
        }

        while (fgets(tempUser.username, sizeof(tempUser.username), fp) != NULL) {
            tempUser.username[strcspn(tempUser.username, "\n")] = '\0';

            fgets(tempUser.password, sizeof(tempUser.password), fp);
            tempUser.password[strcspn(tempUser.password, "\n")] = '\0';

            fgets(tempUser.fullName, sizeof(tempUser.fullName), fp);
            tempUser.fullName[strcspn(tempUser.fullName, "\n")] = '\0';

            fgets(tempUser.phone, sizeof(tempUser.phone), fp);
            tempUser.phone[strcspn(tempUser.phone, "\n")] = '\0';

            fgets(tempUser.email, sizeof(tempUser.email), fp);
            tempUser.email[strcspn(tempUser.email, "\n")] = '\0';

            if (strcmp(tempUser.username, inputUsername) == 0 &&
                strcmp(tempUser.password, inputPassword) == 0) {
                isAuthenticated = 1;
                loggedInUser = tempUser;
                break;
            }
        }
        fclose(fp);

        if (isAuthenticated == 1) {
            printf("\n***Login successful! Welcome, %s***\n"
                   "-Press enter to continue-\n", loggedInUser.fullName);
            getchar();
            system("cls");

            userMenu(loggedInUser);
            system("cls");
        } else {
            attempts--;
            printf("\n***Invalid username or password***\n");
            if (attempts == 0) {
                printf("Maximum login attempts reached!\n");
            } else {
                printf("Login failed! Attempts remaining: %d\n", attempts);
            }
            printf("-Press enter to continue-\n");
            getchar();
            system("cls");
        }
    }
}

void adminMenu() {
    system("cls");
    int adminMenuChoice;
    do {
        printf("===== Admin Menu =====\n");
        printf("Logged in as Admin\n");
        printf("1. Manage Bus Schedule\n"
               "2. View Bus Schedule\n"
               "3. View Seat Layout\n"
               "4. Cancel Passenger Booking\n"
               "5. Ticket Sales Report\n"
               "6. Sort Bus Schedules\n"
               "7. Search Bus Schedules\n"
               "0. Log Out\n");
        printf("Select a menu: ");
        scanf("%d", &adminMenuChoice);
        getchar();

        switch (adminMenuChoice) {
            case 1:
                manageBusSchedule();
                break;

            case 2:
                viewSchedules();
                break;

            case 3:
                viewSeatLayout();
                break;

            case 4:
                cancelPassengerBooking();
                break;

            case 5:
                ticketSalesReport();
                break;

            case 6:
                sortBusSchedules();
                break;

            case 7:
                searchBusSchedule();
                break;

            case 0:
                system("cls");
                break;

            default:
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }

    } while (adminMenuChoice != 0);
}

void loginAdmin() {
    char inputUser[50], inputPass[50];
    int attempts = 3, isFound = 0;
    while (attempts > 0 && isFound == 0) {
        system("cls");
        printf("--- ADMIN LOGIN ---\n");
        printf("Username: ");
        fgets(inputUser, 50, stdin);
        inputUser[strcspn(inputUser, "\n")] = '\0';

        printf("Password: ");
        fgets(inputPass, 50, stdin);
        inputPass[strcspn(inputPass, "\n")] = '\0';

        if (strcmp(inputUser, ADMINUSER) == 0 &&
            strcmp(inputPass, ADMINPASS) == 0) {
            isFound = 1;
        }

        if (isFound == 1) {
            printf("Login successful! Welcome, Admin.\n");
            printf("-Press enter to continue-\n");
            getchar();
            system("cls");
            adminMenu();
        } else {
            attempts--;
            printf("\n***Invalid username or password***\n");
            if (attempts == 0) {
                printf("Maximum login attempts reached!\n");
            } else {
                printf("Login failed! Attempts remaining: %d\n", attempts);
            }
            printf("-Press enter to continue-\n");
            getchar();
            system("cls");
        }
    }
}

int loadSchedules(struct Schedule list[]) {
    FILE *fp = fopen("schedules.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int count = 0;
    while (count < MAX_DATA && fgets(list[count].busCode, sizeof(list[count].busCode), fp) != NULL) {
        list[count].busCode[strcspn(list[count].busCode, "\n")] = '\0';

        fgets(list[count].originCity, sizeof(list[count].originCity), fp);
        list[count].originCity[strcspn(list[count].originCity, "\n")] = '\0';

        fgets(list[count].destinationCity, sizeof(list[count].destinationCity), fp);
        list[count].destinationCity[strcspn(list[count].destinationCity, "\n")] = '\0';

        fscanf(fp, "%d %d %d",
               &list[count].depHour,
               &list[count].depMinute,
               &list[count].ticketPrice);
        for (int j = 0; j < TOTAL_SEATS; j++) {
            fscanf(fp, "%d", &list[count].seats[j]);
        }

        fgetc(fp);
        count++;
    }

    fclose(fp);
    return count;
}

void saveSchedules(struct Schedule list[], int count) {
    FILE *fp = fopen("schedules.txt", "w");
    if (fp == NULL) {
        printf("\n***Error: Could not save schedule database***\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n%s\n%d %d %d",
                list[i].busCode,
                list[i].originCity,
                list[i].destinationCity,
                list[i].depHour,
                list[i].depMinute,
                list[i].ticketPrice);
        for (int j = 0; j < TOTAL_SEATS; j++) {
            fprintf(fp, " %d", list[i].seats[j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int loadBookings(struct Booking list[]) {
    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int count = 0;
    while (count < MAX_DATA && fgets(list[count].bookingId, sizeof(list[count].bookingId), fp) != NULL) {
        list[count].bookingId[strcspn(list[count].bookingId, "\n")] = '\0';

        fgets(list[count].username, sizeof(list[count].username), fp);
        list[count].username[strcspn(list[count].username, "\n")] = '\0';

        fgets(list[count].busCode, sizeof(list[count].busCode), fp);
        list[count].busCode[strcspn(list[count].busCode, "\n")] = '\0';

        fgets(list[count].seatCode, sizeof(list[count].seatCode), fp);
        list[count].seatCode[strcspn(list[count].seatCode, "\n")] = '\0';

        fscanf(fp, "%d", &list[count].ticketPrice);
        fgetc(fp);

        fgets(list[count].status, sizeof(list[count].status), fp);
        list[count].status[strcspn(list[count].status, "\n")] = '\0';

        count++;
    }

    fclose(fp);
    return count;
}

void saveBookings(struct Booking list[], int count) {
    FILE *fp = fopen("bookings.txt", "w");
    if (fp == NULL) {
        printf("\n***Error: Could not save booking database***\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n%s\n%s\n%d\n%s\n",
                list[i].bookingId,
                list[i].username,
                list[i].busCode,
                list[i].seatCode,
                list[i].ticketPrice,
                list[i].status);
    }

    fclose(fp);
}

int isBusCodeTaken(char busCode[]) {
    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, busCode) == 0) {
            return 1;
        }
    }
    return 0;
}

int countAvailableSeats(struct Schedule s) {
    int freeSeats = 0;
    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (s.seats[i] == 0) {
            freeSeats++;
        }
    }
    return freeSeats;
}

void displayScheduleTable(struct Schedule list[], int count) {
    printf("------------------------------------------------------------------------------------------\n");
    printf("%-4s | %-10s | %-18s | %-18s | %-9s | %-6s | %-10s\n",
           "No", "Bus Code", "Origin City", "Destination City", "Departure", "Seats", "Price");
    printf("------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-4d | %-10s | %-18s | %-18s | %02d:%02d     | %2d/%-3d | Rp %d\n",
               i + 1,
               list[i].busCode,
               list[i].originCity,
               list[i].destinationCity,
               list[i].depHour,
               list[i].depMinute,
               countAvailableSeats(list[i]),
               TOTAL_SEATS,
               list[i].ticketPrice);
    }
    printf("------------------------------------------------------------------------------------------\n");
}

void viewSchedules() {
    system("cls");
    printf("===== All Bus Schedules =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules found.\n"
               "\n-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    displayScheduleTable(list, count);

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

//=== user menu functions ===

void bookTicket(struct User currentUser) {
    system("cls");
    printf("===== Book Ticket =====\n");

    struct Schedule schedules[MAX_DATA];
    int schedCount = loadSchedules(schedules);

    if (schedCount <= 0) {
        printf("No bus schedules available.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    displayScheduleTable(schedules, schedCount);

    char targetBusCode[15];
    printf("Enter Bus Code to book: ");
    fgets(targetBusCode, sizeof(targetBusCode), stdin);
    targetBusCode[strcspn(targetBusCode, "\n")] = '\0';

    int busIndex = -1;
    for (int i = 0; i < schedCount; i++) {
        if (strcmp(schedules[i].busCode, targetBusCode) == 0) {
            busIndex = i;
            break;
        }
    }

    if (busIndex == -1) {
        printf("\n***Schedule with Bus Code '%s' not found***\n"
               "-Press enter to continue-\n", targetBusCode);
        getchar();
        system("cls");
        return;
    }

    if (countAvailableSeats(schedules[busIndex]) == 0) {
        printf("\n***Bus '%s' is fully booked***\n"
               "-Press enter to continue-\n", targetBusCode);
        getchar();
        system("cls");
        return;
    }

    printf("\nSeat Layout for %s (%s -> %s | %02d:%02d) - XX = Booked\n",
           schedules[busIndex].busCode,
           schedules[busIndex].originCity,
           schedules[busIndex].destinationCity,
           schedules[busIndex].depHour,
           schedules[busIndex].depMinute);

    printf("  Row A: ");
    for (int j = 0; j < 5; j++) {
        if (schedules[busIndex].seats[j] == 0) {
            printf("%s ", seatList[j]);
        } else {
            printf("XX ");
        }
    }
    printf("\n  Row B: ");
    for (int j = 5; j < TOTAL_SEATS; j++) {
        if (schedules[busIndex].seats[j] == 0) {
            printf("%s ", seatList[j]);
        } else {
            printf("XX ");
        }
    }
    printf("\n\n");

    char inputSeat[10];
    int seatIndex = -1;
    while (seatIndex == -1) {
        printf("Enter Seat Code (e.g., A1) or 0 to cancel: ");
        fgets(inputSeat, sizeof(inputSeat), stdin);
        inputSeat[strcspn(inputSeat, "\n")] = '\0';

        if (strcmp(inputSeat, "0") == 0) {
            printf("\n***Booking cancelled***\n"
                   "-Press enter to continue-\n");
            getchar();
            system("cls");
            return;
        }

        if (inputSeat[0] >= 'a' && inputSeat[0] <= 'z') {
            inputSeat[0] = inputSeat[0] - 32;
        }

        int checkIndex = -1;
        for (int i = 0; i < TOTAL_SEATS; i++) {
            if (strcmp(inputSeat, seatList[i]) == 0) {
                checkIndex = i;
                break;
            }
        }

        if (checkIndex != -1 && schedules[busIndex].seats[checkIndex] == 0) {
            seatIndex = checkIndex;
        } else {
            printf("***Seat not available or invalid, please choose another***\n");
        }
    }

    struct Booking bookings[MAX_DATA];
    int bookCount = loadBookings(bookings);

    if (bookCount >= MAX_DATA) {
        printf("\n***Error: Booking database is full***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    struct Booking newBooking;
    int idNum = bookCount + 1;
    strcpy(newBooking.bookingId, "BK000");
    newBooking.bookingId[2] = '0' + (idNum / 100);
    newBooking.bookingId[3] = '0' + ((idNum / 10) % 10);
    newBooking.bookingId[4] = '0' + (idNum % 10);

    strcpy(newBooking.username, currentUser.username);
    strcpy(newBooking.busCode, schedules[busIndex].busCode);
    strcpy(newBooking.seatCode, seatList[seatIndex]);
    newBooking.ticketPrice = schedules[busIndex].ticketPrice + ADMIN_FEE;
    strcpy(newBooking.status, "ACTIVE");

    schedules[busIndex].seats[seatIndex] = 1;
    saveSchedules(schedules, schedCount);

    bookings[bookCount] = newBooking;
    bookCount++;
    saveBookings(bookings, bookCount);

    printf("\n***Booking successful!***\n");
    printf("Booking ID : %s\n", newBooking.bookingId);
    printf("Passenger  : %s\n", currentUser.fullName);
    printf("Bus        : %s (%s -> %s, %02d:%02d)\n",
           schedules[busIndex].busCode,
           schedules[busIndex].originCity,
           schedules[busIndex].destinationCity,
           schedules[busIndex].depHour,
           schedules[busIndex].depMinute);
    printf("Seat       : %s\n", newBooking.seatCode);
    printf("Total      : Rp %d (Ticket Rp %d + Admin Fee Rp %d)\n",
           newBooking.ticketPrice, schedules[busIndex].ticketPrice, ADMIN_FEE);

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

void bookingHistory(struct User currentUser) {
    system("cls");
    printf("===== Booking History =====\n");

    struct Booking bookings[MAX_DATA];
    int bookCount = loadBookings(bookings);

    struct Schedule schedules[MAX_DATA];
    int schedCount = loadSchedules(schedules);

    int found = 0;
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf("%-4s | %-10s | %-8s | %-25s | %-6s | %-5s | %-10s | %-10s\n",
           "No", "Booking ID", "Bus", "Route", "Time", "Seat", "Total", "Status");
    printf("-----------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < bookCount; i++) {
        if (strcmp(bookings[i].username, currentUser.username) == 0) {
            found++;
            int busIndex = -1;
            for (int j = 0; j < schedCount; j++) {
                if (strcmp(schedules[j].busCode, bookings[i].busCode) == 0) {
                    busIndex = j;
                    break;
                }
            }

            char route[105];
            if (busIndex != -1) {
                strcpy(route, schedules[busIndex].originCity);
                strcat(route, " -> ");
                strcat(route, schedules[busIndex].destinationCity);

                printf("%-4d | %-10s | %-8s | %-25s | %02d:%02d  | %-5s | Rp %-7d | %-10s\n",
                       found,
                       bookings[i].bookingId,
                       bookings[i].busCode,
                       route,
                       schedules[busIndex].depHour,
                       schedules[busIndex].depMinute,
                       bookings[i].seatCode,
                       bookings[i].ticketPrice,
                       bookings[i].status);
            } else {
                strcpy(route, "N/A");

                printf("%-4d | %-10s | %-8s | %-25s | %-6s | %-5s | Rp %-7d | %-10s\n",
                       found,
                       bookings[i].bookingId,
                       bookings[i].busCode,
                       route,
                       "--:--",
                       bookings[i].seatCode,
                       bookings[i].ticketPrice,
                       bookings[i].status);
            }
        }
    }
    printf("-----------------------------------------------------------------------------------------------------\n");

    if (found == 0) {
        printf("No booking history found.\n");
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

void cancelBookingUser(struct User currentUser) {
    system("cls");
    printf("===== Cancel Booking =====\n");

    struct Booking bookings[MAX_DATA];
    int total = loadBookings(bookings);

    if (total <= 0) {
        printf("No booking records found.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    int activeCount = 0;
    printf("------------------------------------------------------------------------\n");
    printf("%-10s | %-10s | %-6s | %-10s | %-10s\n",
           "Booking ID", "Bus Code", "Seat", "Total", "Status");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        if (strcmp(bookings[i].username, currentUser.username) == 0 &&
            strcmp(bookings[i].status, "ACTIVE") == 0) {
            printf("%-10s | %-10s | %-6s | Rp %-7d | %-10s\n",
                   bookings[i].bookingId,
                   bookings[i].busCode,
                   bookings[i].seatCode,
                   bookings[i].ticketPrice,
                   bookings[i].status);
            activeCount++;
        }
    }
    printf("------------------------------------------------------------------------\n");

    if (activeCount == 0) {
        printf("You have no active bookings to cancel.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    char targetId[20];
    printf("\nEnter Booking ID to cancel: ");
    fgets(targetId, sizeof(targetId), stdin);
    targetId[strcspn(targetId, "\n")] = '\0';

    int foundIndex = -1;
    for (int i = 0; i < total; i++) {
        if (strcmp(bookings[i].bookingId, targetId) == 0 &&
            strcmp(bookings[i].username, currentUser.username) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1 || strcmp(bookings[foundIndex].status, "ACTIVE") != 0) {
        printf("\n***Active booking ID '%s' not found***\n"
               "-Press enter to continue-\n", targetId);
        getchar();
        system("cls");
        return;
    }

    if (releaseSeat(bookings[foundIndex].busCode, bookings[foundIndex].seatCode) == 0) {
        printf("***Booking cancellation failed***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    strcpy(bookings[foundIndex].status, "CANCELLED");
    saveBookings(bookings, total);

    printf("\n***Booking '%s' cancelled and seat %s (%s) is now available!***\n"
           "-Press enter to continue-\n",
           targetId, bookings[foundIndex].seatCode, bookings[foundIndex].busCode);

    getchar();
    system("cls");
}

void manageBusSchedule() {
    system("cls");
    int manageChoice;
    do {
        printf("===== Manage Bus Schedule =====\n");
        printf("1. Add Bus Schedule\n"
               "2. Edit Bus Schedule\n"
               "3. Delete Bus Schedule\n"
               "0. Back to Admin Menu\n");
        printf("Select a menu: ");
        scanf("%d", &manageChoice);
        getchar();

        switch (manageChoice) {
            case 1:
                addSchedule();
                break;

            case 2:
                editSchedule();
                break;

            case 3:
                deleteSchedule();
                break;

            case 0:
                system("cls");
                break;

            default:
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }
    } while (manageChoice != 0);
}

void addSchedule() {
    struct Schedule newSched;
    for (int i = 0; i < TOTAL_SEATS; i++) {
        newSched.seats[i] = 0;
    }

    system("cls");
    printf("===== Add New Bus Schedule =====\n");

    printf("Enter Bus Code (e.g., BUS01) : ");
    fgets(newSched.busCode, sizeof(newSched.busCode), stdin);
    newSched.busCode[strcspn(newSched.busCode, "\n")] = '\0';

    if (strlen(newSched.busCode) == 0) {
        printf("\n***Bus Code cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    if (isBusCodeTaken(newSched.busCode)==1) {
        printf("\n***Bus Code '%s' already exists***\n"
               "-Press enter to continue-\n", newSched.busCode);
        getchar();
        system("cls");
        return;
    }

    printf("Enter Origin City            : ");
    fgets(newSched.originCity, sizeof(newSched.originCity), stdin);
    newSched.originCity[strcspn(newSched.originCity, "\n")] = '\0';

    printf("Enter Destination City       : ");
    fgets(newSched.destinationCity, sizeof(newSched.destinationCity), stdin);
    newSched.destinationCity[strcspn(newSched.destinationCity, "\n")] = '\0';

    if (strlen(newSched.originCity) == 0 || strlen(newSched.destinationCity) == 0) {
        printf("\n***Origin and destination cities cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter Departure Hour (0-23)  : ");
    scanf("%d", &newSched.depHour);
    getchar();

    if (newSched.depHour < 0 || newSched.depHour > 23) {
        printf("\n***Invalid hour. Must be between 0 and 23***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter Departure Minute (0-59): ");
    scanf("%d", &newSched.depMinute);
    getchar();

    if (newSched.depMinute < 0 || newSched.depMinute > 59) {
        printf("\n***Invalid minute. Must be between 0 and 59***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter Ticket Price(Rp)       : ");
    scanf("%d", &newSched.ticketPrice);
    getchar();

    if (newSched.ticketPrice <= 0) {
        printf("\n***Invalid ticket price. Must be a positive number***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    FILE *fp = fopen("schedules.txt", "a");
    if (fp == NULL) {
        printf("\n***Error: Could not open schedule database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    fprintf(fp, "%s\n%s\n%s\n%d %d %d",
            newSched.busCode,
            newSched.originCity,
            newSched.destinationCity,
            newSched.depHour,
            newSched.depMinute,
            newSched.ticketPrice);
    for (int i = 0; i < TOTAL_SEATS; i++) {
        fprintf(fp, " %d", newSched.seats[i]);
    }
    fprintf(fp, "\n");
    fclose(fp);

    printf("\n***Schedule '%s' (%s -> %s at %02d:%02d) added!***\n"
           "-Press enter to continue-\n",
           newSched.busCode, newSched.originCity, newSched.destinationCity,
           newSched.depHour, newSched.depMinute);
    getchar();
    system("cls");
}

void editSchedule() {
    system("cls");
    printf("===== Edit Bus Schedule =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules available to edit.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    displayScheduleTable(list, count);

    char targetCode[15];
    printf("Enter Bus Code to edit: ");
    fgets(targetCode, sizeof(targetCode), stdin);
    targetCode[strcspn(targetCode, "\n")] = '\0';

    int foundIndex = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, targetCode) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("\n***Schedule with Bus Code '%s' not found***\n"
               "-Press enter to continue-\n", targetCode);
        getchar();
        system("cls");
        return;
    }

    printf("\nEditing Schedule [%s]\n", list[foundIndex].busCode);
    printf("Current Route : %s -> %s | Time: %02d:%02d | Price: %d\n\n",
           list[foundIndex].originCity,
           list[foundIndex].destinationCity,
           list[foundIndex].depHour,
           list[foundIndex].depMinute,
           list[foundIndex].ticketPrice);

    char newOrigin[50], newDest[50];
    int newHour, newMinute, newPrice;

    printf("Enter New Origin City            : ");
    fgets(newOrigin, sizeof(newOrigin), stdin);
    newOrigin[strcspn(newOrigin, "\n")] = '\0';

    printf("Enter New Destination City       : ");
    fgets(newDest, sizeof(newDest), stdin);
    newDest[strcspn(newDest, "\n")] = '\0';

    if (strlen(newOrigin) == 0 || strlen(newDest) == 0) {
        printf("\n***Fields cannot be empty. Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter New Departure Hour (0-23)  : ");
    scanf("%d", &newHour);
    getchar();

    if (newHour < 0 || newHour > 23) {
        printf("\n***Invalid hour (0-23). Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter New Departure Minute (0-59): ");
    scanf("%d", &newMinute);
    getchar();

    if (newMinute < 0 || newMinute > 59) {
        printf("\n***Invalid minute (0-59). Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    printf("Enter New Ticket Price(Rp)       : ");
    scanf("%d", &newPrice);
    getchar();

    if (newPrice <= 0) {
        printf("\n***Invalid price. Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    strcpy(list[foundIndex].originCity, newOrigin);
    strcpy(list[foundIndex].destinationCity, newDest);
    list[foundIndex].depHour = newHour;
    list[foundIndex].depMinute = newMinute;
    list[foundIndex].ticketPrice = newPrice;

    saveSchedules(list, count);
    printf("\n***Schedule '%s' updated successfully!***\n"
           "-Press enter to continue-\n", list[foundIndex].busCode);

    getchar();
    system("cls");
}

void deleteSchedule() {
    system("cls");
    printf("===== Delete Bus Schedule =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules available to delete.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    displayScheduleTable(list, count);

    char targetCode[15];
    printf("Enter Bus Code to delete: ");
    fgets(targetCode, sizeof(targetCode), stdin);
    targetCode[strcspn(targetCode, "\n")] = '\0';

    int foundIndex = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, targetCode) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("\n***Schedule with Bus Code '%s' not found***\n"
               "-Press enter to continue-\n", targetCode);
        getchar();
        system("cls");
        return;
    }

    char confirm[10];
    printf("Are you sure you want to delete '%s' (%s -> %s)? (y/n): ",
           list[foundIndex].busCode,
           list[foundIndex].originCity,
           list[foundIndex].destinationCity);
    fgets(confirm, sizeof(confirm), stdin);
    confirm[strcspn(confirm, "\n")] = '\0';

    if (strcmp(confirm, "y") == 0 || strcmp(confirm, "Y") == 0) {
        for (int i = foundIndex; i < count - 1; i++) {
            list[i] = list[i + 1];
        }
        count--;

        saveSchedules(list, count);
        printf("\n***Schedule '%s' deleted successfully!***\n", targetCode);
    } else {
        printf("\n***Deletion cancelled***\n");
    }

    printf("-Press enter to continue-\n");
    getchar();
    system("cls");
}

void viewSeatLayout() {
    system("cls");
    printf("===== View Seat Layout =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules found. Add a schedule first.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("Bus: %s (%s -> %s | %02d:%02d) - %d/%d Available\n",
               list[i].busCode,
               list[i].originCity,
               list[i].destinationCity,
               list[i].depHour,
               list[i].depMinute,
               countAvailableSeats(list[i]),
               TOTAL_SEATS);

        printf("  Row A: ");
        for (int j = 0; j < 5; j++) {
            if (list[i].seats[j] == 0) {
                printf("%s ", seatList[j]);
            } else {
                printf("XX ");
            }
        }
        printf("\n  Row B: ");
        for (int j = 5; j < TOTAL_SEATS; j++) {
            if (list[i].seats[j] == 0) {
                printf("%s ", seatList[j]);
            } else {
                printf("XX ");
            }
        }
        printf("\n--------------------------------------------------\n");
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

int releaseSeat(char targetBusCode[], char targetSeatCode[]) {
    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("***Error: Schedule database not found***\n");
        return 0;
    }

    int busIndex = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, targetBusCode) == 0) {
            busIndex = i;
            break;
        }
    }

    if (busIndex == -1) {
        printf("***Bus '%s' not found in schedules***\n", targetBusCode);
        return 0;
    }

    int seatIndex = -1;
    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (strcmp(targetSeatCode, seatList[i]) == 0) {
            seatIndex = i;
            break;
        }
    }

    if (seatIndex == -1) {
        printf("***Invalid seat code '%s'***\n", targetSeatCode);
        return 0;
    }

    if (list[busIndex].seats[seatIndex] == 0) {
        printf("***Seat %s on %s is already available***\n", targetSeatCode, targetBusCode);
        return 0;
    }

    list[busIndex].seats[seatIndex] = 0;
    saveSchedules(list, count);
    return 1;
}

void cancelPassengerBooking() {
    system("cls");
    printf("===== Cancel Passenger Booking =====\n");

    struct Booking list[MAX_DATA];
    int total = loadBookings(list);

    if (total <= 0) {
        printf("No booking records found.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    int activeCount = 0;
    printf("------------------------------------------------------------------------\n");
    printf("%-10s | %-15s | %-10s | %-6s | %-10s\n",
           "Booking ID", "Passenger", "Bus Code", "Seat", "Price");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].status, "ACTIVE") == 0) {
            printf("%-10s | %-15s | %-10s | %-6s | Rp %d\n",
                   list[i].bookingId,
                   list[i].username,
                   list[i].busCode,
                   list[i].seatCode,
                   list[i].ticketPrice);
            activeCount++;
        }
    }
    printf("------------------------------------------------------------------------\n");

    if (activeCount == 0) {
        printf("There are no active bookings to cancel.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    char targetId[20];
    printf("\nEnter Booking ID to cancel: ");
    fgets(targetId, sizeof(targetId), stdin);
    targetId[strcspn(targetId, "\n")] = '\0';

    int foundIndex = -1;
    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].bookingId, targetId) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("\n***Booking ID '%s' not found***\n"
               "-Press enter to continue-\n", targetId);
        getchar();
        system("cls");
        return;
    }

    if (strcmp(list[foundIndex].status, "ACTIVE") != 0) {
        printf("\n***Booking '%s' is already cancelled***\n"
               "-Press enter to continue-\n", targetId);
        getchar();
        system("cls");
        return;
    }

    if (releaseSeat(list[foundIndex].busCode, list[foundIndex].seatCode) == 0) {
        printf("***Booking cancellation failed***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    strcpy(list[foundIndex].status, "CANCELLED");
    saveBookings(list, total);

    printf("\n***Booking '%s' cancelled and seat %s (%s) is now available!***\n"
           "-Press enter to continue-\n",
           targetId, list[foundIndex].seatCode, list[foundIndex].busCode);

    getchar();
    system("cls");
}

void ticketSalesReport() {
    system("cls");
    printf("================ TICKET SALES REPORT ================\n");

    int totalSold = 0;
    int totalCancelled = 0;
    int totalRevenue = 0;

    struct Booking list[MAX_DATA];
    int total = loadBookings(list);

    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].status, "ACTIVE") == 0) {
            totalSold++;
            totalRevenue += list[i].ticketPrice;
        } else if (strcmp(list[i].status, "CANCELLED") == 0) {
            totalCancelled++;
        }
    }

    printf("Total Sold Tickets  : %d\n", totalSold);
    printf("Cancelled Bookings  : %d\n", totalCancelled);
    printf("Total Revenue       : Rp %d\n", totalRevenue);
    printf("=====================================================\n");

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

void sortBusSchedules() {
    system("cls");
    printf("===== Sort Bus Schedules =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules available to sort.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    int sortChoice, order;
    printf("Sort by : 1. Departure Time | 2. Ticket Price -> ");
    scanf("%d", &sortChoice);
    getchar();

    printf("Order   : 1. Ascending      | 2. Descending   -> ");
    scanf("%d", &order);
    getchar();

    if ((sortChoice != 1 && sortChoice != 2) || (order != 1 && order != 2)) {
        printf("\n***Invalid choice***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int swap = 0;

            if (sortChoice == 1) {
                int time1 = list[j].depHour * 60 + list[j].depMinute;
                int time2 = list[j + 1].depHour * 60 + list[j + 1].depMinute;

                if (order == 1 && time1 > time2) {
                    swap = 1;
                } else if (order == 2 && time1 < time2) {
                    swap = 1;
                }
            } else {
                if (order == 1 && list[j].ticketPrice > list[j + 1].ticketPrice) {
                    swap = 1;
                } else if (order == 2 && list[j].ticketPrice < list[j + 1].ticketPrice) {
                    swap = 1;
                }
            }

            if (swap == 1) {
                struct Schedule temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\nSorted Bus Schedules (%s - %s):\n",
           sortChoice == 1 ? "Departure Time" : "Ticket Price",
           order == 1 ? "Ascending" : "Descending");
    displayScheduleTable(list, count);

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

void searchBusSchedule() {
    system("cls");
    printf("===== Search Bus Schedules =====\n");

    struct Schedule list[MAX_DATA];
    int count = loadSchedules(list);

    if (count <= 0) {
        printf("No bus schedules available.\n"
               "\n-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    char searchOrigin[50];
    char searchDest[50];

    printf("Enter Origin City      : ");
    fgets(searchOrigin, sizeof(searchOrigin), stdin);
    searchOrigin[strcspn(searchOrigin, "\n")] = '\0';

    printf("Enter Destination City : ");
    fgets(searchDest, sizeof(searchDest), stdin);
    searchDest[strcspn(searchDest, "\n")] = '\0';

    if (strlen(searchOrigin) == 0 || strlen(searchDest) == 0) {
        printf("\n***Origin and destination cities cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    struct Schedule matches[MAX_DATA];
    int matchCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcasecmp(list[i].originCity, searchOrigin) == 0 &&
            strcasecmp(list[i].destinationCity, searchDest) == 0) {
            matches[matchCount] = list[i];
            matchCount++;
        }
    }

    printf("\n");
    if (matchCount == 0) {
        printf("No bus schedules found for %s -> %s.\n", searchOrigin, searchDest);
    } else {
        printf("Showing %d schedule(s) for %s -> %s:\n",
               matchCount, matches[0].originCity, matches[0].destinationCity);
        displayScheduleTable(matches, matchCount);
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}