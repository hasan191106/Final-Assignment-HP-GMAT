#include <iostream>
#include <string>
#include <vector>
#include <limits>

class BankAccount {
private:
    std::string holderName;
    long long accountNumber;
    double balance;

public:
    BankAccount(const std::string &name, long long accNum, double initialBalance)
        : holderName(name), accountNumber(accNum), balance(initialBalance) {}

    long long getAccountNumber() const {
        return accountNumber;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false; // invalid (negative or zero) deposit
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false; // invalid (negative/zero) or over-withdraw
        }
        balance -= amount;
        return true;
    }

    void displayDetails() const {
        std::cout << "\nAccount Holder: " << holderName << '\n';
        std::cout << "Account Number: " << accountNumber << '\n';
        std::cout << "Balance: $" << balance << "\n\n";
    }
};

class BankSystem {
private:
    std::vector<BankAccount> accounts;

    BankAccount* findAccount(long long accountNumber) {
        for (std::size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accountNumber) {
                return &accounts[i];
            }
        }
        return nullptr;
    }

    // Helper to clear input buffer after reading numbers
    void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

public:
    void showMenu() {
        std::cout << "=== Bank Management System ===\n";
        std::cout << "1. Create Account\n";
        std::cout << "2. Deposit Money\n";
        std::cout << "3. Withdraw Money\n";
        std::cout << "4. Display Account Details\n";
        std::cout << "5. Exit\n";
    }

    void createAccount() {
        std::string name;
        long long accNum;
        double initialBalance;

        clearInputBuffer();  // remove leftover '\n' before getline

        std::cout << "Enter Account Holder Name: ";
        std::getline(std::cin, name);

        std::cout << "Enter Account Number: ";
        if (!(std::cin >> accNum)) {
            std::cout << "Invalid account number input!\n";
            clearInputBuffer();
            return;
        }

        std::cout << "Enter Initial Balance: ";
        if (!(std::cin >> initialBalance)) {
            std::cout << "Invalid balance input!\n";
            clearInputBuffer();
            return;
        }

        if (initialBalance < 0) {
            std::cout << "Initial balance cannot be negative!\n";
            return;
        }

        // Optional: check for duplicate account numbers
        if (findAccount(accNum) != nullptr) {
            std::cout << "Account number already exists!\n";
            return;
        }

        BankAccount newAccount(name, accNum, initialBalance);
        accounts.push_back(newAccount);
        std::cout << "Account created successfully!\n\n";
    }

    void depositMoney() {
        long long accNum;
        double amount;

        std::cout << "Enter Account Number: ";
        if (!(std::cin >> accNum)) {
            std::cout << "Invalid account number input!\n";
            clearInputBuffer();
            return;
        }

        BankAccount* account = findAccount(accNum);
        if (account == nullptr) {
            std::cout << "\nAccount not found!\n\n";
            return;
        }

        std::cout << "Enter Deposit Amount: ";
        if (!(std::cin >> amount)) {
            std::cout << "Invalid amount input!\n";
            clearInputBuffer();
            return;
        }

        if (!account->deposit(amount)) {
            std::cout << "Error: Deposit amount must be positive!\n\n";
            return;
        }

        std::cout << "$" << amount << " deposited successfully.\n\n";
    }

    void withdrawMoney() {
        long long accNum;
        double amount;

        std::cout << "Enter Account Number: ";
        if (!(std::cin >> accNum)) {
            std::cout << "Invalid account number input!\n";
            clearInputBuffer();
            return;
        }

        BankAccount* account = findAccount(accNum);
        if (account == nullptr) {
            std::cout << "\nAccount not found!\n\n";
            return;
        }

        std::cout << "Enter Withdrawal Amount: ";
        if (!(std::cin >> amount)) {
            std::cout << "Invalid amount input!\n";
            clearInputBuffer();
            return;
        }

        if (!account->withdraw(amount)) {
            std::cout << "Error: Insufficient balance or invalid withdrawal amount!\n\n";
            return;
        }

        std::cout << "$" << amount << " withdrawn successfully.\n\n";
    }

    void displayAccountDetails() {
        long long accNum;

        std::cout << "Enter Account Number: ";
        if (!(std::cin >> accNum)) {
            std::cout << "Invalid account number input!\n";
            clearInputBuffer();
            return;
        }

        BankAccount* account = findAccount(accNum);
        if (account == nullptr) {
            std::cout << "\nAccount not found!\n\n";
            return;
        }

        account->displayDetails();
    }
};

int main() {
    BankSystem bankSystem;
    int choice;

    do {
        bankSystem.showMenu();
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input! Please enter a number between 1 and 5.\n\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                bankSystem.createAccount();
                break;
            case 2:
                bankSystem.depositMoney();
                break;
            case 3:
                bankSystem.withdrawMoney();
                break;
            case 4:
                bankSystem.displayAccountDetails();
                break;
            case 5:
                std::cout << "Exiting the program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice! Please try again.\n\n";
                break;
        }
    } while (choice != 5);

    return 0;
}
