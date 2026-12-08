#include <stdio.h>
#include <stdlib.h>

int main(){

int mainChoice;
do{
    printf("===== Bus Stop Menu =====\n");
    printf( "1. Register New User\n"
            "2. Login As User\n"
            "3. Login As Admin\n"
            "0. Exit\n");
    printf("Select a menu: ");
    scanf("%d",&mainChoice);
    
    switch(mainChoice){
        case 1 :
        //register function
        break;

        case 2 :
        //Login user function
        break;

        case 3 :
        //login admin function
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

}while(mainChoice != 0); //loops the menu as long as it's not exit

return 0;
}
