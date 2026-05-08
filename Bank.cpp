//Benjamin Hasanbegović
//Jednostavni bankovni sistem

#include<iostream>
#include<string>
#include<vector>
using namespace std;

class Account{
    
    int accountNumber;
    string ownerName;
    double balance;
    int pin;

    public:
        Account(int accountNumber,string ownerName,double balance,int pin){
            this->accountNumber=accountNumber;
            this->ownerName=ownerName;
            this->balance=balance;
            this->pin=pin;
        }

    int getAccountNumber() const {
        return accountNumber;
    }

    string getOwnerName() const {
        return ownerName;
    }

    double getBalance() const{
        return balance;
    }

    bool checkPin(int enteredPin) const{
        return pin==enteredPin;
    }   //Method to check if Pin is correct

    void deposit(double amount)  {

        if(amount>0){
            balance+=amount;
            cout<<"Successfully deposited "<<amount<<endl;
        }
        else{
            cout<<"Deposit amount must be positive! "<<endl;
        }
    }   //Method for depositing money in to the account


     bool withdraw(double amount) {

        if (amount <= 0) {
            cout << "Withdraw amount must be positive!" << endl;
            return false;
        }        
        if (amount > balance) {
            cout << "Insufficient funds! Available balance: " << balance << endl;
            return false;
        }
        balance -= amount;
        cout << "Successfully withdrew " << amount << endl;
        return true;
    }   //Method for withdrawing money from the account

    void display() const {

        cout << "Account Number: " << accountNumber << endl;
        cout << "Owner Name: " << ownerName << endl;
        cout << "Balance: " << balance << endl;
    }   // Method for showing account information (account number,owner name and balance)
};

class Bank {

    vector<Account> accounts;
    int nextAccountNumber;
    int findAccountNumber(int accNo) const {

        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNo)
                return i;
        }
        return -1;
    } // Finding account

public:

    Bank() : nextAccountNumber(1001) {}
        
    int authenticate(int accNo, int enteredPin) const {
        int idx = findAccountNumber(accNo);

        if (idx == -1) return -1;

        if (accounts[idx].checkPin(enteredPin))
            return idx;

        return -1;
    }   //Authetication function

    void createAccount(const string& name,double initialDeposit,int pin) {

        if (initialDeposit < 0) {
            cout << "Initial deposit cannot be negative!" << endl;
            return;
        }   //Error message if the user inserts a negative integer as deposit

        int accNo = nextAccountNumber++;
        accounts.emplace_back(accNo,name,initialDeposit,pin);
        cout << "Account created successfully!" << endl;
        cout << "Your account number is: "<< accNo << endl;
    }   // Account creation

    void depositToAccount(int accNo,int enteredPin,double amount) {

        int idx = authenticate(accNo, enteredPin);

        if (idx == -1) {
            cout << "Incorrect PIN or account number!" << endl;
            return;
        }   
        accounts[idx].deposit(amount);
    }   // Method for depositing money to account

    void withdrawFromAccount(int accNo,int enteredPin,double amount) {

        int idx = authenticate(accNo, enteredPin);

        if (idx == -1) {
            cout << "Incorrect PIN or account number!" << endl;
            return;
        }
        accounts[idx].withdraw(amount);
    }   //Withdrawing money from a existing account

    void displayAccount(int accNo,int enteredPin) const {

        int idx = authenticate(accNo, enteredPin);

        if (idx == -1) {
            cout << "Incorrect PIN or account number!" << endl;
            return;
        }
        accounts[idx].display();
    }   //Account display and error message if account not existing

    void showAllAccounts() const {

        if (accounts.empty()) {
            cout << "No accounts in the bank." << endl;
            return;
        }
        cout << "\n=== All Bank Accounts ===" << endl;

        for (const auto& acc : accounts) {
            acc.display();
            cout << "------------------------" << endl;
        }
    }   //Display of all created acounts in the program
};


int main() {
    Bank bank;
    int choice;
    string name;
    int accNo;
    int pin;
    double amount;

    cout << "===== Welcome=====" << endl;

    do {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Check Account Balance" << endl;
        cout << "5. Show All Accounts (Admin)" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }

        //Main menu

        switch (choice) {
        case 1:
        cout << "Enter owner name: ";
        cin.ignore();
        getline(cin, name);
        
        do {
            cout << "Create a 4-digit PIN: ";
            cin >> pin;

        if(pin < 1000 || pin > 9999) {
            cout << "PIN must contain exactly 4 digits!"<< endl;
    }
} while(pin < 1000 || pin > 9999);
        
        cout << "Enter initial deposit: ";
        cin >> amount;
    bank.createAccount(name, amount, pin);

    break;
        //Account creation and making first deposit

        case 2:
            cout << "Enter account number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> pin;
            cout << "Enter amount to deposit: ";
            cin >> amount;
            bank.depositToAccount(accNo,pin,amount);
            break;
        //Money deposit 

        case 3:
            cout << "Enter account number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> pin;
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            bank.withdrawFromAccount(accNo,pin,amount);
            break;
        //Money withdraw

        case 4:
            cout << "Enter account number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> pin;
            bank.displayAccount(accNo,pin);
            break;
        //Checks the amount of money in the account

        case 5:
            bank.showAllAccounts();
            break;
        //Shows every account that is created

        case 6:
            cout << "Thank you for using this Bank system. Goodbye!" << endl;
            break;
        //Exit

        default:
            cout << "Invalid choice! Please try again." << endl;
        }// Error if invalid number is entered        
    } while (choice != 6);

    return 0;
}