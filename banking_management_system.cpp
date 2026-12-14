#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

struct Account {
    string username;
    string password;
    double balance;
};

void registerUser() {
    Account user;

    cout << "\n===== ACCOUNT REGISTRATION =====\n";
    cout << "Enter username: ";
    cin >> user.username;
    cout << "Enter password: ";
    cin >> user.password;

    ifstream checkFile("accounts.txt");
    string existingUsername, existingPassword;
    double existingBalance;

    while (checkFile >> existingUsername >> existingPassword >> existingBalance) {
        if (existingUsername == user.username) {
            checkFile.close();
            cout << "\nUsername already exists!\n";
            return;
        }
    }
    checkFile.close();

    user.balance = 0.0;

    ofstream file("accounts.txt", ios::app);
    file << user.username << " "
         << user.password << " "
         << user.balance << endl;
    file.close();

    cout << "\nRegistration successful!\n";
}

bool loginUser(string &username) {
    string password;
    string storedUsername, storedPassword;
    double balance;

    cout << "\n===== USER LOGIN =====\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("accounts.txt");

    while (file >> storedUsername >> storedPassword >> balance) {
        if (username == storedUsername && password == storedPassword) {
            file.close();
            cout << "\nLogin successful!\n";
            return true;
        }
    }

    file.close();
    cout << "\nInvalid username or password!\n";
    return false;
}

double getBalance(string username) {
    string storedUsername, password;
    double balance;

    ifstream file("accounts.txt");

    while (file >> storedUsername >> password >> balance) {
        if (username == storedUsername) {
            file.close();
            return balance;
        }
    }

    file.close();
    return 0.0;
}

void updateBalance(string username, double newBalance) {
    Account accounts[100];
    int count = 0;

    ifstream file("accounts.txt");

    while (count < 100 &&
           file >> accounts[count].username
                >> accounts[count].password
                >> accounts[count].balance) {
        count++;
    }

    file.close();

    ofstream output("accounts.txt");

    for (int i = 0; i < count; i++) {
        if (accounts[i].username == username) {
            accounts[i].balance = newBalance;
        }

        output << accounts[i].username << " "
               << accounts[i].password << " "
               << accounts[i].balance << endl;
    }

    output.close();
}

void depositMoney(string username) {
    double amount;
    double balance = getBalance(username);

    cout << "\nEnter amount to deposit: ";
    cin >> amount;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid amount!\n";
        return;
    }

    if (amount <= 0) {
        cout << "Invalid deposit amount!\n";
        return;
    }

    balance += amount;
    updateBalance(username, balance);

    cout << fixed << setprecision(2);
    cout << "\nDeposit successful!\n";
    cout << "New balance: " << balance << endl;
}

void withdrawMoney(string username) {
    double amount;
    double balance = getBalance(username);

    cout << "\nEnter amount to withdraw: ";
    cin >> amount;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid amount!\n";
        return;
    }

    if (amount <= 0) {
        cout << "Invalid withdrawal amount!\n";
    } else if (amount > balance) {
        cout << "Insufficient balance!\n";
    } else {
        balance -= amount;
        updateBalance(username, balance);

        cout << fixed << setprecision(2);
        cout << "\nWithdrawal successful!\n";
        cout << "Remaining balance: " << balance << endl;
    }
}

void checkBalance(string username) {
    double balance = getBalance(username);

    cout << fixed << setprecision(2);
    cout << "\n===== ACCOUNT BALANCE =====\n";
    cout << "Username: " << username << endl;
    cout << "Available balance: " << balance << endl;
}

int main() {
    int choice;
    string username;

    do {
        cout << "\n================================\n";
        cout << "       BANKING MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Register Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice!\n";
            continue;
        }

        switch (choice) {
            case 1:
                registerUser();
                break;

            case 2:
                if (loginUser(username)) {
                    int option;

                    do {
                        cout << "\n===== BANK MENU =====\n";
                        cout << "1. Deposit Money\n";
                        cout << "2. Withdraw Money\n";
                        cout << "3. Check Balance\n";
                        cout << "4. Logout\n";
                        cout << "\nEnter your choice: ";
                        cin >> option;

                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(10000, '\n');
                            cout << "Invalid choice!\n";
                            continue;
                        }

                        switch (option) {
                            case 1:
                                depositMoney(username);
                                break;

                            case 2:
                                withdrawMoney(username);
                                break;

                            case 3:
                                checkBalance(username);
                                break;

                            case 4:
                                cout << "Logged out successfully!\n";
                                break;

                            default:
                                cout << "Invalid choice!\n";
                        }
                    } while (option != 4);
                }
                break;

            case 3:
                cout << "\nThank you for using our bank!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 3);

    return 0;
}
