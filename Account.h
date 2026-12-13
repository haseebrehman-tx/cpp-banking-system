//Account.h

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
    private:
        int* acctId;
        std::string name;
        float balance;
        int accountType;
    public:
        Account();
        Account(const Account& other);
        virtual ~Account();
        Account& operator = (const Account& other);

        int getAcctId() const;
        std::string getName() const;
        float getBalance() const;
        int getAccountType() const;

        void setAcctId(int id);
        void setName(const std::string& customerName);
        void setBalance(float amount);
        void setAccountType(int type);
        virtual bool deposit(float amount);
        virtual bool withdraw(float amount);

        virtual float getAccountThreshold() const = 0;


        Account& operator += (Account& srcAcct);
};

#endif
