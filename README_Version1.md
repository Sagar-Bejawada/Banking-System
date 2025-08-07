# Console-Based Banking System in C

## Features

- Account creation, deposit, withdrawal, and balance inquiry via console menus
- MySQL backend for customer, account, and transaction storage (proper indexing/normalization)
- Login authentication, input validation, and unique customer ID generation

## Setup

1. **Install MySQL and development headers**  
   On Ubuntu:  
   ```sh
   sudo apt-get install libmysqlclient-dev mysql-server
   ```

2. **Update the password in `database_setup.c` and `banking_app.c`**  
   Replace `your_mysql_password` with your actual MySQL root password.

3. **Compile**  
   ```sh
   make
   ```

4. **Setup database**  
   ```sh
   ./database_setup
   ```

5. **Run application**  
   ```sh
   ./banking_app
   ```

## Notes

- The database is named `bank_system`.
- All credentials are stored in plain text for demo purposes. For production, use password hashing and more secure practices.