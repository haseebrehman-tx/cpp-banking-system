//AccountSystem.cpp

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include "AccountSystem.h"
#include "Account.h"
#include "AccountChecking.h"
#include "AccountSaving.h"

using namespace std;

// account type codes used in the menu and in file (Checking = 1, Saving = 2)
static const int TYPE_CHECKING = 1;
static const int TYPE_SAVING = 2;

// Print prompt and read one integer. If the user does not enter an
// int,  bad input is discarded and false is returned.
bool AccountSystem::readInt(const string& prompt, int& value)
{
    cout << prompt;
    if (!(cin >> value))
    {
        cin.clear();                                          // reset error flags
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // discard bad line
        cout << "Error: invalid input." << endl;
        return false;
    }
    return true;
}

// Print prompt and read one float. If the user does not enter a
// number, bad input is discarded and false is returned.
bool AccountSystem::readFloat(const string& prompt, float& value)
{
    cout << prompt;
    if (!(cin >> value))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: invalid input." << endl;
        return false;
    }
    return true;
}

// Prompts for account type and the account details, creates  dynamic
// AccountChecking or AccountSaving object, and adds it to container if
// account id does not already exist.
void AccountSystem::addAccount()
{
    int type;            // account type entered by the user (1 or 2)
    int id;              // account id entered by the user
    string name;         // customer account name (may contain spaces)
    float amount;        // initial deposit amount
    float threshold;     // transaction fee (checking) or minimum balance (saving)
    Account* newAcct;    // pointer to the new dynamic account object

    cout << fixed << setprecision(2);

    // ask for account type and reject anything other than 1 or 2
    if (!readInt("Enter account type (1: checking, 2: saving): ", type))
    {
        return;
    }
    if (type != TYPE_CHECKING && type != TYPE_SAVING)
    {
        cout << "Error: invalid account type. Account type (1: checking, 2: saving)" << endl;
        return;
    }

    // do not allow duplicate account ids
    if (!readInt("Enter account id: ", id))
    {
        return;
    }
    if (accts.findAcct(id) != nullptr)
    {
        cout << "Error: account id " << id << " already exists." << endl;
        return;
    }

    // read full line for the name (use 'ws' to skip the newline left by the last read)
    cout << "Enter customer account name: ";
    getline(cin >> ws, name);

    if (!readFloat("Enter initial deposit amount: $ ", amount))
    {
        return;
    }
    if (amount < 0)
    {
        cout << "Error: initial deposit cannot be negative." << endl;
        return;
    }

    // last question depends on account type
    if (type == TYPE_CHECKING)
    {
        if (!readFloat("Enter the transaction fee: ", threshold))
        {
            return;
        }
    }
    else
    {
        if (!readFloat("Enter the minimum balance: ", threshold))
        {
            return;
        }
    }
    if (threshold < 0)
    {
        cout << "Error: the amount cannot be negative." << endl;
        return;
    }

    // create object of correct derived class; it is stored through
    // Account pointer so container can hold both kinds of accounts
    if (type == TYPE_CHECKING)
    {
        AccountChecking* checking = new AccountChecking();
        checking->setTransactionFee(threshold);
        newAcct = checking;
    }
    else
    {
        AccountSaving* saving = new AccountSaving();
        saving->setMinimumBalance(threshold);
        newAcct = saving;
    }

    // fill in common data using the mutators of the base class
    // (initial deposit is stored directly, so no fee charged for it)
    newAcct->setAcctId(id);
    newAcct->setName(name);
    newAcct->setBalance(amount);
    newAcct->setAccountType(type);

    accts.addAcct(newAcct);

    cout << "Added new account id " << id
         << " with initial balance $" << amount << endl;
}

// Prompt for account id and amount, then deposit into that account.
void AccountSystem::deposit()
{
    int id;           // account id to deposit into
    float amount;     // deposit amount
    Account* acct;    // pointer to matching account

    cout << fixed << setprecision(2);

    if (accts.getSize() == 0)
    {
        cout << "Empty account list." << endl;
        return;
    }

    if (!readInt("Enter account id: ", id))
    {
        return;
    }

    acct = accts.findAcct(id);
    if (acct == nullptr)
    {
        cout << "Error: account with id " << id << " not found." << endl;
        return;
    }

    if (!readFloat("Enter the deposit amount: $ ", amount))
    {
        return;
    }

    // virtual call --> checking account subtracts transaction fee,
    // and deposit returns false if amount is not accepted
    if (!acct->deposit(amount))
    {
        cout << "Error: failed to deposit $" << amount
             << " into account id " << id << endl;
        return;
    }

    cout << "Deposited $" << amount << " into account id " << id << endl;
}

// Prompt for account id and amount, then withdraw from that account.
// Each account type decides if withdrawal is allowed (virtual call).
void AccountSystem::withdraw()
{
    int id;           // account id --> withdraw from
    float amount;     // withdrawal amount
    Account* acct;    // pointer to matching account

    cout << fixed << setprecision(2);

    if (accts.getSize() == 0)
    {
        cout << "Empty account list." << endl;
        return;
    }

    if (!readInt("Enter account id: ", id))
    {
        return;
    }

    acct = accts.findAcct(id);
    if (acct == nullptr)
    {
        cout << "Error: account with id " << id << " not found." << endl;
        return;
    }

    if (!readFloat("Enter the withdraw amount: $ ", amount))
    {
        return;
    }

    // checking account includes transaction fee and saving accounts keep
    // minimum balance, so account decides if successful
    if (acct->withdraw(amount))
    {
        cout << "Withdrawn $" << amount << " from account id " << id << endl;
    }
    else
    {
        cout << "Error: failed to withdraw $" << amount
             << " from account id " << id << endl;
    }
}

// Prompt for source and destination account ids, then transfer money
// using overloaded += operator (destAcct += srcAcct), prompt for
//transfer amount and print result.
void AccountSystem::transfer()
{
    int srcId;           // source account id
    int destId;          // destination account id
    Account* srcAcct;    // pointer to source account
    Account* destAcct;   // pointer to destination account

    if (accts.getSize() == 0)
    {
        cout << "Empty account list." << endl;
        return;
    }

    if (!readInt("Enter source account id: ", srcId))
    {
        return;
    }
    if (!readInt("Enter destination account id: ", destId))
    {
        return;
    }

    srcAcct = accts.findAcct(srcId);
    destAcct = accts.findAcct(destId);

    if (srcAcct == nullptr || destAcct == nullptr)
    {
        cout << "Error: Source or destination account number not found. "
             << "Operation failed." << endl;
        return;
    }

    if (srcId == destId)
    {
        cout << "Error: Source and destination accounts are the same. "
             << "Operation failed." << endl;
        return;
    }

    // overloaded operator handles amount, balance check and messages
    *destAcct += *srcAcct;
}

// Prints all accounts in a table
void AccountSystem::printAccounts() const
{
    if (accts.getSize() == 0)
    {
        cout << "Empty account list." << endl;
        return;
    }

    // build header first so border lines can match its length
    ostringstream header;
    header << "| " << left << setw(4) << "Acct"
           << " | " << setw(21) << "Customer Account Name"
           << " | " << setw(11) << "Balance"
           << " | " << setw(8) << "Type"
           << " | " << setw(9) << "Fee/Min." << " |";
    const string border = "+" + string(header.str().length() - 2, '-') + "+";

    cout << border << endl;
    cout << header.str() << endl;
    cout << border << endl;

    // one row per account
    for (int i = 0; i < accts.getSize(); i++)
    {
        const Account* acct = accts.at(i);

        // money columns format:"$ 1234.56"
        ostringstream balanceText;
        ostringstream thresholdText;
        balanceText << fixed << setprecision(2) << "$ " << acct->getBalance();
        thresholdText << fixed << setprecision(2) << "$ " << acct->getAccountThreshold();

        string typeText = (acct->getAccountType() == TYPE_CHECKING) ? "Checking" : "Saving";

        cout << "| " << left << setw(4) << acct->getAcctId()
             << " | " << setw(21) << acct->getName()
             << " | " << right << setw(11) << balanceText.str()
             << " | " << left << setw(8) << typeText
             << " | " << right << setw(9) << thresholdText.str()
             << " |" << endl;
        cout << border << endl;
    }
    cout << left;
}

// Read all accounts from given file, format:
// account id,account type,fee or minimum balance,balance,customer name
void AccountSystem::loadAccounts(const string& fileName)
{
    ifstream inFile(fileName.c_str());   // input file stream
    string line;                         // one line (one account) from file
    int lineNumber = 0;                  // used in warning messages

    if (!inFile.is_open())
    {
        cout << "Error: unable to open " << fileName << "." << endl;
        return;
    }

    while (getline(inFile, line))
    {
        lineNumber++;

        // remove Windows carriage return if present
        if (!line.empty() && line[line.size() - 1] == '\r')
        {
            line.erase(line.size() - 1);
        }
        if (line.empty())
        {
            continue;   // skip blank lines
        }

        // split line at commas
        stringstream ss(line);
        string idStr, typeStr, thresholdStr, balStr, name;

        if (!getline(ss, idStr, ',') || !getline(ss, typeStr, ',') ||
            !getline(ss, thresholdStr, ',') || !getline(ss, balStr, ',') ||
            !getline(ss, name))
        {
            cout << "Warning: skipped invalid record on line " << lineNumber << "." << endl;
            continue;
        }

        // convert text fields
        int id, type;
        float threshold, balance;
        try
        {
            id = stoi(idStr);
            type = stoi(typeStr);
            threshold = stof(thresholdStr);
            balance = stof(balStr);
        }
        catch (...)
        {
            cout << "Warning: skipped invalid record on line " << lineNumber << "." << endl;
            continue;
        }

        // skip unknown account types and duplicate ids in the file
        if ((type != TYPE_CHECKING && type != TYPE_SAVING) ||
            accts.findAcct(id) != nullptr)
        {
            cout << "Warning: skipped invalid record on line " << lineNumber << "." << endl;
            continue;
        }

        // create correct kind of account for type stored in the file
        Account* acct;
        if (type == TYPE_CHECKING)
        {
            AccountChecking* checking = new AccountChecking();
            checking->setTransactionFee(threshold);
            acct = checking;
        }
        else
        {
            AccountSaving* saving = new AccountSaving();
            saving->setMinimumBalance(threshold);
            acct = saving;
        }
        acct->setAcctId(id);
        acct->setAccountType(type);
        acct->setBalance(balance);
        acct->setName(name);
        accts.addAcct(acct);
    }

    inFile.close();
    cout << "Customer accounts loaded successfully." << endl;
}

// Writes all accounts to given file
void AccountSystem::saveAccounts(const string& fileName) const
{
    ofstream outFile(fileName.c_str());   // output file stream

    if (!outFile.is_open())
    {
        cout << "Error: unable to open " << fileName
             << " for saving." << endl;
        return;
    }

    outFile << fixed << setprecision(2);
    for (int i = 0; i < accts.getSize(); i++)
    {
        const Account* acct = accts.at(i);

        // getAccountThreshold() returns the fee (checking) or the minimum
        // balance (saving), so one line format works for both types
        outFile << acct->getAcctId() << ","
                << acct->getAccountType() << ","
                << acct->getAccountThreshold() << ","
                << acct->getBalance() << ","
                << acct->getName() << endl;
    }

    outFile.close();
}
