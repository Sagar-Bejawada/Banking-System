#include <mysql/mysql.h>
#include <stdio.h>
#include <stdlib.h>

#define HOST "localhost"
#define USER "root"
#define PASS "your_mysql_password"

int main() {
    MYSQL *conn = mysql_init(NULL);

    if (!mysql_real_connect(conn, HOST, USER, PASS, NULL, 0, NULL, 0)) {
        fprintf(stderr, "Connection error: %s\n", mysql_error(conn));
        return 1;
    }

    if (mysql_query(conn, "CREATE DATABASE IF NOT EXISTS bank_system")) {
        fprintf(stderr, "DB creation failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    if (mysql_select_db(conn, "bank_system")) {
        fprintf(stderr, "USE DB failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    if (mysql_query(conn,
        "CREATE TABLE IF NOT EXISTS customers ("
        "customer_id INT PRIMARY KEY AUTO_INCREMENT,"
        "username VARCHAR(50) UNIQUE NOT NULL,"
        "password VARCHAR(255) NOT NULL,"
        "name VARCHAR(100) NOT NULL,"
        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP)"
    )) {
        fprintf(stderr, "Create customers failed: %s\n", mysql_error(conn));
    }

    if (mysql_query(conn,
        "CREATE TABLE IF NOT EXISTS accounts ("
        "account_id INT PRIMARY KEY AUTO_INCREMENT,"
        "customer_id INT NOT NULL,"
        "balance DECIMAL(12,2) NOT NULL DEFAULT 0,"
        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "FOREIGN KEY (customer_id) REFERENCES customers(customer_id))"
    )) {
        fprintf(stderr, "Create accounts failed: %s\n", mysql_error(conn));
    }

    if (mysql_query(conn,
        "CREATE TABLE IF NOT EXISTS transactions ("
        "trans_id INT PRIMARY KEY AUTO_INCREMENT,"
        "account_id INT NOT NULL,"
        "amount DECIMAL(12,2) NOT NULL,"
        "type ENUM('deposit', 'withdrawal') NOT NULL,"
        "trans_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "FOREIGN KEY (account_id) REFERENCES accounts(account_id))"
    )) {
        fprintf(stderr, "Create transactions failed: %s\n", mysql_error(conn));
    }

    printf("Database and tables set up successfully.\n");
    mysql_close(conn);
    return 0;
}