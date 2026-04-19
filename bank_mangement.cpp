#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const {
        cout << "\nAccount Number: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    void deposit() {
        float amt;
        cout << "Enter Amount to Deposit: ";
        cin >> amt;
        balance += amt;
        cout << "Amount Deposited Successfully!\n";
    }

    void withdraw() {
        float amt;
        cout << "Enter Amount to Withdraw: ";
        cin >> amt;
        if (amt <= balance) {
            balance -= amt;
            cout << "Withdrawal Successful!\n";
        } else {
            cout << "Insufficient Balance!\n";
        }
    }

    int getAccNo() const {
        return accNo;
    }
};

// -------- FILE FUNCTIONS --------

void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));
    outFile.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAccount(int n) {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);

    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() == n) {
            acc.showAccount();
            found = true;
        }
    }

    if (!found)
        cout << "\nAccount not found!\n";

    inFile.close();
}

void depositWithdraw(int n, int option) {
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;
    while (!file.eof() && !found) {
        streampos pos = file.tellg();
        if (file.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
            if (acc.getAccNo() == n) {
                acc.showAccount();

                if (option == 1)
                    acc.deposit();
                else
                    acc.withdraw();

                file.seekp(pos);
                file.write(reinterpret_cast<char*>(&acc), sizeof(acc));

                cout << "\nUpdated Record:\n";
                acc.showAccount();
                found = true;
            }
        }
    }

    if (!found)
        cout << "\nAccount not found!\n";

    file.close();
}

// -------- MAIN FUNCTION --------

int main() {
    int choice, accNo;

    do {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Account Details";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 1);
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 2);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            displayAccount(accNo);
            break;

        case 5:
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
