#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNumber;
    char name[50];
    float balance;
};

void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();

void main() {
    int choice;

    while (1) {
	printf("\n=== BANK MANAGEMENT SYSTEM ===\n");
	printf("1. Create New Account\n");
	printf("2. Deposit Money\n");
	printf("3. Withdraw Money\n");
	printf("4. Check Account Details\n");
	printf("5. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) {
	    case 1:
		createAccount();
		break;
	    case 2:
		depositMoney();
		break;
	    case 3:
		withdrawMoney();
		break;
	    case 4:
		checkBalance();
		break;
	    case 5:
		printf("Exiting program. Thank you!\n");
		exit(0);
	    default:
		printf("Invalid choice! Please enter a number between 1 and 5.\n");
	}
    }
}

void createAccount() {
    struct Account acc;
    FILE *fp = fopen("accounts.dat", "ab");
    if (fp == NULL) {
	printf("Error opening file!\n");
	return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNumber);
    (void)getchar(); // Clear newline character from input buffer

    printf("Enter Account Holder Name: ");
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Initial Deposit: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void depositMoney() {
    int searchAcc, found = 0;
    float amount;
    struct Account acc;
    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL) {
	printf("No accounts found! Create an account first.\n");
	return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &searchAcc);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == searchAcc) {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid deposit amount!\n");
                fclose(fp);
                return;
            }

            acc.balance += amount;
            // Move file pointer back one record to overwrite it
            fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
            fwrite(&acc, sizeof(struct Account), 1, fp);

            printf("Deposit successful! Updated Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account number %d not found.\n", searchAcc);
    }
    fclose(fp);
}

void withdrawMoney() {
    int searchAcc, found = 0;
    float amount;
    struct Account acc;
    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL) {
        printf("No accounts found! Create an account first.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &searchAcc);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == searchAcc) {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid withdrawal amount!\n");
            } else if (amount > acc.balance) {
                printf("Insufficient balance! Current Balance: %.2f\n", acc.balance);
            } else {
                acc.balance -= amount;
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Withdrawal successful! Remaining Balance: %.2f\n", acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account number %d not found.\n", searchAcc);
    }
    fclose(fp);
}

void checkBalance() {
    int searchAcc, found = 0;
    struct Account acc;
    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found! Create an account first.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &searchAcc);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == searchAcc) {
            printf("\n--- Account Details ---\n");
            printf("Account Number : %d\n", acc.accNumber);
            printf("Holder Name    : %s\n", acc.name);
            printf("Current Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account number %d not found.\n", searchAcc);
    }
    fclose(fp);
}