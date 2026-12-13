//AccountChecking.h
#ifndef ACCOUNTCHECKING_H
#define ACCOUNTCHECKING_H

#include "Account.h"

// Checking account inherits from the Account base class
class AccountChecking : public Account
{
private:
    float transactionFee;   // Fee charged per transaction

public:
    AccountChecking();
    AccountChecking(const AccountChecking& other);
    ~AccountChecking();

    AccountChecking& operator=(const AccountChecking& other);

    // Getter and setter for the transaction fee
    float getTransactionFee() const;
    void setTransactionFee(float amount);

    // Overridden functions from the Account class
    bool deposit(float amount) override;
    bool withdraw(float amount) override;
    float getAccountThreshold() const override;
};

#endif
