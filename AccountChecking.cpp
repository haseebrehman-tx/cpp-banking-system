//AccountChecking.cpp

#include "AccountChecking.h"

// Default constructor: initialize base class attributes,
// set transaction fee to zero and account type to checking.
AccountChecking::AccountChecking() : Account()
{
    transactionFee = 0.0f;
    setAccountType(1);   // 1 = checking account
}

// Copy constructor: copy base class data,
// then copy the transaction fee.
AccountChecking::AccountChecking(const AccountChecking& other)
    : Account(other)
{
    transactionFee = other.transactionFee;
}

// Destructor: base class destructor frees
// the dynamically allocated account ID.
AccountChecking::~AccountChecking()
{
}

// Assignment operator: copy base class data,
// then copy the transaction fee.
AccountChecking& AccountChecking::operator=(const AccountChecking& other)
{
    // Prevent self-assignment
    if (this != &other)
    {
        Account::operator=(other);
        transactionFee = other.transactionFee;
    }

    return *this;
}

// Returns the transaction fee.
float AccountChecking::getTransactionFee() const
{
    return transactionFee;
}

// Updates the transaction fee.
void AccountChecking::setTransactionFee(float amount)
{
    transactionFee = amount;
}

// Deposits money after subtracting the transaction fee.
bool AccountChecking::deposit(float amount)
{
    // Verify that the deposit amount is positive.
    if (amount <= 0)
    {
        return false;
    }

    // Subtract the fee from the deposit amount.
    float depositAmount = amount - transactionFee;

    // Add the remaining amount to the current balance.
    setBalance(getBalance() + depositAmount);

    return true;
}

// Withdraws money if the balance is sufficient
// to cover both the amount and transaction fee.
bool AccountChecking::withdraw(float amount)
{
    // Verify that the withdrawal amount is positive.
    if (amount <= 0)
    {
        return false;
    }

    // Calculate the withdrawal amount including the fee.
    float totalAmount = amount + transactionFee;

    // Reject withdrawal if funds are insufficient.
    if (totalAmount > getBalance())
    {
        return false;
    }

    // Subtract the withdrawal amount and fee.
    setBalance(getBalance() - totalAmount);

    return true;
}

// For a checking account, the threshold
// represents the transaction fee.
float AccountChecking::getAccountThreshold() const
{
    return transactionFee;
}
