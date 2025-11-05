#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    int acc_no;
    char name[50];
    float balance;
};

void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void displayAll();

int main() {
    int choice;

    while (1) {
        printf("\n====== BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAll(); break;
            case 6:
                printf("\n💡 Thank you for using the Bank Management System!\n");
                exit(0);
            default:
                printf("\n❌ Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to create new account
void createAccount() {
    struct account acc;
    FILE *fp = fopen("bank_records.dat", "ab");

    if (fp == NULL) {
        printf("\n❌ Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.acc_no);
    getchar(); // clear newline from buffer

    printf("Enter Name: ");
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = '\0'; // remove trailing newline

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\n✅ Account created successfully!\n");
}

// Function to deposit money
void depositMoney() {
    struct account acc;
    int acc_no, found = 0;
    float amount;

    FILE *fp = fopen("bank_records.dat", "rb+");
    if (!fp) {
        printf("\n❌ No records found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_no);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == acc_no) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            acc.balance += amount;

            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            printf("\n✅ Deposit successful! New Balance: ₹%.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ Account not found!\n");

    fclose(fp);
}

// Function to withdraw money
void withdrawMoney() {
    struct account acc;
    int acc_no, found = 0;
    float amount;

    FILE *fp = fopen("bank_records.dat", "rb+");
    if (!fp) {
        printf("\n❌ No records found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_no);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == acc_no) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);

            if (amount > acc.balance) {
                printf("\n❌ Insufficient Balance!\n");
            } else {
                acc.balance -= amount;
                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("\n✅ Withdrawal successful! Remaining Balance: ₹%.2f\n", acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ Account not found!\n");

    fclose(fp);
}

// Function to check balance
void checkBalance() {
    struct account acc;
    int acc_no, found = 0;

    FILE *fp = fopen("bank_records.dat", "rb");
    if (!fp) {
        printf("\n❌ No records found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_no);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == acc_no) {
            printf("\nAccount No: %d\nName: %s\nCurrent Balance: ₹%.2f\n",
                   acc.acc_no, acc.name, acc.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ Account not found!\n");

    fclose(fp);
}
void displayAll() {
    struct account acc;
    FILE *fp = fopen("bank_records.dat", "rb");

    if (!fp) {
        printf("\n❌ No records found!\n");
        return;
    }

    printf("\n====== ALL ACCOUNT DETAILS ======\n");
    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("\nAccount No: %d\nName: %s\nBalance: ₹%.2f\n",
               acc.acc_no, acc.name, acc.balance);
    }

    fclose(fp);
}


