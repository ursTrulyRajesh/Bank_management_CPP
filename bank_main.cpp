#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;

// BankAccount class implementing encapsulation
class BankAccount {
private:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    // Default Constructor
    BankAccount() {
        accountNumber = 0;
        balance = 0.0;
    }

    // Input account details from user
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;
        cin.ignore(); // Clear input buffer
        cout << "Enter Account Holder Name: ";
        getline(cin, accountHolderName);
        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
        cout << "\n Account Created Successfully!" << endl;
    }

    // Display account information in a row format
    void showAccountDetails() const {
        cout << left << setw(15) << accountNumber 
             << setw(20) << accountHolderName 
             << "Rs. " << fixed << setprecision(2) << balance << endl;
    }

    // Process deposit transaction
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\n Rs. " << amount << " Deposited Successfully!" << endl;
        } else {
            cout << "\n Invalid Deposit Amount!" << endl;
        }
    }

    // Process withdrawal transaction
    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "\n Insufficient Balance! Transaction Failed." << endl;
            return false;
        } else if (amount <= 0) {
            cout << "\n Invalid Withdrawal Amount!" << endl;
            return false;
        } else {
            balance -= amount;
            cout << "\n Rs. " << amount << " Withdrawn Successfully!" << endl;
            return true;
        }
    }

    // Getters to access private data attributes
    int getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }

    // Setter to populate data from file
    void setAccountDetails(int accNum, string name, double bal) {
        accountNumber = accNum;
        accountHolderName = name;
        balance = bal;
    }
};

// ==========================================
// File Handling Implementation Functions
// ==========================================

// Load records from data file into the local runtime vector
vector<BankAccount> loadAccountsFromFile() {
    vector<BankAccount> accounts;
    ifstream inFile("accounts.txt");
    if (!inFile) {
        return accounts; // Return empty vector if file doesn't exist
    }

    int accNum;
    string name;
    double bal;

    while (inFile >> accNum) {
        inFile.ignore(); 
        getline(inFile, name, '|'); // Read till delimiter '|'
        inFile >> bal;
        
        BankAccount acc;
        acc.setAccountDetails(accNum, name, bal);
        accounts.push_back(acc);
    }
    inFile.close();
    return accounts;
}

// Write the runtime vector records into persistent storage file
void saveAccountsToFile(const vector<BankAccount>& accounts) {
    ofstream outFile("accounts.txt", ios::trunc);
    for (const auto& acc : accounts) {
        outFile << acc.getAccountNumber() << " " 
                << acc.getAccountHolderName() << "|" 
                << acc.getBalance() << endl;
    }
    outFile.close();
}

// Intermediary function to handle addition of new accounts
void addNewAccount() {
    vector<BankAccount> accounts = loadAccountsFromFile();
    BankAccount newAcc;
    
    cout << "\n=============================================" << endl;
    cout << "             CREATE NEW BANK ACCOUNT         " << endl;
    cout << "=============================================" << endl;
    newAcc.createAccount();

    // Verification step to avoid duplicate primary key violations
    for (const auto& acc : accounts) {
        if (acc.getAccountNumber() == newAcc.getAccountNumber()) {
            cout << "\n Error: Account Number Already Exists!" << endl;
            return;
        }
    }

    accounts.push_back(newAcc);
    saveAccountsToFile(accounts);
}

// Fetch and render all records in tabular display format
void displayAllAccounts() {
    vector<BankAccount> accounts = loadAccountsFromFile();
    if (accounts.empty()) {
        cout << "\n No Bank Accounts Found! File is empty." << endl;
        return;
    }

    cout << "\n=============================================================" << endl;
    cout << "                      ALL ACCOUNT HOLDERS                     " << endl;
    cout << "=============================================================" << endl;
    cout << left << setw(15) << "Acc No" << setw(20) << "Holder Name" << "Balance" << endl;
    cout << "-------------------------------------------------------------" << endl;
    for (const auto& acc : accounts) {
        acc.showAccountDetails();
    }
    cout << "-------------------------------------------------------------" << endl;
}

// Master execution block for handling monetary operations
void performTransaction(int type) {
    vector<BankAccount> accounts = loadAccountsFromFile();
    if (accounts.empty()) {
        cout << "\n No accounts available for transactions!" << endl;
        return;
    }

    int accNum;
    cout << "\nEnter Account Number: ";
    cin >> accNum;

    bool found = false;
    for (auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            found = true;
            double amount;
            if (type == 1) { // Choice 1: Deposit Processing
                cout << "Enter Amount to Deposit: ";
                cin >> amount;
                acc.deposit(amount);
            } else if (type == 2) { // Choice 2: Withdrawal Processing
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;
                acc.withdraw(amount);
            }
            cout << "Current Balance: Rs. " << fixed << setprecision(2) << acc.getBalance() << endl;
            break;
        }
    }

    if (found) {
        saveAccountsToFile(accounts);
    } else {
        cout << "\n Account Number Not Found!" << endl;
    }
}

// Search and retrieve precise balances
void checkBalance() {
    vector<BankAccount> accounts = loadAccountsFromFile();
    int accNum;
    cout << "\nEnter Account Number: ";
    cin >> accNum;

    for (const auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            cout << "\n=============================================" << endl;
            cout << "Account Holder: " << acc.getAccountHolderName() << endl;
            cout << "Available Balance: Rs. " << fixed << setprecision(2) << acc.getBalance() << endl;
            cout << "=============================================" << endl;
            return;
        }
    }
    cout << "\n Account Number Not Found!" << endl;
}

// Core Menu Driver Main Function
int main() {
    int choice;

    while (true) {
        cout << "\n========= BANK MANAGEMENT SYSTEM =========" << endl;
        cout << "1. Open New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Check Balance Inquiry" << endl;
        cout << "5. Display All Accounts" << endl;
        cout << "6. Exit" << endl;
        cout << "==========================================" << endl;
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1:
                addNewAccount();
                break;
            case 2:
                performTransaction(1);
                break;
            case 3:
                performTransaction(2);
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                displayAllAccounts();
                break;
            case 6:
                cout << "\nThank you for banking with us! All data saved securely." << endl;
                return 0;
            default:
                cout << "\n Invalid choice! Please enter a number between 1 and 6." << endl;
        }
    }
    return 0;
}