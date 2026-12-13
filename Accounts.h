//Accounts.h

#ifndef ACCOUNTS_H
#define ACCOUNTS_H

#include <vector>
#include "Account.h"

class Accounts {
private:
    // Vector storing pointers to Account objects
    std::vector<Account*> accounts;

public:
    // Destructor
    ~Accounts();

    // Adds an account to the vector
    void addAcct(Account* val);

    // Finds an account using its ID
    Account* findAcct(const int acctId);

    // Returns the account at a specific index
    Account* at(const int i) const;

    // Returns the total number of accounts
    int getSize() const;
};

#endif
