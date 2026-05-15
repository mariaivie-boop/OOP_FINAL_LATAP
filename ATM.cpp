#include <iostream>
#include <fstream>
using namespace std;

class Account {

public:
    int id;
    string name;
    string pin;
    double balance;

    void checkBalance() {
        cout << "\nBalance: " << balance << endl;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposit successful!" << endl;
    }

    void withdraw(double amount) {

        if(amount > balance) {
            cout << "Insufficient balance!" << endl;
        }
        else {
            balance -= amount;
            cout << "Withdraw successful!" << endl;
        }
    }

    void changePin(string newPin) {
        pin = newPin;
        cout << "PIN changed successfully!" << endl;
    }
};

int main() {

    Account user[5];

   
    ifstream infile("accounts.txt");

    if(!infile) {
        cout << "File not found!" << endl;
        return 0;
    }

    // READ FILE
    for(int i = 0; i < 5; i++) {

        infile >> user[i].id
               >> user[i].name
               >> user[i].pin
               >> user[i].balance;
    }

    infile.close();

    // LOGIN
    string inputName, inputPin;
    int index = -1;

    cout << "===== ATM LOGIN =====" << endl;

    cout << "Enter Name: ";
    cin >> inputName;

    cout << "Enter PIN: ";
    cin >> inputPin;

   
    for(int i = 0; i < 5; i++) {

        if(user[i].name == inputName &&
           user[i].pin == inputPin) {

            index = i;
            break;
        }
    }

    if(index == -1) {
        cout << "Invalid login!" << endl;
        return 0;
    }

    int choice;
    double amount;
    string newPin;

    do {

        cout << "\n===== ATM MENU =====" << endl;
        cout << "1. Check Balance" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Change PIN" << endl;
        cout << "5. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                user[index].checkBalance();
                break;

            case 2:
                cout << "Enter amount: ";
                cin >> amount;

                user[index].deposit(amount);
                break;

            case 3:
                cout << "Enter amount: ";
                cin >> amount;

                user[index].withdraw(amount);
                break;

            case 4:
                cout << "Enter new PIN: ";
                cin >> newPin;

                user[index].changePin(newPin);
                break;

            case 5:
                cout << "Thank you for using ATM!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while(choice != 5);

 
    ofstream outfile("accounts.txt");

    for(int i = 0; i < 5; i++) {

        outfile << user[i].id << " "
                << user[i].name << " "
                << user[i].pin << " "
                << user[i].balance << endl;
    }

    outfile.close();

    return 0;
}