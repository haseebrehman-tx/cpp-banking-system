//AccountSaving.cpp

#include "AccountSaving.h"

// Default constructor: base class sets id, name and balance;
// mark this account as a saving account and start with no minimum.
AccountSaving::AccountSaving() : Account()
{
    minimumBalance = 0.0f;
    setAccountType(2);   // 2 = saving account
}

// Copy constructor: copy base class data, then the minimum balance
AccountSaving::AccountSaving(const AccountSaving& other) : Account(other)
{
    minimumBalance = other.minimumBalance;
}

// Destructor: base class destructor frees the dynamic account id
AccountSaving::~AccountSaving()
{
}

// Assignment operator: copy base class data, then the minimum balance
AccountSaving& AccountSaving::operator=(const AccountSaving& other)
{
    if (this != &other)
    {
        Account::operator=(other);
        minimumBalance = other.minimumBalance;
    }
    return *this;
}

float AccountSaving::getMinimumBalance() const
{
    return minimumBalance;
}

void AccountSaving::setMinimumBalance(float amount)
{
    minimumBalance = amount;
}

// Withdraws the amount only if it is positive and the balance
// stays at or above the minimum balance afterwards.
bool AccountSaving::withdraw(float amount)
{
    if (amount <= 0)
    {
        return false;
    }

    if (getBalance() - amount < minimumBalance)
    {
        return false;   // would drop below the minimum balance
    }

    setBalance(getBalance() - amount);
    return true;
}

// For a saving account, the threshold is the minimum balance
float AccountSaving::getAccountThreshold() const
{
    return minimumBalance;
}
