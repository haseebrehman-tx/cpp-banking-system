//Account.cpp

#include <iostream>
#include <iomanip>
#include "Account.h"
using namespace std;

// Default constructor
Account::Account(){
    acctId = new int;
    *acctId = 0;

    name = "";
    balance = 0.0f;
    accountType = 0;
}
// Copy constructor
Account::Account(const Account& other){
    acctId = new int;
    *acctId = *other.acctId;
    name = other.name;
    balance = other.balance;
    accountType = other.accountType;
}
Account::~Account(){
    delete acctId;
}

// Copy operator
Account& Account::operator=(const Account& other){
    if (this != &other){
        *acctId = *other.acctId;
        name = other.name;
        balance = other.balance;
        accountType = other.accountType;
    }

    return *this;
}

int Account::getAcctId() const{
    return *acctId;
}

int Account::getAccountType() const{
    return accountType;
}

string Account::getName() const{
    return name;
}

float Account::getBalance() const{
    return balance;
}

void Account::setAcctId(int id){
    *acctId = id;
}

void Account::setName(const string& customerName){
    name = customerName;
}

void Account::setBalance(float amount){
    balance = amount;
}

void Account::setAccountType(int type){
    accountType = type;
}

bool Account::deposit(float amount){
    if (amount <= 0){
        return false;
    }

    balance += amount;
    return true;
}

bool Account::withdraw(float amount){
    if (amount <= 0 || amount > balance){
        return false;
    }

    balance -= amount;
    return true;
}

//Transfer
Account& Account::operator+=(Account& srcAcct){
    float amount;

    cout << "Enter the transfer amount: $ ";
    cin >> amount;

    if (amount <= 0){
        cout << "Error: transfer amount must be greater than 0."<< endl;
    }
    else{
        if (srcAcct.withdraw(amount)){
            if (deposit(amount));
            cout << fixed << setprecision(2);
            cout << "Successfully transferred amount $" << amount << " from source account id "
                 << srcAcct.getAcctId() << " to destination account id " << getAcctId() << endl;
        }
        else{
            cout << "Error: Failed to withdraw $" << amount << " from account id " << srcAcct.getAcctId() << endl;
          }
      }

    return *this;
}
