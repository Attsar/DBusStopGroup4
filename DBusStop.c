#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USER_FILE "users.dat"

typedef struct {
    char username[50];
    char password[50];
    char fullName[100];
    char phone[20];
    char email[100];
} User;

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

//=== user menu functions === 
//functions here
//=======================================

//=== admin menu functions ===
//functions here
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
                // view bus schedule function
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
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                getchar();
                system("clear");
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

// Authenticates user against users.dat and launches userMenu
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

        // Clears screen after the user selects "0. Log Out"
        system("clear");
    } else {
        printf("\n***Invalid username or password***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
    }
}

void adminMenu() {
    int adminMenuChoice;
    do {
        printf("===== Admin Menu =====\n");
        printf("Logged in as Admin\n");//logged in as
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
                // manage bus schedule function
                break;

            case 2:
                // view bus schedule function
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