#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define USER_FILE "users.dat"
#define SCHEDULE_FILE "schedules.dat"
#define BOOKING_FILE "bookings.dat"
#define TOTAL_SEATS 10

typedef struct {
    char username[50];
    char password[50];
    char fullName[100];
    char phone[20];
    char email[100];
} User;

typedef struct {
    char busCode[15];
    char originCity[50];
    char destinationCity[50];
    char departureTime[10]; // 24-hour format "HH:MM", e.g., "08:30"
    int ticketPrice;
    int seats[TOTAL_SEATS]; // 0 = Available, 1 = Booked (0..4 = A1..A5, 5..9 = B1..B5)
} Schedule;

typedef struct {
    char bookingId[20];
    char username[50];
    char busCode[15];
    char seatCode[10];
    int ticketPrice;
    char status[15]; // "ACTIVE" or "CANCELLED"
} Booking;

// Function prototypes
//=== input functions ===
void clearInputBuffer();
void readString(char *buffer, int size);
//=======================================

//=== int main functions ===
int isUsernameTaken(const char *username);
void registerUser();
void loginUser();
void userMenu(User currentUser);
void adminMenu();
//=======================================

//=== schedule & booking helpers ===
Schedule* loadSchedulesDynamic(int *count);
void saveSchedules(Schedule *list, int count);
Booking* loadBookingsDynamic(int *count);
void saveBookings(Booking *list, int count);
int isBusCodeTaken(const char *busCode);
int countAvailableSeats(const Schedule *sched);
void indexToSeatCode(int index, char *code);
int seatCodeToIndex(const char *code);
void displayScheduleTable(Schedule *list, int count);
void viewSchedules();
//=======================================

//=== user menu functions ===
// functions here
//=======================================

//=== admin menu functions ===
void manageBusSchedule();
void addSchedule();
void editSchedule();
void deleteSchedule();
void viewSeatLayout();
int releaseSeat(const char *targetBusCode, const char *targetSeatCode);
void cancelPassengerBooking();
void ticketSalesReport();
void sortBusSchedules();
//=======================================

int main() {
    int mainChoice;
    do {
        mainChoice = -1;
        printf("===== Bus Stop Menu =====\n");
        printf("1. Register New User\n"
               "2. Login As User\n"
               "3. Login As Admin\n"
               "0. Exit\n");
        printf("Select a menu: ");
        scanf("%d", &mainChoice);

        switch (mainChoice) {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                adminMenu();
                break;

            case 0:
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("clear");
                break;
        }

    } while (mainChoice != 0); // loops the menu as long as it's not exit

    return 0;
}

// =========================================================================
// INPUT HELPER FUNCTIONS
// =========================================================================

// Clears leftover '\n' from scanf("%d", ...)
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Safely reads multi-word strings and strips trailing '\n'
void readString(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    }
}

// =========================================================================
// USER REGISTRATION, LOGIN & MENU
// =========================================================================

void userMenu(User currentUser) {
    int userMenuChoice;
    do {
        userMenuChoice = -1;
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

        switch (userMenuChoice) {
            case 1:
                // search bus schedule function
                break;

            case 2:
                viewSchedules();
                break;

            case 3:
                // book ticket function
                break;

            case 4:
                // booking history function
                break;

            case 5:
                // cancel booking function
                break;

            case 0:
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("clear");
                break;
        }

    } while (userMenuChoice != 0); // loops the menu as long as it's not exit
}

int isUsernameTaken(const char *username) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    User existingUser;
    while (fread(&existingUser, sizeof(User), 1, fp) == 1) {
        if (strcmp(existingUser.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void registerUser() {
    User newUser = {0};

    clearInputBuffer();
    system("clear");

    printf("===== Register New User =====\n");

    printf("Enter Username     : ");
    readString(newUser.username, sizeof(newUser.username));

    if (strlen(newUser.username) == 0) {
        printf("\n***Username cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    if (isUsernameTaken(newUser.username)) {
        printf("\n***Username '%s' is already taken***\n"
               "-Press enter to continue-\n", newUser.username);
        getchar();
        system("clear");
        return;
    }

    printf("Enter Password     : ");
    readString(newUser.password, sizeof(newUser.password));

    printf("Enter Full Name    : ");
    readString(newUser.fullName, sizeof(newUser.fullName));

    printf("Enter Phone Number : ");
    readString(newUser.phone, sizeof(newUser.phone));

    printf("Enter Email        : ");
    readString(newUser.email, sizeof(newUser.email));

    if (strlen(newUser.password) == 0 || strlen(newUser.fullName) == 0 ||
        strlen(newUser.phone) == 0 || strlen(newUser.email) == 0) {
        printf("\n***All fields are required and cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    FILE *fp = fopen(USER_FILE, "ab");
    if (fp == NULL) {
        printf("\n***Error: Could not open user database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    fwrite(&newUser, sizeof(User), 1, fp);
    fclose(fp);

    printf("\n***Registration successful for %s!***\n"
           "-Press enter to continue-\n", newUser.fullName);
    getchar();
    system("clear");
}

void loginUser() {
    char inputUsername[50];
    char inputPassword[50];
    User tempUser;
    User loggedInUser;
    int isAuthenticated = 0;

    clearInputBuffer();
    system("clear");

    printf("===== Login As User =====\n");
    printf("Enter Username : ");
    readString(inputUsername, sizeof(inputUsername));

    printf("Enter Password : ");
    readString(inputPassword, sizeof(inputPassword));

    FILE *fp = fopen(USER_FILE, "rb");
    if (fp == NULL) {
        printf("\n***No registered users found. Please register first***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    while (fread(&tempUser, sizeof(User), 1, fp) == 1) {
        if (strcmp(tempUser.username, inputUsername) == 0 &&
            strcmp(tempUser.password, inputPassword) == 0) {
            isAuthenticated = 1;
            loggedInUser = tempUser;
            break;
        }
    }
    fclose(fp);

    if (isAuthenticated) {
        printf("\n***Login successful! Welcome, %s***\n"
               "-Press enter to continue-\n", loggedInUser.fullName);
        getchar();
        system("clear");

        userMenu(loggedInUser);
        system("clear");
    } else {
        printf("\n***Invalid username or password***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
    }
}

// =========================================================================
// ADMIN MENU
// =========================================================================

void adminMenu() {
    clearInputBuffer();
    system("clear");

    int adminMenuChoice;
    do {
        adminMenuChoice = -1;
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
                // search bus schedule function
                break;

            case 0:
                clearInputBuffer();
                system("clear");
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("clear");
                break;
        }

    } while (adminMenuChoice != 0); // loops the menu as long as it's not exit
}

// =========================================================================
// DYNAMIC STORAGE & SEAT HELPERS
// =========================================================================

Schedule* loadSchedulesDynamic(int *count) {
    FILE *fp = fopen(SCHEDULE_FILE, "rb");
    if (fp == NULL) {
        *count = 0;
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    *count = (int)(fileSize / sizeof(Schedule));
    if (*count <= 0) {
        *count = 0;
        fclose(fp);
        return NULL;
    }

    Schedule *list = (Schedule *)malloc(*count * sizeof(Schedule));
    if (list == NULL) {
        printf("\n***Error: Memory allocation failed***\n");
        *count = 0;
        fclose(fp);
        return NULL;
    }

    size_t itemsRead = fread(list, sizeof(Schedule), *count, fp);
    *count = (int)itemsRead;
    fclose(fp);

    if (*count == 0) {
        free(list);
        return NULL;
    }

    return list;
}

void saveSchedules(Schedule *list, int count) {
    FILE *fp = fopen(SCHEDULE_FILE, "wb");
    if (fp == NULL) {
        printf("\n***Error: Could not save schedule database***\n");
        return;
    }
    if (count > 0 && list != NULL) {
        fwrite(list, sizeof(Schedule), count, fp);
    }
    fclose(fp);
}

Booking* loadBookingsDynamic(int *count) {
    FILE *fp = fopen(BOOKING_FILE, "rb");
    if (fp == NULL) {
        *count = 0;
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    *count = (int)(fileSize / sizeof(Booking));
    if (*count <= 0) {
        *count = 0;
        fclose(fp);
        return NULL;
    }

    Booking *list = (Booking *)malloc(*count * sizeof(Booking));
    if (list == NULL) {
        printf("\n***Error: Memory allocation failed***\n");
        *count = 0;
        fclose(fp);
        return NULL;
    }

    size_t itemsRead = fread(list, sizeof(Booking), *count, fp);
    *count = (int)itemsRead;
    fclose(fp);

    if (*count == 0) {
        free(list);
        return NULL;
    }

    return list;
}

void saveBookings(Booking *list, int count) {
    FILE *fp = fopen(BOOKING_FILE, "wb");
    if (fp == NULL) {
        printf("\n***Error: Could not save booking database***\n");
        return;
    }
    if (count > 0 && list != NULL) {
        fwrite(list, sizeof(Booking), count, fp);
    }
    fclose(fp);
}

int isBusCodeTaken(const char *busCode) {
    FILE *fp = fopen(SCHEDULE_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    Schedule temp;
    while (fread(&temp, sizeof(Schedule), 1, fp) == 1) {
        if (strcmp(temp.busCode, busCode) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int countAvailableSeats(const Schedule *sched) {
    int available = 0;
    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (sched->seats[i] == 0) {
            available++;
        }
    }
    return available;
}

// Converts seat array index (0..9) into "A1".."A5", "B1".."B5"
void indexToSeatCode(int index, char *code) {
    char row = (index < 5) ? 'A' : 'B';
    int num = (index % 5) + 1;
    sprintf(code, "%c%d", row, num);
}

// Converts "A1".."B5" (case-insensitive) into seat array index (0..9), or -1 if invalid
int seatCodeToIndex(const char *code) {
    if (strlen(code) != 2) {
        return -1;
    }
    char row = (char)toupper((unsigned char)code[0]);
    char col = code[1];

    if ((row != 'A' && row != 'B') || (col < '1' || col > '5')) {
        return -1;
    }
    return (row - 'A') * 5 + (col - '1');
}

void displayScheduleTable(Schedule *list, int count) {
    printf("------------------------------------------------------------------------------------------\n");
    printf("%-4s | %-10s | %-18s | %-18s | %-9s | %-6s | %-10s\n",
           "No", "Bus Code", "Origin City", "Destination City", "Departure", "Seats", "Price");
    printf("------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-4d | %-10s | %-18s | %-18s | %-9s | %2d/%-3d | Rp %d\n",
               i + 1,
               list[i].busCode,
               list[i].originCity,
               list[i].destinationCity,
               list[i].departureTime,
               countAvailableSeats(&list[i]),
               TOTAL_SEATS,
               list[i].ticketPrice);
    }
    printf("------------------------------------------------------------------------------------------\n");
}

void viewSchedules() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("clear");

    printf("===== All Bus Schedules =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules found.\n");
    } else {
        displayScheduleTable(list, count);
        free(list);
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("clear");
}

// =========================================================================
// ADMIN FEATURE 1: MANAGE BUS SCHEDULE (ADD / EDIT / DELETE)
// =========================================================================

void manageBusSchedule() {
    clearInputBuffer();
    system("clear");

    int manageChoice;
    do {
        manageChoice = -1;
        printf("===== Manage Bus Schedule =====\n");
        printf("1. Add Bus Schedule\n"
               "2. Edit Bus Schedule\n"
               "3. Delete Bus Schedule\n"
               "0. Back to Admin Menu\n");
        printf("Select a menu: ");
        scanf("%d", &manageChoice);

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
                clearInputBuffer();
                system("clear");
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("clear");
                break;
        }
    } while (manageChoice != 0);
}

void addSchedule() {
    Schedule newSched = {0}; // Automatically initializes all 10 seats to 0 (Available)

    clearInputBuffer();
    system("clear");

    printf("===== Add New Bus Schedule =====\n");

    printf("Enter Bus Code (e.g., BUS01) : ");
    readString(newSched.busCode, sizeof(newSched.busCode));

    if (strlen(newSched.busCode) == 0) {
        printf("\n***Bus Code cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    if (isBusCodeTaken(newSched.busCode)) {
        printf("\n***Bus Code '%s' already exists***\n"
               "-Press enter to continue-\n", newSched.busCode);
        getchar();
        system("clear");
        return;
    }

    printf("Enter Origin City            : ");
    readString(newSched.originCity, sizeof(newSched.originCity));

    printf("Enter Destination City       : ");
    readString(newSched.destinationCity, sizeof(newSched.destinationCity));

    printf("Enter Departure Time (HH:MM) : ");
    readString(newSched.departureTime, sizeof(newSched.departureTime));

    if (strlen(newSched.originCity) == 0 || strlen(newSched.destinationCity) == 0 ||
        strlen(newSched.departureTime) == 0) {
        printf("\n***All schedule fields are required***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    printf("Enter Ticket Price           : ");
    if (scanf("%d", &newSched.ticketPrice) != 1 || newSched.ticketPrice <= 0) {
        clearInputBuffer();
        printf("\n***Invalid ticket price. Must be a positive number***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }
    clearInputBuffer();

    FILE *fp = fopen(SCHEDULE_FILE, "ab");
    if (fp == NULL) {
        printf("\n***Error: Could not open schedule database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    fwrite(&newSched, sizeof(Schedule), 1, fp);
    fclose(fp);

    printf("\n***Schedule '%s' (%s -> %s) added with %d available seats!***\n"
           "-Press enter to continue-\n",
           newSched.busCode, newSched.originCity, newSched.destinationCity, TOTAL_SEATS);
    getchar();
    system("clear");
}

void editSchedule() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("clear");

    printf("===== Edit Bus Schedule =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules available to edit.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    displayScheduleTable(list, count);

    char targetCode[15];
    printf("Enter Bus Code to edit: ");
    readString(targetCode, sizeof(targetCode));

    int foundIndex = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, targetCode) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        free(list);
        printf("\n***Schedule with Bus Code '%s' not found***\n"
               "-Press enter to continue-\n", targetCode);
        getchar();
        system("clear");
        return;
    }

    printf("\nEditing Schedule [%s]\n", list[foundIndex].busCode);
    printf("Current Route : %s -> %s | Time: %s | Price: %d\n\n",
           list[foundIndex].originCity,
           list[foundIndex].destinationCity,
           list[foundIndex].departureTime,
           list[foundIndex].ticketPrice);

    char newOrigin[50], newDest[50], newTime[10];
    int newPrice;

    printf("Enter New Origin City            : ");
    readString(newOrigin, sizeof(newOrigin));

    printf("Enter New Destination City       : ");
    readString(newDest, sizeof(newDest));

    printf("Enter New Departure Time (HH:MM) : ");
    readString(newTime, sizeof(newTime));

    if (strlen(newOrigin) == 0 || strlen(newDest) == 0 || strlen(newTime) == 0) {
        free(list);
        printf("\n***Fields cannot be empty. Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    printf("Enter New Ticket Price           : ");
    if (scanf("%d", &newPrice) != 1 || newPrice <= 0) {
        clearInputBuffer();
        free(list);
        printf("\n***Invalid price. Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }
    clearInputBuffer();

    strcpy(list[foundIndex].originCity, newOrigin);
    strcpy(list[foundIndex].destinationCity, newDest);
    strcpy(list[foundIndex].departureTime, newTime);
    list[foundIndex].ticketPrice = newPrice;

    saveSchedules(list, count);
    printf("\n***Schedule '%s' updated successfully!***\n"
           "-Press enter to continue-\n", list[foundIndex].busCode);

    free(list);
    getchar();
    system("clear");
}

void deleteSchedule() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("clear");

    printf("===== Delete Bus Schedule =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules available to delete.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    displayScheduleTable(list, count);

    char targetCode[15];
    printf("Enter Bus Code to delete: ");
    readString(targetCode, sizeof(targetCode));

    int foundIndex = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].busCode, targetCode) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        free(list);
        printf("\n***Schedule with Bus Code '%s' not found***\n"
               "-Press enter to continue-\n", targetCode);
        getchar();
        system("clear");
        return;
    }

    char confirm[5];
    printf("Are you sure you want to delete '%s' (%s -> %s)? (y/n): ",
           list[foundIndex].busCode,
           list[foundIndex].originCity,
           list[foundIndex].destinationCity);
    readString(confirm, sizeof(confirm));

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

    free(list);
    printf("-Press enter to continue-\n");
    getchar();
    system("clear");
}

// =========================================================================
// ADMIN FEATURE 3: VIEW SEAT LAYOUT
// =========================================================================

void viewSeatLayout() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("clear");

    printf("===== View Seat Layout =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules found. Add a schedule first.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    char seatCode[5];
    for (int i = 0; i < count; i++) {
        printf("Bus: %s (%s -> %s | %s) - %d/%d Available\n",
               list[i].busCode,
               list[i].originCity,
               list[i].destinationCity,
               list[i].departureTime,
               countAvailableSeats(&list[i]),
               TOTAL_SEATS);

        // Visual 2-row bus layout ([A1] = Available, [XX] = Booked)
        printf("  Row A: ");
        for (int j = 0; j < 5; j++) {
            indexToSeatCode(j, seatCode);
            printf("%s ", list[i].seats[j] == 0 ? seatCode : "XX");
        }
        printf("\n  Row B: ");
        for (int j = 5; j < TOTAL_SEATS; j++) {
            indexToSeatCode(j, seatCode);
            printf("%s ", list[i].seats[j] == 0 ? seatCode : "XX");
        }
        printf("\n--------------------------------------------------\n");
    }

    free(list);
    printf("\n-Press enter to continue-\n");
    getchar();
    system("clear");
}

// =========================================================================
// ADMIN FEATURE 4: CANCEL PASSENGER BOOKING
// =========================================================================

// Marks a booked seat (1) back to available (0) inside schedules.dat
int releaseSeat(const char *targetBusCode, const char *targetSeatCode) {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);
    if (list == NULL || count == 0) {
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
        free(list);
        printf("***Bus '%s' not found in schedules***\n", targetBusCode);
        return 0;
    }

    int seatIndex = seatCodeToIndex(targetSeatCode);
    if (seatIndex == -1) {
        free(list);
        printf("***Invalid seat code '%s'***\n", targetSeatCode);
        return 0;
    }

    if (list[busIndex].seats[seatIndex] == 0) {
        free(list);
        printf("***Seat %s on %s is already available***\n", targetSeatCode, targetBusCode);
        return 0;
    }

    list[busIndex].seats[seatIndex] = 0;
    saveSchedules(list, count);
    free(list);
    return 1;
}

void cancelPassengerBooking() {
    int total = 0;
    Booking *list = loadBookingsDynamic(&total);

    clearInputBuffer();
    system("clear");

    printf("===== Cancel Passenger Booking =====\n");
    if (list == NULL || total == 0) {
        printf("No booking records found.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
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
        free(list);
        printf("There are no active bookings to cancel.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    char targetId[20];
    printf("\nEnter Booking ID to cancel: ");
    readString(targetId, sizeof(targetId));

    int foundIndex = -1;
    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].bookingId, targetId) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        free(list);
        printf("\n***Booking ID '%s' not found***\n"
               "-Press enter to continue-\n", targetId);
        getchar();
        system("clear");
        return;
    }

    if (strcmp(list[foundIndex].status, "ACTIVE") != 0) {
        free(list);
        printf("\n***Booking '%s' is already cancelled***\n"
               "-Press enter to continue-\n", targetId);
        getchar();
        system("clear");
        return;
    }

    if (!releaseSeat(list[foundIndex].busCode, list[foundIndex].seatCode)) {
        free(list);
        printf("***Booking cancellation failed***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    strcpy(list[foundIndex].status, "CANCELLED");
    saveBookings(list, total);

    printf("\n***Booking '%s' cancelled and seat %s (%s) is now available!***\n"
           "-Press enter to continue-\n",
           targetId, list[foundIndex].seatCode, list[foundIndex].busCode);

    free(list);
    getchar();
    system("clear");
}

// =========================================================================
// ADMIN FEATURE 5: TICKET SALES REPORT
// =========================================================================

void ticketSalesReport() {
    int totalBookings = 0;
    Booking *bookings = loadBookingsDynamic(&totalBookings);

    int totalSchedules = 0;
    Schedule *schedules = loadSchedulesDynamic(&totalSchedules);

    clearInputBuffer();
    system("clear");

    int activeTickets = 0;
    int cancelledTickets = 0;
    int totalRevenue = 0;

    if (bookings != NULL) {
        for (int i = 0; i < totalBookings; i++) {
            if (strcmp(bookings[i].status, "ACTIVE") == 0) {
                activeTickets++;
                totalRevenue += bookings[i].ticketPrice;
            } else if (strcmp(bookings[i].status, "CANCELLED") == 0) {
                cancelledTickets++;
            }
        }
    }

    printf("===== Ticket Sales Report =====\n");
    printf("Active Sold Tickets : %d\n", activeTickets);
    printf("Cancelled Tickets   : %d\n", cancelledTickets);
    printf("Total Revenue       : Rp %d\n", totalRevenue);
    printf("==================================================\n");

    if (schedules != NULL && totalSchedules > 0) {
        printf("\nBreakdown by Bus Schedule:\n");
        printf("----------------------------------------------------------\n");
        printf("%-10s | %-22s | %-10s | %-10s\n",
               "Bus Code", "Route", "Sold", "Occupancy");
        printf("----------------------------------------------------------\n");

        for (int i = 0; i < totalSchedules; i++) {
            int soldOnBus = TOTAL_SEATS - countAvailableSeats(&schedules[i]);
            char route[60];
            snprintf(route, sizeof(route), "%s -> %s",
                     schedules[i].originCity, schedules[i].destinationCity);

            printf("%-10s | %-22s | %2d/%-7d | %d%%\n",
                   schedules[i].busCode,
                   route,
                   soldOnBus,
                   TOTAL_SEATS,
                   (soldOnBus * 100) / TOTAL_SEATS);
        }
        printf("----------------------------------------------------------\n");
    }

    if (bookings != NULL) {
        free(bookings);
    }
    if (schedules != NULL) {
        free(schedules);
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("clear");
}

// =========================================================================
// ADMIN FEATURE 6: SORT BUS SCHEDULES
// =========================================================================

void sortBusSchedules() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("clear");

    printf("===== Sort Bus Schedules =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules available to sort.\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    int criteria = 0; // 1 = Departure Time, 2 = Ticket Price
    int order = 0;    // 1 = Ascending, 2 = Descending

    while (1) {
        printf("Sort by : 1. Departure Time | 2. Ticket Price -> ");
        if (scanf("%d", &criteria) != 1) {
            clearInputBuffer();
            printf("***Invalid input. Enter 1 or 2***\n\n");
            continue;
        }
        clearInputBuffer();

        printf("Order   : 1. Ascending      | 2. Descending   -> ");
        if (scanf("%d", &order) != 1) {
            clearInputBuffer();
            printf("***Invalid input. Enter 1 or 2***\n\n");
            continue;
        }
        clearInputBuffer();

        if ((criteria == 1 || criteria == 2) && (order == 1 || order == 2)) {
            break;
        }
        printf("***Invalid choice. Please enter 1 or 2***\n\n");
    }

    // Bubble sort on the dynamic array in memory
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int shouldSwap = 0;

            if (criteria == 1) {
                int cmp = strcmp(list[j].departureTime, list[j + 1].departureTime);
                if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                    shouldSwap = 1;
                }
            } else {
                if ((order == 1 && list[j].ticketPrice > list[j + 1].ticketPrice) ||
                    (order == 2 && list[j].ticketPrice < list[j + 1].ticketPrice)) {
                    shouldSwap = 1;
                }
            }

            if (shouldSwap) {
                Schedule temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\nSorted Bus Schedules (%s - %s):\n",
           criteria == 1 ? "Departure Time" : "Ticket Price",
           order == 1 ? "Ascending" : "Descending");
    displayScheduleTable(list, count);

    free(list);
    printf("\n-Press enter to continue-\n");
    getchar();
    system("clear");
}