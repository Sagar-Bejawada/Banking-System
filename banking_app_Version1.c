#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define HOST "localhost"
#define USER "root"
#define PASS "your_mysql_password"
#define DB "bank_system"

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void register_account(MYSQL *conn) {
    char username[50], password[50], name[100];
    printf("Enter username: ");
    scanf("%49s", username);
    printf("Enter password: ");
    scanf("%49s", password);
    printf("Enter your name: ");
    clear_input();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    char query[512];
    snprintf(query, sizeof(query),
        "INSERT INTO customers (username, password, name) VALUES ('%s','%s','%s')",
        username, password, name);

    if (mysql_query(conn, query)) {
        printf("Registration failed: %s\n", mysql_error(conn));
        return;
    }
    int customer_id = (int)mysql_insert_id(conn);

    snprintf(query, sizeof(query),
        "INSERT INTO accounts (customer_id, balance) VALUES (%d, 0.0)", customer_id);

    if (mysql_query(conn, query)) {
        printf("Account creation failed: %s\n", mysql_error(conn));
        return;
    }

    printf("Registration successful! Your customer ID is: %d\n", customer_id);
}

int login(MYSQL *conn, int *customer_id) {
    char username[50], password[50];
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);

    char query[256];
    snprintf(query, sizeof(query),
        "SELECT customer_id, name FROM customers WHERE username='%s' AND password='%s'",
        username, password);

    if (mysql_query(conn, query)) {
        printf("Login error: %s\n", mysql_error(conn));
        return 0;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    if (row) {
        *customer_id = atoi(row[0]);
        printf("Welcome, %s! (Customer ID: %s)\n", row[1], row[0]);
        mysql_free_result(res);
        return 1;
    } else {
        printf("Invalid credentials.\n");
        mysql_free_result(res);
        return 0;
    }
}

int get_account_id(MYSQL *conn, int customer_id) {
    char query[128];
    snprintf(query, sizeof(query),
        "SELECT account_id FROM accounts WHERE customer_id=%d", customer_id);

    if (mysql_query(conn, query)) {
        printf("Account query error: %s\n", mysql_error(conn));
        return -1;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    int account_id = row ? atoi(row[0]) : -1;
    mysql_free_result(res);
    return account_id;
}

void deposit(MYSQL *conn, int account_id) {
    double amount;
    printf("Enter deposit amount: ");
    scanf("%lf", &amount);
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }
    char query[256];
    snprintf(query, sizeof(query),
        "UPDATE accounts SET balance = balance + %.2f WHERE account_id=%d", amount, account_id);
    if (mysql_query(conn, query)) {
        printf("Deposit failed: %s\n", mysql_error(conn));
        return;
    }
    snprintf(query, sizeof(query),
        "INSERT INTO transactions (account_id, amount, type) VALUES (%d, %.2f, 'deposit')", account_id, amount);
    mysql_query(conn, query);
    printf("Deposit successful.\n");
}

void withdraw(MYSQL *conn, int account_id) {
    double amount, balance = 0;
    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }
    char query[256];
    snprintf(query, sizeof(query),
        "SELECT balance FROM accounts WHERE account_id=%d", account_id);
    if (mysql_query(conn, query)) {
        printf("Balance check failed: %s\n", mysql_error(conn));
        return;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    if (row) balance = atof(row[0]);
    mysql_free_result(res);

    if (balance < amount) {
        printf("Insufficient funds.\n");
        return;
    }
    snprintf(query, sizeof(query),
        "UPDATE accounts SET balance = balance - %.2f WHERE account_id=%d", amount, account_id);
    if (mysql_query(conn, query)) {
        printf("Withdrawal failed: %s\n", mysql_error(conn));
        return;
    }
    snprintf(query, sizeof(query),
        "INSERT INTO transactions (account_id, amount, type) VALUES (%d, %.2f, 'withdrawal')", account_id, amount);
    mysql_query(conn, query);
    printf("Withdrawal successful.\n");
}

void balance_inquiry(MYSQL *conn, int account_id) {
    char query[128];
    snprintf(query, sizeof(query),
        "SELECT balance FROM accounts WHERE account_id=%d", account_id);
    if (mysql_query(conn, query)) {
        printf("Balance inquiry failed: %s\n", mysql_error(conn));
        return;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    if (row) printf("Current Balance: %.2f\n", atof(row[0]));
    else printf("Account not found.\n");
    mysql_free_result(res);
}

int main() {
    MYSQL *conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, HOST, USER, PASS, DB, 0, NULL, 0)) {
        printf("Connection error: %s\n", mysql_error(conn));
        return 1;
    }

    int choice, logged_in = 0, customer_id = -1, account_id = -1;
    while (1) {
        printf("\n--- Banking System ---\n");
        printf("1. Register\n2. Login\n3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            register_account(conn);
        } else if (choice == 2) {
            if (login(conn, &customer_id)) {
                account_id = get_account_id(conn, customer_id);
                logged_in = 1;
                break;
            }
        } else if (choice == 3) {
            mysql_close(conn);
            exit(0);
        } else {
            printf("Invalid option.\n");
        }
    }

    while (logged_in) {
        printf("\n--- Customer Menu ---\n");
        printf("1. Deposit\n2. Withdraw\n3. Balance Inquiry\n4. Logout\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) deposit(conn, account_id);
        else if (choice == 2) withdraw(conn, account_id);
        else if (choice == 3) balance_inquiry(conn, account_id);
        else if (choice == 4) {
            printf("Logged out.\n");
            logged_in = 0;
        } else {
            printf("Invalid option.\n");
        }
    }

    mysql_close(conn);
    return 0;
}