#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
                printf("***Menu option invalid, please select another***\n"
                       "-Press enter to continue-\n");
                getchar();
                getchar();
                system("clear");
                break;
        }

    } while (adminMenuChoice != 0); // loops the menu as long as it's not exit
}