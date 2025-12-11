#include "../include/bank.h"

void Bank::createAccount() {
    string name;
    int accNo;
    float balance;

    cout << "Enter Name: ";
    cin >> name;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cout << "Initial Deposit: ";
    cin >> balance;

    ofstream file("../data/accounts.txt", ios::app);
    file << accNo << " " << name << " " << balance << endl;
    file.close();

    cout << "Account Created Successfully!" << endl;
}

void Bank::deposit() {
    int accNo;
    float amount;
    bool found = false;

    cout << "Enter Account Number: ";
    cin >> accNo;
    cout << "Enter Deposit Amount: ";
    cin >> amount;

    ifstream file("../data/accounts.txt");
    ofstream temp("../data/temp.txt");

    int fileAcc;
    string name;
    float balance;

    while (file >> fileAcc >> name >> balance) {
        if (fileAcc == accNo) {
            balance += amount;
            found = true;
        }
        temp << fileAcc << " " << name << " " << balance << endl;
    }

    file.close();
    temp.close();

    remove("../data/accounts.txt");
    rename("../data/temp.txt", "../data/accounts.txt");

    if (found)
        cout << "Amount Deposited Successfully!" << endl;
    else
        cout << "Account Not Found!" << endl;
}

void Bank::withdraw() {
    int accNo;
    float amount;
    bool found = false;

    cout << "Enter Account Number: ";
    cin >> accNo;
    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    ifstream file("../data/accounts.txt");
    ofstream temp("../data/temp.txt");

    int fileAcc;
    string name;
    float balance;

    while (file >> fileAcc >> name >> balance) {
        if (fileAcc == accNo) {
            if (balance >= amount) {
                balance -= amount;
                found = true;
            } else {
                cout << "Insufficient Balance!" << endl;
            }
        }
        temp << fileAcc << " " << name << " " << balance << endl;
    }

    file.close();
    temp.close();

    remove("../data/accounts.txt");
    rename("../data/temp.txt", "../data/accounts.txt");

    if (found)
        cout << "Amount Withdrawn Successfully!" << endl;
}

void Bank::checkBalance() {
    int accNo;
    bool found = false;

    cout << "Enter Account Number: ";
    cin >> accNo;

    ifstream file("../data/accounts.txt");

    int fileAcc;
    string name;
    float balance;

    while (file >> fileAcc >> name >> balance) {
        if (fileAcc == accNo) {
            found = true;
            cout << "\n--- Account Details ---\n";
            cout << "Name: " << name << endl;
            cout << "Balance: " << balance << endl;
        }
    }

    if (!found)
        cout << "Account Not Found!" << endl;
}

int main() {
    Bank b;
    int choice;

    while (true) {
        cout << "\n--- BANK MENU ---\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: b.createAccount(); break;
        case 2: b.deposit(); break;
        case 3: b.withdraw(); break;
        case 4: b.checkBalance(); break;
        case 5: return 0;
        default: cout << "Invalid choice!" << endl;
        }
    }
}
