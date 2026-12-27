// CodeAlpha Task 4: Banking System
// Author: Muhammad Pervaiz
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct Transaction {
    string type;
    double amount;
    double balanceAfter;
};

class Customer {
public:
    string name;
    string phone;
    Customer() {}
    Customer(const string& n, const string& p) : name(n), phone(p) {}
};

class Account {
private:
    int accountNumber;
    Customer customer;
    double balance;
    vector<Transaction> history;
public:
    Account(int number, const Customer& c, double initial)
        : accountNumber(number), customer(c), balance(initial) {
        history.push_back({"Account opened", initial, balance});
    }
    int getNumber() const { return accountNumber; }
    string getName() const { return customer.name; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) { cout << "Error: Amount must be positive.\n"; return; }
        balance += amount;
        history.push_back({"Deposit", amount, balance});
        cout << "Deposited " << fixed << setprecision(2) << amount
             << ". New balance: " << balance << "\n";
    }
    bool withdraw(double amount) {
        if (amount <= 0) { cout << "Error: Amount must be positive.\n"; return false; }
        if (amount > balance) { cout << "Error: Insufficient balance.\n"; return false; }
        balance -= amount;
        history.push_back({"Withdrawal", amount, balance});
        cout << "Withdrawn " << fixed << setprecision(2) << amount
             << ". New balance: " << balance << "\n";
        return true;
    }
    void receiveTransfer(double amount, int fromAccount) {
        balance += amount;
        history.push_back({"Transfer received from " + to_string(fromAccount), amount, balance});
    }
    void recordTransferSent(double amount, int toAccount) {
        history.push_back({"Transfer sent to " + to_string(toAccount), amount, balance});
    }
    void deductForTransfer(double amount) { balance -= amount; }

    void showInfo() const {
        cout << "\nAccount Number: " << accountNumber
             << "\nCustomer Name : " << customer.name
             << "\nPhone         : " << customer.phone
             << "\nBalance       : " << fixed << setprecision(2) << balance << "\n";
    }
    void showHistory() const {
        cout << "\n--- Transaction History (Account " << accountNumber << ") ---\n";
        cout << left << setw(38) << "Type" << setw(15) << "Amount" << "Balance After\n";
        for (const auto& t : history) {
            cout << left << setw(38) << t.type << setw(15) << fixed << setprecision(2)
                 << t.amount << t.balanceAfter << "\n";
        }
    }
};

Account* findAccount(vector<Account>& accounts, int number) {
    for (auto& a : accounts) if (a.getNumber() == number) return &a;
    return nullptr;
}

int main() {
    vector<Account> accounts;
    int nextAccountNumber = 1001;
    int choice;
    do {
        cout << "\n===== Banking System =====\n";
        cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Transfer Funds\n"
             << "5. View Account Info\n6. View Transaction History\n7. Exit\n"
             << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) {
            string name, phone;
            double initial;
            cout << "Customer name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Phone number: ";
            cin >> phone;
            cout << "Initial deposit: ";
            cin >> initial;
            if (initial < 0) { cout << "Error: Initial deposit cannot be negative.\n"; continue; }
            accounts.emplace_back(nextAccountNumber, Customer(name, phone), initial);
            cout << "Account created successfully. Account Number: "
                 << nextAccountNumber << "\n";
            ++nextAccountNumber;
        } else if (choice >= 2 && choice <= 6) {
            int number;
            cout << "Enter account number: ";
            cin >> number;
            Account* acc = findAccount(accounts, number);
            if (!acc) { cout << "Error: Account not found.\n"; continue; }
            if (choice == 2) {
                double amount; cout << "Deposit amount: "; cin >> amount;
                acc->deposit(amount);
            } else if (choice == 3) {
                double amount; cout << "Withdrawal amount: "; cin >> amount;
                acc->withdraw(amount);
            } else if (choice == 4) {
                int target; double amount;
                cout << "Transfer to account number: "; cin >> target;
                cout << "Amount: "; cin >> amount;
                Account* dest = findAccount(accounts, target);
                if (!dest) { cout << "Error: Destination account not found.\n"; continue; }
                if (target == number) { cout << "Error: Cannot transfer to the same account.\n"; continue; }
                if (amount <= 0 || amount > acc->getBalance()) {
                    cout << "Error: Invalid amount or insufficient balance.\n"; continue;
                }
                acc->deductForTransfer(amount);
                acc->recordTransferSent(amount, target);
                dest->receiveTransfer(amount, number);
                cout << "Transfer successful. Your new balance: "
                     << fixed << setprecision(2) << acc->getBalance() << "\n";
            } else if (choice == 5) {
                acc->showInfo();
            } else {
                acc->showHistory();
            }
        } else if (choice == 7) {
            cout << "Thank you for using the Banking System. Goodbye!\n";
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 7);
    return 0;
}
