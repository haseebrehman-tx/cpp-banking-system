//Accounts.cpp

#include "Accounts.h"

using namespace std;

// Destructor: deletes all dynamically allocated
// Account objects stored in the vector.
Accounts::~Accounts() {
    for (int i = 0; i < getSize(); i++) {
        delete accounts[i];
    }

    accounts.clear();
}

// Adds a new Account pointer to the vector.
void Accounts::addAcct(Account* val) {
    accounts.push_back(val);
}

// Searches for an account using the account ID.
// Returns the Account pointer if found.
// Returns nullptr if the account does not exist.
Account* Accounts::findAcct(const int acctId) {
    for (int i = 0; i < getSize(); i++) {
        if (accounts[i]->getAcctId() == acctId) {
            return accounts[i];
        }
    }

    return nullptr;
}

// Returns the Account pointer stored at index i.
// Returns nullptr if the index is invalid.
Account* Accounts::at(const int i) const {
    if (i >= 0 && i < getSize()) {
        return accounts[i];
    }

    return nullptr;
}

// Returns the total number of accounts stored.
int Accounts::getSize() const {
    return static_cast<int>(accounts.size());
}

