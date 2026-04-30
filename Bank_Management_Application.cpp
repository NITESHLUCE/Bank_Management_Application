#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class Account {
private:
    int acno;
    char name[50];
    int deposit;
    char type;

public:
    void create_account() {
        cout << "\nEnter The account No. : "; cin >> acno;
        cout << "Enter The Name of The account Holder : "; 
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Type of The account (S/C) : "; cin >> type;
        cout << "Enter The Initial amount (>=500 for Saving and >=1000 for Current) : "; cin >> deposit;
        cout << "\n\nAccount Created..";
    }

    void show_account() const {
        cout << "\nAccount No. : " << acno;
        cout << "\nAccount Holder Name : " << name;
        cout << "\nType of Account : " << type;
        cout << "\nBalance amount : " << deposit;
    }

    void dep(int x) { deposit += x; }
    void draw(int x) { deposit -= x; }
    int retacno() const { return acno; }
    int retdeposit() const { return deposit; }
};

// Function to write record in binary file
void write_account() {
    Account ac;
    ac.create_account();
    ofstream outFile("bank.dat", ios::binary | ios::app);
    outFile.write(reinterpret_cast<char*>(&ac), sizeof(Account));
    outFile.close();
}

// Function to deposit/withdraw amount
void deposit_withdraw(int n, int option) {
    int amt;
    bool found = false;
    Account ac;
    fstream File("bank.dat", ios::binary | ios::in | ios::out);
    if (!File) {
        cout << "File could not be open !! Press any Key...";
        return;
    }
    while (!File.eof() && found == false) {
        File.read(reinterpret_cast<char*>(&ac), sizeof(Account));
        if (ac.retacno() == n) {
            ac.show_account();
            if (option == 1) {
                cout << "\n\nTO DEPOSIT AMOUNT ";
                cout << "\nEnter The amount to be deposited: "; cin >> amt;
                ac.dep(amt);
            }
            if (option == 2) {
                cout << "\n\nTO WITHDRAW AMOUNT ";
                cout << "\nEnter The amount to be withdraw: "; cin >> amt;
                int bal = ac.retdeposit() - amt;
                if (bal < 0) cout << "Insufficience balance";
                else ac.draw(amt);
            }
            int pos = (-1) * static_cast<int>(sizeof(ac));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*>(&ac), sizeof(Account));
            cout << "\n\n\t Record Updated";
            found = true;
        }
    }
    File.close();
    if (found == false) cout << "\n\n Record Not Found ";
}

int main() {
    int ch, num;
    do {
        cout << "\n\n\tBANK MANAGEMENT SYSTEM";
        cout << "\n\n\t01. NEW ACCOUNT";
        cout << "\n\t02. DEPOSIT AMOUNT";
        cout << "\n\t03. WITHDRAW AMOUNT";
        cout << "\n\t04. BALANCE ENQUIRY";
        cout << "\n\t05. EXIT";
        cout << "\n\n\tSelect Your Option (1-5): "; cin >> ch;

        switch (ch) {
        case 1: write_account(); break;
        case 2: cout << "\n\tEnter The account No. : "; cin >> num;
                deposit_withdraw(num, 1); break;
        case 3: cout << "\n\tEnter The account No. : "; cin >> num;
                deposit_withdraw(num, 2); break;
        case 4: cout << "\n\tEnter The account No. : "; cin >> num;
                deposit_withdraw(num, 3); break; // Only shows account info
        case 5: cout << "\n\tThanks for using bank management system"; break;
        default: cout << "\a";
        }
    } while (ch != 5);
    return 0;
}