//main.cpp

/* Author(s): Haseeb Rehman, Student 2, Student 3, Student 4
        Description: This program implements a bank account system. The program
            displays a menu of several operations and prompts users to enter a
            selection. It supports checking and saving accounts. This system supports
            account creation, deposits, withdrawals, and transfers. It also has account
            specific rules such as transaction fees for checking accounts and a
            minimum balance.
        Tasks:
          Student 2:
              1. Create AccountSavings.h
              2. Create AccountSavings.cpp
              3. Add getter/setter for minimumBalance
              4. Documentation/pseudocode
          Student 3:
              1. Create AccountChecking.h
              2. Create AccountChecking.cpp
              3. Add getter/setter for transactionFee
              4. Documentation/pseudocode
          Haseeb Rehman:
              1. Update account class
                a. Modify Account.h
                b. Modify Account.cpp
              2. debugging/conformity check
              3. Documentation/pseudocode
          Student 4:
              1. Update accounts and account system
                a. Update account creation menu
                b. Update transfer, withdraw, and deposit functionality
                c. Update file loading and saving
              2. Convert storage to vector <Account*>
              3. Documentation/pseudocode
*/

#include <iostream>
#include <limits>
#include "AccountSystem.h"

using namespace std;

// prints the department, course and student information banner
void printHeader()
{
    cout << "+------------------------------------------------+" << endl;
    cout << "|           Multi-Account Banking System         |" << endl;
    cout << "|        Developed by Haseeb Rehman & Team       |" << endl;
    cout << "+------------------------------------------------+" << endl;
}

// prints the menu of account operations
void printMenu()
{
    cout << "+--------------------------------------+" << endl;
    cout << "|       Enter account selection        |" << endl;
    cout << "| 1 : Add new account                  |" << endl;
    cout << "| 2 : Deposit into account             |" << endl;
    cout << "| 3 : Withdraw from account            |" << endl;
    cout << "| 4 : Transfer into account            |" << endl;
    cout << "| 5 : Print a list of all accounts     |" << endl;
    cout << "| 6 : End transaction (Exit)           |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "> ";
}

int main()
{
    AccountSystem bank;   // bank account system object
    int choice = 0;       // user's menu selection

    printHeader();

    // load existing customer accounts when the system starts
    bank.loadAccounts("accounts.dat");

    // repeat the menu until the user chooses to exit
    do
    {
        printMenu();
        cin >> choice;

        // handle non-integer input so the program does not loop forever
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice)
        {
            case 1:
                bank.addAccount();
                break;
            case 2:
                bank.deposit();
                break;
            case 3:
                bank.withdraw();
                break;
            case 4:
                bank.transfer();
                break;
            case 5:
                bank.printAccounts();
                break;
            case 6:
                // save customer accounts before exiting
                bank.saveAccounts("accounts.dat");
                cout << "Thank you for running the program. Goodbye!" << endl;
                break;
            default:
                cout << "Error: Invalid selection. Enter a value between 1-6."
                     << endl;
                break;
        }
    } while (choice != 6);

    return 0;
}
