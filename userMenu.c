#include <stdio.h>
#include <stdlib.h>

int main(){

int userMenuChoice;
do{
    printf("===== User Menu =====\n");
    printf( "1. Search Bus Schedule\n"
            "2. View Bus Schedule\n"
            "3. Book Ticket\n"
            "4. Booking History\n"
            "5. Cancel Booking\n"
            "0. Log Out\n");
    printf("Select a menu: ");
    scanf("%d",&userMenuChoice);
    
    switch(userMenuChoice){
        case 1 :
        //search bus schedule function
        break;

        case 2 :
        //view bus schedule function
        break;

        case 3 :
        //book ticket function
        break;

        case 4 :
        //booking history function
        break;

        case 5 :
        //cancel booking function
        break;

        case 0 :
        break;
        
        default :
        printf("***Menu option invalid, please select another***\n"
                "-Press enter to continue-\n");
        getchar();getchar();
        system("clear");
        break;
        
    }

}while(userMenuChoice != 0); //loops the menu as long as it's not exit

return 0;
}
