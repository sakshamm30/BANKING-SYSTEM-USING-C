#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    char name[50];
    int acc_no;
    int pin;
    float balance;
};

void create_account() {
    struct Account acc;
    FILE *fp = fopen("bank.dat", "ab");
    printf("Enter name: ");
    scanf("%s", acc.name);
    printf("Enter account number: ");
    scanf("%d", &acc.acc_no);
    printf("Set 4-digit PIN: ");
    scanf("%d", &acc.pin);
    acc.balance = 0.0;
    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void login() {
    int acc_no, pin, found = 0;
    struct Account acc;
    FILE *fp = fopen("bank.dat", "rb+");
    printf("Enter account number: ");
    scanf("%d", &acc_no);
    printf("Enter PIN: ");
    scanf("%d", &pin);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == acc_no && acc.pin == pin) {
            found = 1;
            int choice, amt;
            do {
                printf("\n1. Balance\n2. Deposit\n3. Withdraw\n4. Exit\nChoice: ");
                scanf("%d", &choice);
                switch (choice) {
                    case 1:
                        printf("Balance: %.2f\n", acc.balance);
                        break;
                    case 2:
                        printf("Enter amount: ");
                        scanf("%d", &amt);
                        acc.balance += amt;
                        fseek(fp, -sizeof(acc), SEEK_CUR);
                        fwrite(&acc, sizeof(acc), 1, fp);
                        printf("Deposit successful!\n");
                        break;
                    case 3:
                        printf("Enter amount: ");
                        scanf("%d", &amt);
                        if (amt <= acc.balance) {
                            acc.balance -= amt;
                            fseek(fp, -sizeof(acc), SEEK_CUR);
                            fwrite(&acc, sizeof(acc), 1, fp);
                            printf("Withdrawal successful!\n");
                        } else {
                            printf("Insufficient balance!\n");
                        }
                        break;
                }
            } while (choice != 4);
        }
    }
    fclose(fp);
    if (!found) printf("Invalid login!\n");
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Secure Banking System ---\n");
        printf("1. Create Account\n2. Login\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: create_account(); break;
            case 2: login(); break;
            case 3: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
