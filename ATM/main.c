
#include <stdio.h>
#include <stdlib.h>

// Function declarations
void showWelcome();
void showMenu();

int main()
{
    showWelcome();

    printf("\nPress ENTER to continue...");
    getchar();

    showMenu();

    return 0;
}

// Welcome screen
void showWelcome()
{
    printf("\n");
    printf("====================================\n");
    printf("                                    \n");
    printf("          WELCOME TO C BANK         \n");
    printf("          YOUR TRUSTED BANK         \n");
    printf("                                    \n");
    printf("====================================\n");
}

// ATM Menu
void showMenu()
{
    int choice;

    do
    {
        printf("\n");
        printf("========== C BANK ATM ==============\n");
        printf("                                    \n");
        printf("  1. Check Balance                 \n");
        printf("  2. Deposit Money                 \n");
        printf("  3. Withdraw Money                \n");
        printf("  4. Transaction History           \n");
        printf("  5. Change PIN                    \n");
        printf("  6. Mini Statement                \n");
        printf("  7. Exit                          \n");
        printf("                                    \n");
        printf("====================================\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nBalance option selected.\n");
                break;

            case 2:
                printf("\nDeposit option selected.\n");
                break;

            case 3:
                printf("\nWithdrawal option selected.\n");
                break;

            case 4:
                printf("\nTransaction History selected.\n");
                break;

            case 5:
                printf("\nChange PIN selected.\n");
                break;

            case 6:
                printf("\nMini Statement selected.\n");
                break;

            case 7:
                printf("\nThank you for banking with C BANK!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 7);
}
