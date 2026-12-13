//AccountSaving.h

#ifndef ACCOUNTSAVING_H
#define ACCOUNTSAVING_H

#include "Account.h"

// Saving account: inherits from Account and adds a minimum balance
// that the account is not allowed to drop below on a withdrawal.
class AccountSaving : public Account
{
private:
    float minimumBalance;   // lowest balance allowed after a withdrawal

public:
    AccountSaving();
    AccountSaving(const AccountSaving& other);
    ~AccountSaving();
    AccountSaving& operator=(const AccountSaving& other);

    float getMinimumBalance() const;
    void setMinimumBalance(float amount);

    // overridden from Account
    bool withdraw(float amount);
    float getAccountThreshold() const;
};

#endif
