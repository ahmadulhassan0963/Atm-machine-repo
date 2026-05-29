#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Function prototype
void atm(long int balance[], int index, int &pin);

int main()
{
    string name[5] = {"ahmad", "hassan", "ali", "junaid", "usama"};
    int pass[5] = {1111, 2222, 3333, 4444, 5555};

    long int balance[5] = {100000, 50000, 75000, 200000, 150000};

    int reg;
    bool login = false;

    string user;
    int pin;
    int index = 0;

    while (true)
    {
        system("cls");

        cout << "\n\n\t\t******************************************************\n";
        cout << "\t\t\tWELCOME TO BANK ATM\n";
        cout << "\t\t******************************************************\n";

        cout << "\nPress:\n";
        cout << "0. If you are registered in this bank\n";
        cout << "1. If you are not registered in this bank\n";

        cin >> reg;

        // ================= NON REGISTERED USER =================
        if (reg == 1)
        {
            string uname;
            int upin;
            float money;
            int choice;
            int tempBalance = 100000;

            cout << "\n\t\t******************************************************\n";
            cout << "\tYOU ARE NOT REGISTERED\n";
            cout << "\tYOU CAN ONLY WITHDRAW MONEY\n";
            cout << "\t\t******************************************************\n";

            do
            {
                cin.ignore();

                cout << "\nEnter your name: ";
                getline(cin, uname);

                cout << "Enter 4-digit pin: ";
                cin >> upin;

                cout << "Enter amount to withdraw: ";
                cin >> money;

                if (money > 50000)
                {
                    cout << "\nYou cannot withdraw more than 50000 Rs.\n";
                }
                else if (money > tempBalance)
                {
                    cout << "\nInsufficient balance.\n";
                }
                else
                {
                    tempBalance -= money;

                    cout << "\nCongratulations " << uname
                         << ", you successfully withdrew "
                         << money << " Rs.\n";

                    cout << "Remaining Balance: " << tempBalance << endl;
                }

                cout << "\nPress:\n";
                cout << "1. Withdraw Again\n";
                cout << "0. Exit\n";

                cin >> choice;

            } while (choice == 1);
        }

        // ================= REGISTERED USER =================
        else if (reg == 0)
        {
            char again;

            do
            {
                login = false;

                cin.ignore();

                cout << "\nEnter your name: ";
                getline(cin, user);

                cout << "Enter your pin: ";
                cin >> pin;

                for (int i = 0; i < 5; i++)
                {
                    if (user == name[i] && pin == pass[i])
                    {
                        login = true;
                        index = i;
                        break;
                    }
                }

                if (login)
                {
                    cout << "\n\t\t******************************************************\n";
                    cout << "\t\tLOGIN SUCCESSFUL\n";
                    cout << "\t\t******************************************************\n";

                    atm(balance, index, pass[index]);
                }
                else
                {
                    cout << "\nInvalid username or pin.\n";
                }

                cout << "\nDo you want to login again? [Y/N]: ";
                cin >> again;

            } while (again == 'Y' || again == 'y');
        }

        else
        {
            cout << "\nInvalid choice.\n";
        }

        char exitChoice;

        cout << "\nDo you want to return to main menu? [Y/N]: ";
        cin >> exitChoice;

        if (exitChoice == 'N' || exitChoice == 'n')
        {
            break;
        }
    }

    cout << "\nThank you for using our ATM.\n";

    system("pause");

    return 0;
}

// ================= ATM FUNCTION =================

void atm(long int balance[], int index, int &pin)
{
    int choice;

    do
    {
        cout << "\n\n\t\t******************************************************\n";
        cout << "\t\t\tATM MENU\n";
        cout << "\t\t******************************************************\n";

        cout << "\n1. Balance Inquiry\n";
        cout << "2. Fast Cash\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Change Pin\n";
        cout << "5. Transfer Funds\n";
        cout << "6. Bill Payment\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        // ================= BALANCE =================
        case 1:
            cout << "\nYour current balance is: "
                 << balance[index] << " Rs.\n";
            break;

        // ================= FAST CASH =================
        case 2:
        {
            int amount;

            cout << "\nFAST CASH\n";
            cout << "1. 500 Rs\n";
            cout << "2. 1000 Rs\n";
            cout << "3. 5000 Rs\n";
            cout << "4. 10000 Rs\n";

            int option;
            cin >> option;

            switch (option)
            {
            case 1:
                amount = 500;
                break;

            case 2:
                amount = 1000;
                break;

            case 3:
                amount = 5000;
                break;

            case 4:
                amount = 10000;
                break;

            default:
                cout << "\nInvalid option.\n";
                continue;
            }

            if (balance[index] >= amount)
            {
                balance[index] -= amount;

                cout << "\nSuccessfully withdrew "
                     << amount << " Rs.\n";

                cout << "Remaining balance: "
                     << balance[index] << " Rs.\n";
            }
            else
            {
                cout << "\nInsufficient balance.\n";
            }

            break;
        }

        // ================= WITHDRAW =================
        case 3:
        {
            int withdraw;

            cout << "\nEnter amount to withdraw: ";
            cin >> withdraw;

            withdraw = abs(withdraw);

            if (balance[index] >= withdraw)
            {
                balance[index] -= withdraw;

                cout << "\nSuccessfully withdrew "
                     << withdraw << " Rs.\n";

                cout << "Remaining balance: "
                     << balance[index] << " Rs.\n";
            }
            else
            {
                cout << "\nInsufficient balance.\n";
            }

            break;
        }

        // ================= CHANGE PIN =================
        case 4:
        {
            int newPin;

            cout << "\nEnter new pin: ";
            cin >> newPin;

            pin = newPin;

            cout << "\nPin changed successfully.\n";

            break;
        }

        // ================= TRANSFER FUNDS =================
        case 5:
        {
            int accNo;
            string receiver;
            int amount;

            cout << "\nEnter receiver account number: ";
            cin >> accNo;

            cin.ignore();

            cout << "Enter receiver name: ";
            getline(cin, receiver);

            cout << "Enter amount to transfer: ";
            cin >> amount;

            amount = abs(amount);

            if (balance[index] >= amount)
            {
                balance[index] -= amount;

                cout << "\nSuccessfully transferred "
                     << amount << " Rs to "
                     << receiver << ".\n";

                cout << "Remaining balance: "
                     << balance[index] << " Rs.\n";
            }
            else
            {
                cout << "\nInsufficient balance.\n";
            }

            break;
        }

        // ================= BILL PAYMENT =================
        case 6:
        {
            int billType;
            int billAmount;

            cout << "\n1. Electricity Bill\n";
            cout << "2. Gas Bill\n";
            cout << "3. Water Bill\n";

            cout << "\nSelect bill type: ";
            cin >> billType;

            cout << "Enter bill amount: ";
            cin >> billAmount;

            billAmount = abs(billAmount);

            if (balance[index] >= billAmount)
            {
                balance[index] -= billAmount;

                cout << "\nBill paid successfully.\n";

                cout << "Remaining balance: "
                     << balance[index] << " Rs.\n";
            }
            else
            {
                cout << "\nInsufficient balance.\n";
            }

            break;
        }

        // ================= EXIT =================
        case 7:
            cout << "\nExiting ATM...\n";
            break;

        // ================= INVALID =================
        default:
            cout << "\nInvalid option.\n";
        }

    } while (choice != 7);
}