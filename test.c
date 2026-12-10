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

// Function prototypes (copy these to the top of your main file when integrating)
void clearInputBuffer();
void readString(char *buffer, int size);
int isUsernameTaken(const char *username);
void registerUser();

// Clears leftover '\n' from scanf("%d", &mainChoice) in your main menu
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Safely reads multi-word strings (such as Full Name) and strips trailing '\n'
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

// Scans users.dat in binary read mode ("rb") to prevent duplicate usernames
int isUsernameTaken(const char *username) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (fp == NULL) {
        return 0; // File does not exist yet, so username is available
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

// Standalone registration function ready for switch case 1 in your main()
void registerUser() {
    User newUser = {0}; // Zero-initialize all bytes for clean binary storage

    // Flush '\n' left in stdin by scanf("%d", &mainChoice)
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

    // Open in binary append mode ("ab") to add new users without overwriting existing ones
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

// =========================================================================
// TEMPORARY TEST SECTION (Do not copy below this line when integrating)
// =========================================================================
void viewUsersTest() {
    clearInputBuffer();
    system("clear");

    FILE *fp = fopen(USER_FILE, "rb");
    if (fp == NULL) {
        printf("***No users registered yet***\n"
               "-Press enter to continue-\n");
        getchar();
        system("clear");
        return;
    }

    User temp;
    int count = 0;
    printf("===== Registered Users (users.dat) =====\n");
    while (fread(&temp, sizeof(User), 1, fp) == 1) {
        count++;
        printf("%d. Username: %s | Name: %s | Phone: %s | Email: %s\n",
               count, temp.username, temp.fullName, temp.phone, temp.email);
    }
    fclose(fp);

    if (count == 0) {
        printf("Database is empty.\n");
    }

    printf("\n-Press enter to continue-\n");
    getchar();
    system("clear");
}

int main() {
    int testChoice;
    do {
        printf("===== Registration Test Menu =====\n");
        printf("1. Register New User\n"
               "2. Verify Saved Users (Test Helper)\n"
               "0. Exit Test\n");
        printf("Select a menu: ");
        scanf("%d", &testChoice);

        switch (testChoice) {
            case 1:
                registerUser();
                break;
            case 2:
                viewUsersTest();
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
    } while (testChoice != 0);

    return 0;
}