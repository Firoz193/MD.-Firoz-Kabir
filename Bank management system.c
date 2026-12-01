#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Account
{
    int acc_no;
    char name[50];
    float balance;
};

struct Account accounts[MAX];
int count = 0;
char password[20] = "deauliya"; // Default password

// Function prototypes

int login_menu();
void change_password();
void create_account();
void deposit_money();
void withdraw_money();
void balance_check();
void money_transfer();
void view_account();
int find_account(int acc_no);
void main_menu();

int main()
{
    if (!login_menu())
    {
        printf("                    Access denied.\n");
        return 0;
    }

    int choice;
    main_menu();
    while (1)
    {
        printf("\n\n                    ------------------\n");
        printf("                    ||   Main Menu  ||\n");
        printf("                    ------------------\n\n\n");

        printf("                    1. Create Account\n");
        printf("                    2. Deposit Money\n");
        printf("                    3. Withdraw Money\n");
        printf("                    4. Balance Check\n");
        printf("                    5. Money Transfer\n");
        printf("                    6. View Account Details\n");
        printf("                    7. Change Password\n");
        printf("                    8. Exit\n");
        printf("\n                    Enter your choice: ");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            create_account();
            break;
        case 2:
            deposit_money();
            break;
        case 3:
            withdraw_money();
            break;
        case 4:
            balance_check();
            break;
        case 5:
            money_transfer();
            break;
        case 6:
            view_account();
            break;
        case 7:
            change_password();
            break;
        case 8:
            printf("                    Thank you for visiting in this program. Good bye!");
            exit(0);
        default:
            printf("                    Invalid choice. Please try again. Thank you!\n");
        }
    }
    return 0;
}

int login_menu()
{
    printf("                    *******************\n");
    printf("                    *                 *\n");
    printf("                    *    Login Menu   *\n");
    printf("                    *                 *\n");
    printf("                    *******************\n");
    char input_pass[20];
    int attempts = 3;

    while (attempts>0)
    {
        printf("                    Enter password: ");
        scanf("%s",&input_pass);

        if (strcmp(password, input_pass) == 0)
        {
            printf("                    Login successful.\n");
            return 1;
        }
        else
        {
            attempts--;
            printf("                    Incorrect Password.Try Again. Attempts Left: %d\n\n", attempts);
        }
    }
    return 0;
}

void change_password()
{
    char current_pass[20], new_pass[20];

    printf("                    Enter current password: ");
    scanf("%s", current_pass);

    if (strcmp(password, current_pass) != 0)
    {
        printf("                    Incorrect current password.\n");
        return;
    }

    printf("                    Enter new password: ");
    scanf("%s", new_pass);

    strcpy(password, new_pass);
    printf("                    Password changed successfully.\n");
}

void create_account()
{
    printf("\n\n\n                    --------------------------\n");
    printf("                    ||   Create An Account  ||\n");
    printf("                    --------------------------\n\n\n");
    if (count>=MAX)
    {
        printf("                    Sorry! Account limit reached. Thank you!\n");
        return;
    }
    printf("                    Enter account number: ");
    scanf("%d", &accounts[count].acc_no);
    printf("                    Enter your name: ");
    scanf(" %[^\n]", accounts[count].name);
    printf("                    Enter your initial balance: ");
    scanf("%f", &accounts[count].balance);
    printf("                    Account created successfully. Thank You!\n");
    count++;
}

void deposit_money()
{
    printf("\n\n\n                    --------------------------\n");
    printf("                    ||     Deposit Money    ||\n");
    printf("                    --------------------------\n\n\n");
    int acc_no, index;
    float amount;
    printf("                    Enter your account number: ");
    scanf("%d", &acc_no);
    index = find_account(acc_no);
    if (index == -1)
    {
        printf("                    Account Not Found. Please Try Again. Thank You!\n");
        return;
    }
    printf("                    Enter amount to deposit: ");
    scanf("%f",&amount);
    accounts[index].balance += amount;
    printf("                    Deposit successful. New balance: %.2f Thank You!\n", accounts[index].balance);
}

void withdraw_money()
{
    printf("\n\n\n                    ---------------------------\n");
    printf("                    ||     Withdraw Money    ||\n");
    printf("                    ---------------------------\n\n\n");
    int acc_no, index;
    float amount;
    printf("                    Enter your account number: ");
    scanf("%d",&acc_no);
    index=find_account(acc_no);
    if (index == -1)
    {
        printf("                    Account Not Found. Please Try Again. Thank You!\n");
        return;
    }
    printf("                    Enter amount to withdraw: ");
    scanf("%f",&amount);
    if (amount>accounts[index].balance)
    {
        printf("                    Insufficient balance.\n");
        return;
    }
    accounts[index].balance -= amount;
    printf("                    Withdrawal successful. New balance: %.2f Thank You!\n", accounts[index].balance);
}

void balance_check()
{
    printf("\n\n\n                    --------------------------\n");
    printf("                    ||     Balance Chack    ||\n");
    printf("                    --------------------------\n\n\n");
    int acc_no, index;
    printf("                    Enter your account number: ");
    scanf("%d", &acc_no);
    index = find_account(acc_no);
    if (index == -1)
    {
        printf("                    Account Not Found. Please Try Again. Thank You!\n");
        return;
    }
    printf("                    Balance: %.2f\n", accounts[index].balance);
    printf("                    Thank You!\n");
}

void money_transfer()
{
    printf("\n\n\n                    ---------------------------\n");
    printf("                    ||     Money Transfer    ||\n");
    printf("                    ---------------------------\n\n\n");
    int from_acc, to_acc, from_index, to_index;
    float amount;
    printf("                    Enter sender's account number: ");
    scanf("%d",&from_acc);
    from_index = find_account(from_acc);
    if (from_index == -1)
    {
        printf("                    Sender's account not found. Please try again. Thank you!\n");
        return;
    }
    printf("                    Enter receiver's account number: ");
    scanf("%d", &to_acc);
    to_index = find_account(to_acc);
    if (to_index == -1)
    {
        printf("                    Receiver's account not found. Please try again. Thank you!\n");
        return;
    }
    printf("                    Enter amount to transfer: ");
    scanf("%f",&amount);
    if (amount>accounts[from_index].balance)
    {
        printf("                    Insufficient balance in sender's account. Please try again. Thank you!\n");
        return;
    }
    accounts[from_index].balance -= amount;
    accounts[to_index].balance += amount;
    printf("                    Transfer successful. Thank you!\n");
}

void view_account()
{
    int acc_no, index;
    printf("                    Enter account number: ");
    scanf("%d",&acc_no);
    index = find_account(acc_no);
    if (index == -1)
    {
        printf("                    Account not found. Please try again. Thank you!\n");
        return;
    }
    printf("                    Account Number: %d\n", accounts[index].acc_no);
    printf("                    Name: %s\n", accounts[index].name);
    printf("                    Balance: %.2f\n", accounts[index].balance);
    printf("                    Thank You!\n");
}

int find_account(int acc_no)
{
    for (int i=0; i<count; i++)
    {
        if (accounts[i].acc_no==acc_no)
            return i;
    }
    return -1;
}

void main_menu()
{
    printf("\n\n                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>                                          <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>     Welcome To Deauliya Bank Limited.    <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>                                          <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("                  <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n\n");
}
