#include <stdio.h>
#include <string.h>

struct Account {
    char username[50];
    char password[50];
    char fullName[50];
    char phone[20];
    char email[50];
};

void registerUser();
void loginUser();
void loginAdmin();
void userMenu();
void adminMenu();

int main() {
    int choice;

    do {
        printf("\n=== DBUSSTOP MAIN MENU ===\n");
        printf("1. Register User\n");
        printf("2. Login as User\n");
        printf("3. Login as Admin\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                loginAdmin();
                break;
            case 4:
                printf("Program exited. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-4.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void registerUser() {
    struct Account Member;
    FILE *fp;

    fp = fopen("user", "a");
    if (fp == NULL) {
        printf("Error user file cannot be opened\n");
        return;
    }

    printf("\n--- REGISTER USER ---\n");
    printf("Create Username : ");
    fgets(Member.username, 50, stdin);
    Member.username[strcspn(Member.username, "\n")] = '\0';

    printf("Create Password : ");
    fgets(Member.password, 50, stdin);
    Member.password[strcspn(Member.password, "\n")] = '\0';

    printf("Full Name       : ");
    fgets(Member.fullName, 50, stdin);
    Member.fullName[strcspn(Member.fullName, "\n")] = '\0';

    printf("Phone Number    : ");
    fgets(Member.phone, 20, stdin);
    Member.phone[strcspn(Member.phone, "\n")] = '\0';

    printf("Email           : ");
    fgets(Member.email, 50, stdin);
    Member.email[strcspn(Member.email, "\n")] = '\0';

    fprintf(fp, "%s\n", Member.username);
    fprintf(fp, "%s\n", Member.password);
    fprintf(fp, "%s\n", Member.fullName);
    fprintf(fp, "%s\n", Member.phone);
    fprintf(fp, "%s\n", Member.email);
    printf("Registration successful!\n");

    fclose(fp);
}

void loginUser() {
    struct Account input, file;
    int attempts = 3, isFound = 0;
    FILE *fp;

    while (attempts > 0 && isFound == 0) {
        fp = fopen("user", "r");
        if (fp == NULL) {
            printf("Error user file cannot be opened\n");
            return;
        }

        printf("\n--- USER LOGIN ---\n");
        printf("Username: ");
        fgets(input.username, 50, stdin);
        input.username[strcspn(input.username, "\n")] = '\0';

        printf("Password: ");
        fgets(input.password, 50, stdin);
        input.password[strcspn(input.password, "\n")] = '\0';

        while (fgets(file.username, 50, fp) != NULL) {
            file.username[strcspn(file.username, "\n")] = '\0';

            fgets(file.password, 50, fp);
            file.password[strcspn(file.password, "\n")] = '\0';

            fgets(file.fullName, 50, fp);
            file.fullName[strcspn(file.fullName, "\n")] = '\0';

            fgets(file.phone, 20, fp);
            file.phone[strcspn(file.phone, "\n")] = '\0';

            fgets(file.email, 50, fp);
            file.email[strcspn(file.email, "\n")] = '\0';

            if (strcmp(input.username, file.username) == 0 &&
                strcmp(input.password, file.password) == 0) {
                isFound = 1;
                break;
            }
        }

        if (isFound == 1) {
            printf("Login successful! Welcome, %s.\n", file.fullName);
        } else {
            attempts--;
            if (attempts == 0) {
                printf("Maximum login attempts reached!\n");
            } else {
                printf("Login failed! Attempts remaining: %d\n", attempts);
            }
        }

        fclose(fp);

        if (isFound == 1) {
            userMenu();
        }
    }
}

void loginAdmin() {
    struct Account input, file;
    int attempts = 3, isFound = 0;
    FILE *fp;

    while (attempts > 0 && isFound == 0) {
        fp = fopen("admin", "r");
        if (fp == NULL) {
            fp = fopen("admin", "w");
            fprintf(fp, "admin\n");
            fprintf(fp, "admin baik hati\n");
            fclose(fp);

            fp = fopen("admin", "r");
        }

        printf("--- ADMIN LOGIN ---\n");
        printf("Username: ");
        fgets(input.username, 50, stdin);
        input.username[strcspn(input.username, "\n")] = '\0';

        printf("Password: ");
        fgets(input.password, 50, stdin);
        input.password[strcspn(input.password, "\n")] = '\0';

        while (fgets(file.username, 50, fp) != NULL) {
            file.username[strcspn(file.username, "\n")] = '\0';

            fgets(file.password, 50, fp);
            file.password[strcspn(file.password, "\n")] = '\0';

            if (strcmp(input.username, file.username) == 0 &&
                strcmp(input.password, file.password) == 0) {
                isFound = 1;
                break;
            }
        }

        if (isFound == 1) {
            printf("Login successful! Welcome, Admin.\n");
        } else {
            attempts--;
            if (attempts == 0) {
                printf("Maximum login attempts reached!\n");
            } else {
                printf("Login failed! Attempts remaining: %d\n", attempts);
            }
        }

        fclose(fp);

        if (isFound == 1) {
            adminMenu();
        }
    }
}

void userMenu() {
    int choice;

    do {
        printf("\n=== DBUSSTOP USER MENU ===\n");
        printf("1. Search Bus Schedule\n");
        printf("2. View Bus Schedule List\n");
        printf("3. Book Bus Ticket\n");
        printf("4. View Booking History\n");
        printf("5. Cancel Booking\n");
        printf("6. Logout\n");
        printf("Choose an option (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("-> Search Bus Schedule\n");
                break;
            case 2:
                printf("-> View Bus Schedule List\n");
                break;
            case 3:
                printf("-> Book Bus Ticket\n");
                break;
            case 4:
                printf("-> View Booking History\n");
                break;
            case 5:
                printf("-> Cancel Booking\n");
                break;
            case 6:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-6.\n");
                break;
        }
    } while (choice != 6);
}

void adminMenu() {
    int choice;

    do {
        printf("\n=== DBUSSTOP ADMIN MENU ===\n");
        printf("1. Manage Bus Schedules\n");
        printf("2. View Bus Schedule List\n");
        printf("3. View Seat Layout\n");
        printf("4. Cancel Passenger Booking\n");
        printf("5. Manage Ticket Sales Report\n");
        printf("6. Sort Bus Schedules\n");
        printf("7. Search Bus Schedule\n");
        printf("8. Logout\n");
        printf("Choose an option (1-8): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("-> Manage Bus Schedules\n");
                break;
            case 2:
                printf("-> View Bus Schedule List\n");
                break;
            case 3:
                printf("-> View Seat Layout\n");
                break;
            case 4:
                printf("-> Cancel Passenger Booking\n");
                break;
            case 5:
                printf("-> Manage Ticket Sales Report\n");
                break;
            case 6:
                printf("-> Sort Bus Schedules\n");
                break;
            case 7:
                printf("-> Search Bus Schedule\n");
                break;
            case 8:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-8.\n");
                break;
        }
    } while (choice != 8);
}
