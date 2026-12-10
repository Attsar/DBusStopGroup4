#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USER_FILE "users.dat"
#define SCHEDULE_FILE "schedules.dat"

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
} Schedule;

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

//=== schedule helper functions ===
Schedule* loadSchedulesDynamic(int *count);
void saveSchedules(Schedule *list, int count);
int isBusCodeTaken(const char *busCode);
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
                system("cls");
                break;
        }

    } while (mainChoice != 0); // loops the menu as long as it's not exit

    return 0;
}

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
                system("cls");
                break;
        }

    } while (userMenuChoice != 0); // loops the menu as long as it's not exit
}

// Checks users.dat to prevent duplicate usernames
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

// Registers a new user into users.dat
void registerUser() {
    User newUser = {0};

    clearInputBuffer();
    system("cls");

    printf("===== Register New User =====\n");

    printf("Enter Username     : ");
    readString(newUser.username, sizeof(newUser.username));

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
        system("cls");
        return;
    }

    FILE *fp = fopen(USER_FILE, "ab");
    if (fp == NULL) {
        printf("\n***Error: Could not open user database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    fwrite(&newUser, sizeof(User), 1, fp);
    fclose(fp);

    printf("\n***Registration successful for %s!***\n"
           "-Press enter to continue-\n", newUser.fullName);
    getchar();
    system("cls");
}

// Authenticates user against users.dat and launches userMenu
void loginUser() {
    char inputUsername[50];
    char inputPassword[50];
    User tempUser;
    User loggedInUser;
    int isAuthenticated = 0;

    clearInputBuffer();
    system("cls");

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
        system("cls");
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
        system("cls");

        userMenu(loggedInUser);

        // Clears screen after the user selects "0. Log Out"
        system("cls");
    } else {
        printf("\n***Invalid username or password***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
    }
}

void adminMenu() {
    clearInputBuffer();
    system("cls");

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
                // view seat layout function
                break;

            case 4:
                // cancel passenger booking function
                break;

            case 5:
                // ticket sales report function
                break;

            case 6:
                // sort bus schedule function
                break;

            case 7:
                // search bus schedule function
                break;

            case 0:
                clearInputBuffer();
                system("cls");
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }

    } while (adminMenuChoice != 0); // loops the menu as long as it's not exit
}

// =========================================================================
// SCHEDULE HELPER & ADMIN MANAGEMENT FUNCTIONS
// =========================================================================

// Dynamically allocates exact memory needed for all records in schedules.dat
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

// Overwrites schedules.dat with the updated dynamic array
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

// Checks if a busCode already exists in schedules.dat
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

// Prints a formatted table of schedules
void displayScheduleTable(Schedule *list, int count) {
    printf("--------------------------------------------------------------------------------\n");
    printf("%-4s | %-10s | %-18s | %-18s | %-9s | %-10s\n",
           "No", "Bus Code", "Origin City", "Destination City", "Departure", "Price");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-4d | %-10s | %-18s | %-18s | %-9s | Rp %d\n",
               i + 1,
               list[i].busCode,
               list[i].originCity,
               list[i].destinationCity,
               list[i].departureTime,
               list[i].ticketPrice);
    }
    printf("--------------------------------------------------------------------------------\n");
}

// View all schedules (used by both Admin Menu case 2 and User Menu case 2)
void viewSchedules() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("cls");

    printf("===== All Bus Schedules =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules found.\n");
    } else {
        displayScheduleTable(list, count);
        free(list);
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("cls");
}

// Sub-menu for Admin Menu Option 1: Manage Bus Schedule (Add, Edit, Delete)
void manageBusSchedule() {
    clearInputBuffer();
    system("cls");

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
                system("cls");
                break;

            default:
                clearInputBuffer();
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                system("cls");
                break;
        }
    } while (manageChoice != 0);
}

// Add (Append) a new bus schedule to schedules.dat
void addSchedule() {
    Schedule newSched = {0};

    clearInputBuffer();
    system("cls");

    printf("===== Add New Bus Schedule =====\n");

    printf("Enter Bus Code (e.g., BUS01) : ");
    readString(newSched.busCode, sizeof(newSched.busCode));

    if (strlen(newSched.busCode) == 0) {
        printf("\n***Bus Code cannot be empty***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    if (isBusCodeTaken(newSched.busCode)) {
        printf("\n***Bus Code '%s' already exists***\n"
               "-Press enter to continue-\n", newSched.busCode);
        getchar();
        system("cls");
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
        system("cls");
        return;
    }

    printf("Enter Ticket Price           : ");
    if (scanf("%d", &newSched.ticketPrice) != 1 || newSched.ticketPrice <= 0) {
        clearInputBuffer();
        printf("\n***Invalid ticket price. Must be a positive number***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }
    clearInputBuffer();

    FILE *fp = fopen(SCHEDULE_FILE, "ab");
    if (fp == NULL) {
        printf("\n***Error: Could not open schedule database***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
        return;
    }

    fwrite(&newSched, sizeof(Schedule), 1, fp);
    fclose(fp);

    printf("\n***Schedule '%s' (%s -> %s) added successfully!***\n"
           "-Press enter to continue-\n",
           newSched.busCode, newSched.originCity, newSched.destinationCity);
    getchar();
    system("cls");
}

// Edit an existing bus schedule by Bus Code
void editSchedule() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("cls");

    printf("===== Edit Bus Schedule =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules available to edit.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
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
        system("cls");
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
        system("cls");
        return;
    }

    printf("Enter New Ticket Price           : ");
    if (scanf("%d", &newPrice) != 1 || newPrice <= 0) {
        clearInputBuffer();
        free(list);
        printf("\n***Invalid price. Edit cancelled***\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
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
    system("cls");
}

// Delete a bus schedule by Bus Code
void deleteSchedule() {
    int count = 0;
    Schedule *list = loadSchedulesDynamic(&count);

    clearInputBuffer();
    system("cls");

    printf("===== Delete Bus Schedule =====\n");
    if (list == NULL || count == 0) {
        printf("No bus schedules available to delete.\n"
               "-Press enter to continue-\n");
        getchar();
        system("cls");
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
        system("cls");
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
    system("cls");
}