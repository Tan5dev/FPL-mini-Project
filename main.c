
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define DATA_FILE "bank_data.txt"

#define DENOMINATIONS 3

// Transaction structure
struct Transaction
{
    int id;
    char type[20];
    double amount;
    double balanceAfter;
};

// Account details
int correctPIN = 1234;
double balance = 5000.00;

struct Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;
int nextTransactionID = 1;

// ATM cash denominations: Rs. 500, Rs. 200, Rs. 100
int notes[DENOMINATIONS] = {20, 20, 30};
int denomination[DENOMINATIONS] = {500, 200, 100};

// Function declarations
void showWelcome(void);
int authenticate(void);
void showMenu(void);
void checkBalance(void);
void deposit(void);
void withdraw(void);
void addTransaction(const char type[], double amount);
void showTransactions(void);
void changePIN(void);
void miniStatement(void);
void showAnalytics(void);
void printReceipt(int id, const char type[], double amount);
void showATMStatus(void);
void saveData(void);
void loadData(void);

int readInteger(const char *message);
double readAmount(const char *message);

// Read integer safely
int readInteger(const char *message)
{
    char input[100];
    char *end;
    long value;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return -1;

    value = strtol(input, &end, 10);

    while (*end == ' ' || *end == '\t' || *end == '\n')
        end++;

    if (end == input || *end != '\0' ||
        value < -2147483647L || value > 2147483647L)
    {
        return -1;
    }

    return (int)value;
}

// Read amount safely
double readAmount(const char *message)
{
    char input[100];
    char *end;
    double value;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return -1;

    value = strtod(input, &end);

    while (*end == ' ' || *end == '\t' || *end == '\n')
        end++;

    if (end == input || *end != '\0')
        return -1;

    return value;
}

// Welcome screen
void showWelcome(void)
{
    printf("\n========================================\n");
    printf("           WELCOME TO C BANK\n");
    printf("========================================\n");
    printf("             ATM SIMULATOR\n");
    printf("========================================\n");
}

// Save account data into file
void saveData(void)
{
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL)
    {
        printf("\nError: Unable to save bank data!\n");
        return;
    }

    fprintf(file, "%d %.2f %d\n",
            correctPIN, balance, nextTransactionID);

    for (int i = 0; i < DENOMINATIONS; i++)
    {
        fprintf(file, "%d ", notes[i]);
    }

    fprintf(file, "\n%d\n", transactionCount);

    for (int i = 0; i < transactionCount; i++)
    {
        fprintf(file, "%d %s %.2f %.2f\n",
                transactions[i].id,
                transactions[i].type,
                transactions[i].amount,
                transactions[i].balanceAfter);
    }

    fclose(file);
}

// Load account data from file
void loadData(void)
{
    FILE *file = fopen(DATA_FILE, "r");

    if (file == NULL)
    {
        printf("\nFirst-time setup: Creating new account data.\n");
        saveData();
        return;
    }

    int loadedPIN;
    double loadedBalance;
    int loadedNextID;
    int loadedNotes[DENOMINATIONS];
    int loadedCount;

    if (fscanf(file, "%d %lf %d",
               &loadedPIN, &loadedBalance, &loadedNextID) != 3 ||
        loadedPIN < 1000 || loadedPIN > 9999 ||
        loadedBalance < 0 || loadedNextID < 1)
    {
        printf("\nInvalid bank data file. Using default account.\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < DENOMINATIONS; i++)
    {
        if (fscanf(file, "%d", &loadedNotes[i]) != 1 ||
            loadedNotes[i] < 0)
        {
            printf("\nInvalid ATM cash data. Using default account.\n");
            fclose(file);
            return;
        }
    }

    if (fscanf(file, "%d", &loadedCount) != 1 ||
        loadedCount < 0 || loadedCount > MAX_TRANSACTIONS)
    {
        printf("\nInvalid transaction data. Using default account.\n");
        fclose(file);
        return;
    }

    struct Transaction loadedTransactions[MAX_TRANSACTIONS];

    for (int i = 0; i < loadedCount; i++)
    {
        if (fscanf(file, "%d %19s %lf %lf",
                   &loadedTransactions[i].id,
                   loadedTransactions[i].type,
                   &loadedTransactions[i].amount,
                   &loadedTransactions[i].balanceAfter) != 4 ||
            loadedTransactions[i].id < 1 ||
            loadedTransactions[i].amount <= 0 ||
            loadedTransactions[i].balanceAfter < 0 ||
            (strcmp(loadedTransactions[i].type, "Deposit") != 0 &&
             strcmp(loadedTransactions[i].type, "Withdrawal") != 0))
        {
            printf("\nInvalid transaction record. Using default account.\n");
            fclose(file);
            return;
        }
    }

    correctPIN = loadedPIN;
    balance = loadedBalance;
    nextTransactionID = loadedNextID;
    transactionCount = loadedCount;

    for (int i = 0; i < DENOMINATIONS; i++)
        notes[i] = loadedNotes[i];

    for (int i = 0; i < transactionCount; i++)
        transactions[i] = loadedTransactions[i];

    fclose(file);

    printf("\nPrevious account data loaded successfully!\n");
}

// PIN authentication
int authenticate(void)
{
    int enteredPIN;
    int attempts = 3;

    while (attempts > 0)
    {
        enteredPIN = readInteger("\nEnter your 4-digit PIN: ");

        if (enteredPIN == correctPIN)
        {
            printf("\nLogin Successful!\n");
            return 1;
        }

        attempts--;
        printf("Incorrect PIN! Attempts remaining: %d\n", attempts);
    }

    printf("\nAccount access blocked for this session.\n");
    return 0;
}

// ATM menu
void showMenu(void)
{
    printf("\n========================================\n");
    printf("              C BANK MENU\n");
    printf("========================================\n");
    printf("1. Check Balance\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Transaction History\n");
    printf("5. Change PIN\n");
    printf("6. Mini Statement\n");
    printf("7. ATM Cash Status\n");
    printf("8. Exit\n");
    printf("9. Financial Analytics\n");
    printf("========================================\n");
}

// Check balance
void checkBalance(void)
{
    printf("\n========== ACCOUNT BALANCE ==========\n");
    printf("Available Balance: Rs. %.2f\n", balance);
    printf("=====================================\n");
}

// Add transaction
void addTransaction(const char type[], double amount)
{
    if (transactionCount == MAX_TRANSACTIONS)
    {
        for (int i = 1; i < MAX_TRANSACTIONS; i++)
        {
            transactions[i - 1] = transactions[i];
        }

        transactionCount--;
    }

    struct Transaction *t = &transactions[transactionCount];

    t->id = nextTransactionID++;

    snprintf(t->type, sizeof(t->type), "%s", type);

    t->amount = amount;
    t->balanceAfter = balance;

    transactionCount++;
}

// Print receipt
void printReceipt(int id, const char type[], double amount)
{
    printf("\n========================================\n");
    printf("              C BANK RECEIPT\n");
    printf("========================================\n");
    printf("Transaction ID : %d\n", id);
    printf("Type           : %s\n", type);
    printf("Amount         : Rs. %.2f\n", amount);
    printf("----------------------------------------\n");
    printf("Balance        : Rs. %.2f\n", balance);
    printf("========================================\n");
    printf("       THANK YOU FOR BANKING WITH US\n");
    printf("========================================\n");
}

// Deposit money
void deposit(void)
{
    double amount = readAmount("\nEnter deposit amount: Rs. ");

    if (amount <= 0 || amount > 10000000)
    {
        printf("\nInvalid deposit amount.\n");
        return;
    }

    balance += amount;

    addTransaction("Deposit", amount);
    saveData();

    printf("\nDeposit successful!\n");

    printReceipt(nextTransactionID - 1, "Deposit", amount);
}

// Display available ATM cash
void showATMStatus(void)
{
    long long totalCash = 0;

    printf("\n========== ATM CASH STATUS ==========\n");

    for (int i = 0; i < DENOMINATIONS; i++)
    {
        printf("Rs. %d notes: %d\n",
               denomination[i], notes[i]);

        totalCash += (long long)denomination[i] * notes[i];
    }

    printf("-------------------------------------\n");
    printf("Total ATM Cash: Rs. %lld\n", totalCash);
    printf("=====================================\n");
}

// Withdraw money
void withdraw(void)
{
    double amount = readAmount("\nEnter withdrawal amount: Rs. ");

    if (amount <= 0 || amount > 1000000)
    {
        printf("\nInvalid withdrawal amount.\n");
        return;
    }

    if (amount != (int)amount || (int)amount % 100 != 0)
    {
        printf("\nPlease enter a whole amount in multiples of Rs. 100.\n");
        return;
    }

    if (amount > balance)
    {
        printf("\nInsufficient account balance!\n");
        return;
    }

    if (transactionCount >= MAX_TRANSACTIONS &&
        nextTransactionID == 2147483647)
    {
        printf("\nTransaction ID limit reached.\n");
        return;
    }

    int remaining = (int)amount;
    int required[DENOMINATIONS] = {0};

    // Calculate required notes without changing ATM stock
    for (int i = 0; i < DENOMINATIONS; i++)
    {
        required[i] = remaining / denomination[i];

        if (required[i] > notes[i])
            required[i] = notes[i];

        remaining -= required[i] * denomination[i];
    }

    if (remaining != 0)
    {
        printf("\nATM does not have suitable denominations.\n");
        return;
    }

    // Dispense notes
    printf("\n========== CASH DISPENSED ==========\n");

    for (int i = 0; i < DENOMINATIONS; i++)
    {
        notes[i] -= required[i];

        if (required[i] > 0)
        {
            printf("Rs. %d x %d notes\n",
                   denomination[i], required[i]);
        }
    }

    balance -= amount;

    addTransaction("Withdrawal", amount);
    saveData();

    printf("\nWithdrawal successful!\n");

    printReceipt(nextTransactionID - 1, "Withdrawal", amount);
}

// Transaction history
void showTransactions(void)
{
    printf("\n================ TRANSACTION HISTORY ================\n");

    if (transactionCount == 0)
    {
        printf("No transactions available.\n");
        return;
    }

    printf("%-6s %-15s %-15s %-15s\n",
           "ID", "TYPE", "AMOUNT", "BALANCE");

    printf("-----------------------------------------------------\n");

    for (int i = 0; i < transactionCount; i++)
    {
        printf("%-6d %-15s Rs. %-11.2f Rs. %.2f\n",
               transactions[i].id,
               transactions[i].type,
               transactions[i].amount,
               transactions[i].balanceAfter);
    }

    printf("=====================================================\n");
}

// Change PIN
void changePIN(void)
{
    int oldPIN, newPIN, confirmPIN;

    oldPIN = readInteger("\nEnter current PIN: ");

    if (oldPIN != correctPIN)
    {
        printf("\nIncorrect current PIN!\n");
        return;
    }

    newPIN = readInteger("Enter new 4-digit PIN: ");

    if (newPIN < 1000 || newPIN > 9999)
    {
        printf("\nPIN must contain exactly 4 digits.\n");
        return;
    }

    if (newPIN == correctPIN)
    {
        printf("\nNew PIN must be different from old PIN.\n");
        return;
    }

    confirmPIN = readInteger("Confirm new PIN: ");

    if (newPIN == confirmPIN)
    {
        correctPIN = newPIN;
        saveData();

        printf("\nPIN changed successfully!\n");
    }
    else
    {
        printf("\nPIN confirmation does not match!\n");
    }
}

// Mini statement
void miniStatement(void)
{
    double totalDeposits = 0;
    double totalWithdrawals = 0;

    printf("\n========================================\n");
    printf("             C BANK\n");
    printf("             MINI STATEMENT\n");
    printf("========================================\n");

    int start = transactionCount > 5
                ? transactionCount - 5 : 0;

    if (transactionCount == 0)
    {
        printf("No transactions available.\n");
    }
    else
    {
        printf("%-6s %-15s %-15s\n", "ID", "TYPE", "AMOUNT");
        printf("----------------------------------------\n");

        for (int i = start; i < transactionCount; i++)
        {
            printf("%-6d %-15s Rs. %.2f\n",
                   transactions[i].id,
                   transactions[i].type,
                   transactions[i].amount);
        }
    }

    for (int i = 0; i < transactionCount; i++)
    {
        if (strcmp(transactions[i].type, "Deposit") == 0)
            totalDeposits += transactions[i].amount;

        else if (strcmp(transactions[i].type, "Withdrawal") == 0)
            totalWithdrawals += transactions[i].amount;
    }

    printf("----------------------------------------\n");
    printf("Total Deposits    : Rs. %.2f\n", totalDeposits);
    printf("Total Withdrawals : Rs. %.2f\n", totalWithdrawals);
    printf("Current Balance   : Rs. %.2f\n", balance);
    printf("========================================\n");
}

// Financial analytics dashboard
void showAnalytics(void)
{
    double totalDeposits = 0;
    double totalWithdrawals = 0;
    double largestDeposit = 0;
    double largestWithdrawal = 0;
    double totalVolume;
    double average = 0;

    int depositCount = 0;
    int withdrawalCount = 0;

    for (int i = 0; i < transactionCount; i++)
    {
        double amount = transactions[i].amount;

        if (strcmp(transactions[i].type, "Deposit") == 0)
        {
            totalDeposits += amount;
            depositCount++;

            if (amount > largestDeposit)
                largestDeposit = amount;
        }
        else if (strcmp(transactions[i].type, "Withdrawal") == 0)
        {
            totalWithdrawals += amount;
            withdrawalCount++;

            if (amount > largestWithdrawal)
                largestWithdrawal = amount;
        }
    }

    int totalCount = depositCount + withdrawalCount;
    totalVolume = totalDeposits + totalWithdrawals;

    if (totalCount > 0)
        average = totalVolume / totalCount;

    printf("\n");
    printf("============================================\n");
    printf("          C BANK FINANCIAL ANALYTICS\n");
    printf("============================================\n");

    printf("\nTRANSACTION OVERVIEW\n");
    printf("--------------------------------------------\n");
    printf("Total Transactions     : %d\n", totalCount);
    printf("Deposit Transactions   : %d\n", depositCount);
    printf("Withdrawal Transactions: %d\n", withdrawalCount);

    printf("\nFINANCIAL SUMMARY\n");
    printf("--------------------------------------------\n");
    printf("Total Deposits         : Rs. %.2f\n", totalDeposits);
    printf("Total Withdrawals      : Rs. %.2f\n", totalWithdrawals);
    printf("Net Cash Flow          : Rs. %.2f\n",
           totalDeposits - totalWithdrawals);
    printf("Total Transaction Vol. : Rs. %.2f\n", totalVolume);
    printf("Average Transaction    : Rs. %.2f\n", average);

    printf("\nTRANSACTION HIGHLIGHTS\n");
    printf("--------------------------------------------\n");
    printf("Largest Deposit        : Rs. %.2f\n", largestDeposit);
    printf("Largest Withdrawal     : Rs. %.2f\n", largestWithdrawal);

    printf("\nACCOUNT OVERVIEW\n");
    printf("--------------------------------------------\n");
    printf("Current Balance        : Rs. %.2f\n", balance);
    printf("============================================\n");
}

// Main function
int main(void)
{
    int choice;

    loadData();

    showWelcome();

    if (!authenticate())
        return 0;

    do
    {
        showMenu();

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                checkBalance();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                showTransactions();
                break;

            case 5:
                changePIN();
                break;

            case 6:
                miniStatement();
                break;

            case 7:
                showATMStatus();
                break;

            case 9:
                showAnalytics();
                break;

            case 8:
                saveData();
                printf("\nThank you for using C BANK!\n");
                printf("Have a nice day!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}
