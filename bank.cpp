#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// ==========================================
// OBJECT-ORIENTED CLASS DESIGN
// ==========================================
class BankAccount {
private:
    int accountNumber;
    char accountHolderName[50]; // Fixed-size char array for robust binary file writing
    double balance;

public:
    // Core Feature: Open/Create Account
    void createAccount() {
        cout << "\n--- Open New Account ---";
        cout << "\nEnter Account Number: ";
        while (!(cin >> accountNumber)) {
            cout << "Invalid input. Enter a valid numeric account number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(); // Flush the buffer newline
        
        cout << "Enter Account Holder Name: ";
        cin.getline(accountHolderName, 50);
        
        cout << "Enter Initial Deposit Amount: $";
        while (!(cin >> balance) || balance < 0) {
            cout << "Invalid amount. Enter a positive opening balance: $";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "\nAccount Successfully Created!";
    }

    // Core Feature: Balance Check / Account Summary View
    void displayAccountDetails() const {
        cout << "\n-----------------------------------";
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nAccount Holder : " << accountHolderName;
        cout << "\nCurrent Balance: $" << fixed << setprecision(2) << balance;
        cout << "\n-----------------------------------";
    }

    // Core Feature: Deposit Funds
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\n$" << amount << " deposited successfully.";
        } else {
            cout << "\nDeposit amount must be positive.";
        }
    }

    // Core Feature: Withdrawal Funds
    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\nWithdrawal amount must be positive.";
            return false;
        }
        if (amount > balance) {
            cout << "\nInsufficient Funds! Transaction rejected.";
            return false;
        }
        balance -= amount;
        cout << "\n$" << amount << " withdrawn successfully.";
        return true;
    }

    // Encapsulation Accessor
    int getAccountNumber() const {
        return accountNumber;
    }
};

// ==========================================
// SECURE FILE MANAGEMENT LAYER
// ==========================================
const string DB_FILE = "secure_vault.dat";

// Save newly created record securely to binary file
void writeRecordToFile() {
    BankAccount account;
    account.createAccount();

    ofstream outFile(DB_FILE, ios::binary | ios::app);
    if (!outFile) {
        cout << "\nError accessing storage file!";
        return;
    }
    
    // Direct memory block serialization
    outFile.write(reinterpret_cast<char*>(&account), sizeof(BankAccount));
    outFile.close();
}

// Fetch and display data directly from storage (Balance Check)
void executeBalanceInquiry(int accNum) {
    BankAccount account;
    ifstream inFile(DB_FILE, ios::binary);
    if (!inFile) {
        cout << "\nNo customer records found. Open an account first!";
        return;
    }

    bool matched = false;
    while (inFile.read(reinterpret_cast<char*>(&account), sizeof(BankAccount))) {
        if (account.getAccountNumber() == accNum) {
            account.displayAccountDetails();
            matched = true;
            break;
        }
    }
    inFile.close();

    if (!matched) {
        cout << "\nAccount number " << accNum << " could not be found.";
    }
}

// Modify file stream blocks in place for Deposits/Withdrawals
void performSecureTransaction(int accNum, int code) {
    BankAccount account;
    fstream file(DB_FILE, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\nDatabase file unavailable!";
        return;
    }

    bool matched = false;
    double transactionAmount;

    while (file.read(reinterpret_cast<char*>(&account), sizeof(BankAccount))) {
        if (account.getAccountNumber() == accNum) {
            matched = true;
            account.displayAccountDetails();

            if (code == 1) { // Process Deposit
                cout << "\nEnter amount to Deposit: $";
                cin >> transactionAmount;
                account.deposit(transactionAmount);
            } 
            else if (code == 2) { // Process Withdrawal
                cout << "\nEnter amount to Withdraw: $";
                cin >> transactionAmount;
                if (!account.withdraw(transactionAmount)) {
                    file.close();
                    return; // Abort saving if rules are violated
                }
            }

            // Reposition write head directly back to the matching block start
            int offset = -1 * static_cast<int>(sizeof(BankAccount));
            file.seekp(offset, ios::cur);
            
            // Rewrite modified structure to disk
            file.write(reinterpret_cast<char*>(&account), sizeof(BankAccount));
            cout << "\nCustomer data safely synchronized to disk.";
            break;
        }
    }
    file.close();

    if (!matched) {
        cout << "\nAccount matching profile not found.";
    }
}

// ==========================================
// CONSOLE APPLICATION SYSTEM MENU
// ==========================================
int main() {
    int userChoice;
    int searchId;

    do {
        cout << "\n\n=================================";
        cout << "\n   SECURE BANK APPLICATION UI   ";
        cout << "\n=================================";
        cout << "\n1. Open Account";
        cout << "\n2. Deposit Cash";
        cout << "\n3. Withdraw Cash";
        cout << "\n4. Balance Inquiry Check";
        cout << "\n5. Exit Application";
        cout << "\nEnter Action Choice (1-5): ";
        
        if (!(cin >> userChoice)) {
            cout << "Invalid key detected. Use option numbers 1 through 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (userChoice) {
            case 1:
                writeRecordToFile();
                break;
            case 2:
                cout << "\nEnter Target Account Number: ";
                cin >> searchId;
                performSecureTransaction(searchId, 1);
                break;
            case 3:
                cout << "\nEnter Target Account Number: ";
                cin >> searchId;
                performSecureTransaction(searchId, 2);
                break;
            case 4:
                cout << "\nEnter Target Account Number: ";
                cin >> searchId;
                executeBalanceInquiry(searchId);
                break;
            case 5:
                cout << "\nSession terminated securely. System offline.\n";
                break;
            default:
                cout << "\nSelection index does not exist.";
        }
    } while (userChoice != 5);

    return 0;
}